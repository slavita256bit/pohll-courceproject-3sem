#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "ProductWindow.h"
#include "OrdersDialog.h"
#include "AdminWindow.h"
#include "auth.h"
#include "qt_convert.h"
#include "../model/accounts/Buyer.h"
#include "../model/sales/Cart.h"
#include "../errors/InputError.h"
#include "../storage/TextFile.h"
#include "../errors/ErrorFile.h"
#include <QComboBox>
#include <QFile>
#include <QInputDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QTimer>
#include <QTreeWidget>

MainWindow::MainWindow(const User& user, std::vector<User>& users, QWidget* parent)
    : QMainWindow(parent), current_user(user), users(users), cart(user.get_id())
{
    ui = new Ui::MainWindow;
    ui->setupUi(this);

    // Общая история изменений для каталога, отзывов, аккаунтов и корзины
    this->catalog.set_history(&this->history);

    connect(ui->actionExit, &QAction::triggered, this, &QWidget::close);

    ui->sort->addItem(tr("Сначала дешевле"), static_cast<int>(CatalogSort::PriceAscending));
    ui->sort->addItem(tr("Сначала дороже"), static_cast<int>(CatalogSort::PriceDescending));
    ui->sort->addItem(tr("Сначала с высоким рейтингом"), static_cast<int>(CatalogSort::RatingDescending));
    ui->sort->addItem(tr("Сначала с низким рейтингом"), static_cast<int>(CatalogSort::RatingAscending));
    ui->sort->setCurrentIndex(0);

    QFile theme(":/catalog.qss");
    if (theme.open(QIODevice::ReadOnly))
        setStyleSheet(QString::fromUtf8(theme.readAll()));

    // Браузер каталога: дерево категорий, фильтры, сортировка, карточки
    this->browser = new CatalogBrowser(
        this->catalog, this->reviews, this->cart,
        ui->categories, ui->filtersLayout, ui->scroll, ui->cardGrid,
        ui->breadcrumb, ui->categoryTitle, ui->catalogStatus,
        ui->search, ui->sort, ui->reset, ui->filtersTitle);
    this->browser->on_add_to_cart = [this](const Product& p) { add_to_cart(p); };
    this->browser->on_remove_from_cart = [this](const Product& p) { remove_from_cart(p); };
    this->browser->on_show_product = [this](const Product& p) { show_product(p); };
    this->browser->cart_quantity_of = [this](int id) { return cart_quantity(id); };
    this->browser->rating_of = [this](int id) { return average_rating(this->reviews, id); };

    connect(ui->categories, &QTreeWidget::currentItemChanged, this, [this] { browser->update_catalog(); });
    // Клик по категории с дочерними элементами только раскрывает или скрывает её
    connect(ui->categories, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem* item)
    {
        if (item->childCount() > 0)
            item->setExpanded(!item->isExpanded());
    });
    connect(ui->search, &QLineEdit::textChanged, this, [this] { browser->update_catalog(); });
    connect(ui->sort, &QComboBox::currentIndexChanged, this, [this] { browser->update_catalog(); });
    connect(ui->reset, &QPushButton::clicked, this, [this] { browser->reset_filters(); });

    ui->cartButton->setObjectName("headerButton");
    ui->ordersButton->setObjectName("headerButton");
    ui->authButton->setObjectName("headerButton");
    ui->adminButton->setObjectName("headerButton");
    ui->cartBadge->setObjectName("cartBadge");
    ui->cartBadge->setVisible(false);

    connect(ui->actionUndo, &QAction::triggered, this, &MainWindow::undo_last);
    connect(ui->actionChangePassword, &QAction::triggered, this, &MainWindow::change_password);
    connect(ui->cartButton, &QPushButton::clicked, this, &MainWindow::show_cart);
    connect(ui->ordersButton, &QPushButton::clicked, this, &MainWindow::show_orders);

    ui->authButton->setText(to_qt(this->current_user.get_login()));
    ui->adminButton->setVisible(this->current_user.get_role() == Role::Administrator);
    connect(ui->authButton, &QPushButton::clicked, this, [this]
    {
        // Повторный вход -- смена аккаунта; отмена оставляет прежнюю сессию
        if (authenticate(this->users, this->current_user, this))
        {
            this->cart = Cart(this->current_user.get_id());
            this->history.clear();                           // история привязана к прежней сессии
            // Окна прежней роли закрываются: они работают с устаревшим пользователем
            if (this->admin_window)
                this->admin_window->close();
            if (this->product_window)
                this->product_window->close();
            if (this->cart_dialog)
                this->cart_dialog->close();
            if (this->orders_dialog)
                this->orders_dialog->close();
            ui->authButton->setText(to_qt(this->current_user.get_login()));
            ui->adminButton->setVisible(this->current_user.get_role() == Role::Administrator);
            load_cart();
            load_reviews(data_directory(), this->reviews);
            load_orders(data_directory(), this->orders);
            browser->update_catalog();
            emit cart_changed();
            emit orders_changed();
            emit reviews_changed();
        }
    });

    connect(ui->adminButton, &QPushButton::clicked, this, [this]
    {
        if (this->current_user.get_role() != Role::Administrator)
        {
            statusBar()->showMessage(tr("Панель администратора доступна только администратору."), 5000);
            return;
        }

        // Сигналы AdminWindow только обновляют интерфейс главного окна
        auto* admin = new AdminWindow(this->current_user, this->catalog, this->reviews,
                                             this->orders, this->users, this->history, data_directory(),
                                             this);
        admin->setAttribute(Qt::WA_DeleteOnClose);
        this->admin_window = admin;
        connect(admin, &QObject::destroyed, this, [this] { this->admin_window = nullptr; });
        connect(admin, &AdminWindow::undo_requested, this, [this, admin]
        {
            undo_last();
            admin->refresh();
        });
        connect(admin, &AdminWindow::reviews_changed, this, [this] { emit reviews_changed(); });
        connect(admin, &AdminWindow::orders_changed, this, [this] { emit orders_changed(); });
        connect(admin, &AdminWindow::users_changed, this, [this]
        {
            if (User* stored = find_user_by_id(this->users, this->current_user.get_id()))
                this->current_user = *stored;
            ui->adminButton->setVisible(this->current_user.get_role() == Role::Administrator);
            // При потере роли администратора открытая админка закрывается
            if (this->admin_window && this->current_user.get_role() != Role::Administrator)
                this->admin_window->close();
        });
        connect(admin, &AdminWindow::catalog_changed, this, [this]
        {
            browser->mark_dirty();
            browser->update_catalog();
        });
        admin->show();
    });

    load_all();
    browser->ensure_data_images();
    browser->build_category_tree();
    load_cart();

    // После показа окна сетка карточек перестраивается по реальной ширине
    QTimer::singleShot(0, this, [this] { browser->update_catalog(); });
}

// Загрузка всех данных при открытии главного окна
void MainWindow::load_all()
{
    try
    {
        reload_data();
    }
    catch (const ErrorFile& error)
    {
        statusBar()->showMessage(tr("Ошибка чтения данных: %1").arg(QString::fromUtf8(error.message())), 8000);
    }
}

// Чтение каталога, отзывов и заказов с диска; аккаунты хранятся in-memory
void MainWindow::reload_data()
{
    browser->load_catalog(data_directory());
    load_reviews(data_directory(), this->reviews);
    load_orders(data_directory(), this->orders);
}

// Сохранение только коллекции, затронутой отменённой правкой
void MainWindow::save_affected(const Change& change)
{
    switch (change.target())
    {
    case Change::Target::Catalog:
        this->catalog.save(data_directory());
        break;
    case Change::Target::Reviews:
        save_reviews(data_directory(), this->reviews);
        break;
    case Change::Target::Users:
        save_users(data_directory(), this->users);
        break;
    case Change::Target::Cart:
        save_cart();
        break;
    }
}

// Перестроение дерева категорий, карточек и значка корзины после изменения данных
void MainWindow::refresh_views()
{
    if (this->product_window)
        this->product_window->close();
    browser->mark_dirty();
    browser->build_category_tree();
    browser->update_catalog();
    update_cart_badge();
    emit cart_changed();
    emit reviews_changed();
    emit orders_changed();
}

// Загрузка корзины текущего пользователя из файла
void MainWindow::load_cart()
{
    this->cart = Cart(this->current_user.get_id());
    try
    {
        for (const auto& item : TextFile<CartItem>(data_directory() + "/carts.txt").load())
        {
            if (item.get_buyer_id() != this->current_user.get_id())
                continue;

            if (!this->catalog.find_product(item.get_product_id()))
                throw ErrorFile(ErrorCode::FileRead, "В корзине ссылка на несуществующий товар");
            this->cart.add_product(item.get_product_id(), item.get_quantity());
        }
        update_cart_badge();
    }
    catch (const ErrorFile& error)
    {
        this->cart.clear();
        statusBar()->showMessage(tr("Ошибка чтения корзины: %1").arg(QString::fromUtf8(error.message())), 8000);
    }
}

// Сохранение корзины в файл (корзины других покупателей сохраняются); ошибка записи -- вызывающему
void MainWindow::save_cart()
{
    std::vector<CartItem> records;
    try
    {
        for (const auto& item : TextFile<CartItem>(data_directory() + "/carts.txt").load())
        {
            if (item.get_buyer_id() != this->current_user.get_id())
                records.push_back(item);
        }
    }
    catch (const ErrorFile& error)
    {
        if (error.get_code() != static_cast<int>(ErrorCode::FileOpen))
            throw;
    }
    for (const auto& item : this->cart.get_items())
        records.push_back(item);
    TextFile<CartItem>(data_directory() + "/carts.txt").save(records);
}

// Корзина с указателями на товары для отображения
std::vector<CartEntry> MainWindow::cart_entries() const
{
    std::vector<CartEntry> entries;
    for (const auto& item : this->cart.get_items())
    {
        if (const Product* product = this->catalog.find_product(item.get_product_id()))
            entries.push_back({product, item.get_quantity()});
    }

    return entries;
}

// Добавление товара в корзину (через фасад покупателя, со снимком отмены)
void MainWindow::add_to_cart(const Product& product)
{
    try
    {
        Buyer buyer(this->current_user);
        buyer.add_to_cart(product.get_id(), this->cart, this->catalog, this->history);
        save_cart();
    }
    catch (const Error& error)
    {
        statusBar()->showMessage(QString::fromUtf8(error.message()), 5000);
        return;
    }
    update_cart_badge();
    emit cart_changed();
}

// Удаление одной единицы товара из корзины
void MainWindow::remove_from_cart(const Product& product)
{
    try
    {
        Buyer buyer(this->current_user);
        buyer.remove_from_cart(product.get_id(), this->cart, this->history);
        save_cart();
    }
    catch (const Error& error)
    {
        statusBar()->showMessage(QString::fromUtf8(error.message()), 5000);
        return;
    }
    update_cart_badge();
    emit cart_changed();
}

// Очистка корзины (с отменой)
void MainWindow::clear_cart()
{
    try
    {
        Buyer buyer(this->current_user);
        buyer.clear_cart(this->cart, this->history);
        save_cart();
    }
    catch (const Error& error)
    {
        statusBar()->showMessage(QString::fromUtf8(error.message()), 5000);
        return;
    }
    update_cart_badge();
    emit cart_changed();
}

// Оформление заказа: адрес, чтение данных, заказ и сохранение изменений
void MainWindow::checkout()
{
    if (this->cart.get_items().empty())
        return;

    bool ok = false;
    const QString address = QInputDialog::getText(this, tr("Оформление заказа"), tr("Адрес доставки:"),
                                                  QLineEdit::Normal, to_qt(this->current_user.get_address()), &ok);
    if (!ok)
        return;

    try
    {
        this->catalog.load(data_directory());
        load_orders(data_directory(), this->orders);
        Buyer buyer(this->current_user);
        buyer.place_order(to_model(address.trimmed()), this->cart, this->catalog, this->orders);
        // Сохраняются только остатки, заказы и корзина
        this->catalog.save(data_directory());
        save_orders(data_directory(), this->orders);
        save_cart();
    }
    catch (const Error& error)
    {
        statusBar()->showMessage(QString::fromUtf8(error.message()), 8000);
        return;
    }

    refresh_views();
    statusBar()->showMessage(tr("Заказ оформлен."), 5000);
}

// Смена пароля текущего аккаунта: старый проверяется, новый валидируется и сохраняется в users.txt
void MainWindow::change_password()
{
    bool ok = false;
    const QString old_password = QInputDialog::getText(this, tr("Смена пароля"), tr("Текущий пароль:"),
                                                       QLineEdit::Password, QString(), &ok);
    if (!ok)
        return;
    const QString new_password = QInputDialog::getText(this, tr("Смена пароля"), tr("Новый пароль:"),
                                                       QLineEdit::Password, QString(), &ok);
    if (!ok)
        return;
    const QString repeat = QInputDialog::getText(this, tr("Смена пароля"), tr("Повторите новый пароль:"),
                                                 QLineEdit::Password, QString(), &ok);
    if (!ok)
        return;

    try
    {
        if (!this->current_user.check_password(to_model(old_password)))
            throw InputError(ErrorCode::InvalidField, "Неверный текущий пароль", "пароль");
        if (new_password != repeat)
            throw InputError(ErrorCode::InvalidField, "Пароли не совпадают", "пароль");
        // Перед изменением пароля заново читаем аккаунты с диска
        std::vector<User> fresh;
        load_users(data_directory(), fresh);
        User updated = this->current_user;
        updated.set_password(to_model(new_password));
        if (User* stored = find_user_by_id(fresh, updated.get_id()))
            *stored = updated;
        else
            fresh.push_back(updated);
        save_users(data_directory(), fresh);
        this->users = std::move(fresh);
        this->current_user = updated;
        statusBar()->showMessage(tr("Пароль изменён."), 5000);
    }
    catch (const Error& error)
    {
        statusBar()->showMessage(QString::fromUtf8(error.message()), 8000);
    }
}

// Отмена последней записи в общей истории изменений
void MainWindow::undo_last()
{
    if (this->history.empty())
    {
        statusBar()->showMessage(tr("Отменять нечего."), 5000);
        return;
    }

    Change* change = this->history.pop();
    try
    {
        // Перед отменой перечитываем только затронутую коллекцию
        switch (change->target())
        {
        case Change::Target::Catalog:
            this->catalog.load(data_directory());
            break;
        case Change::Target::Reviews:
            load_reviews(data_directory(), this->reviews);
            break;
        case Change::Target::Users:
            load_users(data_directory(), this->users);
            break;
        case Change::Target::Cart:
            load_cart();
            break;
        }
        UndoContext context{this->catalog, this->reviews, this->users, this->cart};
        change->undo(context);
        // Сохраняется только коллекция, затронутая отменой
        save_affected(*change);
        delete change;
    }
    catch (const Error& error)
    {
        // Правка возвращается в историю, а состояние перечитывается с диска
        this->history.push(change);
        try
        {
            reload_data();
            load_cart();
        }
        catch (const Error&)
        {
        }
        statusBar()->showMessage(QString::fromUtf8(error.message()), 8000);
        refresh_views();
        return;
    }

    refresh_views();
    statusBar()->showMessage(tr("Последнее действие отменено."), 5000);
}

// Обновление значка количества товаров в корзине
void MainWindow::update_cart_badge()
{
    const int total = this->cart.total_quantity();
    ui->cartBadge->setText(QString::number(total));
    ui->cartBadge->setVisible(total > 0);
}

// Показ карточки товара отдельным окном (окно пересоздаётся под каждый товар)
void MainWindow::show_product(const Product& product)
{
    std::vector<PropertyDefinition> properties;
    for (const auto& category : this->catalog.get_categories())
    {
        if (category.get_id() == product.get_category_id())
        {
            category.collect_properties(this->catalog.get_categories(), properties);
            break;
        }
    }

    this->product_window = new ProductWindow(product, properties,
                                             average_rating(this->reviews, product.get_id()),
                                             reviews_of_product(this->reviews, product.get_id()), this);
    this->product_window->set_review_allowed(
        has_ordered(this->orders, this->current_user.get_id(), product.get_id()));
    this->product_window->setAttribute(Qt::WA_DeleteOnClose);
    connect(this->product_window, &QDialog::finished, this, [this] { this->product_window = nullptr; });
    connect(this->product_window, &ProductWindow::add_to_cart, this, &MainWindow::add_to_cart);
    connect(this->product_window, &ProductWindow::remove_from_cart, this, &MainWindow::remove_from_cart);
    connect(this->product_window, &ProductWindow::review_submitted, this, &MainWindow::submit_review);
    connect(this, &MainWindow::cart_changed, this->product_window, [this, product_id = product.get_id()]
    {
        if (this->product_window)
            this->product_window->set_cart_quantity(cart_quantity(product_id));
    });
    connect(this, &MainWindow::reviews_changed, this->product_window, [this, product_id = product.get_id()]
    {
        if (this->product_window)
            this->product_window->refresh_reviews(average_rating(this->reviews, product_id),
                                                  reviews_of_product(this->reviews, product_id));
    });
    this->product_window->set_cart_quantity(cart_quantity(product.get_id()));
    this->product_window->show();
    this->product_window->raise();
}

// Отправка отзыва текущего покупателя (только на заказанный товар)
void MainWindow::submit_review(int product_id, int rating, const QString& text)
{
    try
    {
        Buyer buyer(this->current_user);
        buyer.submit_review(product_id, rating, to_model(text), this->orders, this->reviews, this->history);
        save_reviews(data_directory(), this->reviews);
        emit reviews_changed();
        statusBar()->showMessage(tr("Отзыв сохранён."), 5000);
    }
    catch (const Error& error)
    {
        statusBar()->showMessage(QString::fromUtf8(error.message()), 5000);
    }
}

// Показ корзины отдельным окном
void MainWindow::show_cart()
{
    if (!this->cart_dialog)
    {
        this->cart_dialog = new CartDialog(this);
        connect(this->cart_dialog, &CartDialog::cart_cleared, this, &MainWindow::clear_cart);
        connect(this->cart_dialog, &CartDialog::checkout_requested, this, &MainWindow::checkout);
        connect(this, &MainWindow::cart_changed, this->cart_dialog,
                [this] { this->cart_dialog->set_cart(cart_entries()); });
    }
    this->cart_dialog->set_cart(cart_entries());
    this->cart_dialog->show();
    this->cart_dialog->raise();
}

// Показ заказов текущего пользователя отдельным окном
void MainWindow::show_orders()
{
    if (!this->orders_dialog)
    {
        this->orders_dialog = new OrdersDialog(this);
        this->orders_dialog->setAttribute(Qt::WA_DeleteOnClose);
        connect(this->orders_dialog, &QDialog::finished, this, [this] { this->orders_dialog = nullptr; });
        connect(this, &MainWindow::orders_changed, this->orders_dialog, [this]
        {
            if (this->orders_dialog)
                this->orders_dialog->set_orders(orders_of_buyer(this->orders, this->current_user.get_id()), this->catalog);
        });
    }
    this->orders_dialog->set_orders(orders_of_buyer(this->orders, this->current_user.get_id()), this->catalog);
    this->orders_dialog->show();
    this->orders_dialog->raise();
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    browser->arrange_cards();
}

void MainWindow::showEvent(QShowEvent* event)
{
    QMainWindow::showEvent(event);
    browser->arrange_cards();
}

// Каталог данных рядом с исполняемым файлом
String MainWindow::data_directory() { return app_data_directory(); }
// Количество товара в корзине
int MainWindow::cart_quantity(int product_id) const { return this->cart.quantity_of(product_id); }
MainWindow::~MainWindow()
{
    delete this->browser;
    delete this->admin_window;
    delete ui;
}
