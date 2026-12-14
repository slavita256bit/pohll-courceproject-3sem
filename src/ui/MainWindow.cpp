#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "ProductCard.h"
#include "ProductWindow.h"
#include "OrdersDialog.h"
#include "LoginDialog.h"
#include "AdminWindow.h"
#include "auth.h"
#include "qt_convert.h"
#include "../model/accounts/Buyer.h"
#include "../model/catalog/ProductFilter.h"
#include "SampleCatalog.h"
#include "../model/sales/Cart.h"
#include "../model/validation.h"
#include "../errors/InputError.h"
#include "../storage/TextFile.h"
#include "../errors/ErrorFile.h"
#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFile>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QTimer>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <algorithm>
#include <functional>
#include <map>
#include <numeric>
#include <set>

static int columns_for_width(int width);                    // объявление: определение-однострочник в конце файла

enum class CatalogSort
{
    PriceAscending,
    PriceDescending,
    RatingDescending,
    RatingAscending
};

MainWindow::MainWindow(const User& user, std::vector<User>& users, QWidget* parent)
    : QMainWindow(parent), current_user(user), users(users), cart(user.get_id())
{
    ui = new Ui::MainWindow;
    ui->setupUi(this);

    // Единый стек отмены для каталога, отзывов, заказов и аккаунтов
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

    connect(ui->categories, &QTreeWidget::currentItemChanged, this, &MainWindow::update_catalog);
    // Клик по категории с дочерними элементами только раскрывает или скрывает её
    connect(ui->categories, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem* item)
    {
        if (item->childCount() > 0)
            item->setExpanded(!item->isExpanded());
    });
    connect(ui->search, &QLineEdit::textChanged, this, &MainWindow::update_catalog);
    connect(ui->sort, &QComboBox::currentIndexChanged, this, &MainWindow::update_catalog);
    connect(ui->reset, &QPushButton::clicked, this, &MainWindow::reset_filters);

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
            this->history.clear();                           // стек отмены привязан к прежней сессии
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
            with_data_lock([this]
            {
                load_cart();
                load_reviews(data_directory(), this->reviews);
                load_orders(data_directory(), this->orders);
            });
            update_catalog();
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

        // Правки админки выполняются в AdminWindow одной операцией под блокировкой данных;
        // сигналы здесь только обновляют интерфейс
        AdminWindow* admin = new AdminWindow(this->current_user, this->catalog, this->reviews,
                                             this->orders, this->users, this->history, data_directory(),
                                             [this](const std::function<void()>& action) { with_data_lock(action); },
                                             nullptr);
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
            this->catalog_dirty = true;
            update_catalog();
        });
        admin->show();
    });

    load_all();
    ensure_data_images();
    build_category_tree();
    load_cart();

    // После показа окна сетка карточек перестраивается по реальной ширине
    QTimer::singleShot(0, this, [this] { update_catalog(); });
}

// Загрузка всех данных под lock-файлом
void MainWindow::load_all()
{
    try
    {
        with_data_lock([this] { reload_data(); });
    }
    catch (const ErrorFile& error)
    {
        statusBar()->showMessage(tr("Ошибка чтения данных: %1").arg(QString::fromUtf8(error.message())), 8000);
    }
}

// Чтение каталога, отзывов и заказов с диска (вызывается под lock; аккаунты -- in-memory, их правит Administrator)
void MainWindow::reload_data()
{
    load_catalog();
    load_reviews(data_directory(), this->reviews);
    load_orders(data_directory(), this->orders);
}

// Сохранение только коллекции, затронутой отменённой правкой (вызывается под lock)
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
    this->catalog_dirty = true;
    build_category_tree();
    update_catalog();
    update_cart_badge();
    emit cart_changed();
    emit reviews_changed();
    emit orders_changed();
}

// Картинки товаров копируются в data/images рядом с исполняемым файлом
void MainWindow::ensure_data_images()
{
    const QString source = QCoreApplication::applicationDirPath() + QStringLiteral("/assets/products");
    const QString target = QCoreApplication::applicationDirPath() + QStringLiteral("/data/images");
    if (QDir(target).exists() && !QDir(target).entryList(QDir::Files).isEmpty())
        return;

    QDir().mkpath(target);
    const auto files = QDir(source).entryList(QDir::Files);
    for (const auto& file : files)
        QFile::copy(source + QLatin1Char('/') + file, target + QLatin1Char('/') + file);
}

// Загрузка каталога из файлов; если данных нет -- демонстрационный каталог и сохранение
void MainWindow::load_catalog()
{
    try
    {
        this->catalog.load(data_directory());
    }
    catch (const ErrorFile& error)
    {
        // Повреждённые данные не перезаписываются: только показываем ошибку
        if (error.get_code() != static_cast<int>(ErrorCode::FileOpen))
        {
            statusBar()->showMessage(tr("Ошибка чтения данных: %1").arg(QString::fromUtf8(error.message())), 8000);
            return;
        }

        build_sample_catalog(this->catalog);
        try
        {
            this->catalog.save(data_directory());
        }
        catch (const ErrorFile& save_error)
        {
            statusBar()->showMessage(QString::fromUtf8(save_error.message()), 5000);
        }
    }
}


// Построение дерева категорий по parent_id
void MainWindow::build_category_tree()
{
    ui->categories->clear();

    std::map<int, QTreeWidgetItem*> nodes;
    for (const auto& category : this->catalog.get_categories())
    {
        auto* item = new QTreeWidgetItem({to_qt(category.get_name())});
        item->setData(0, Qt::UserRole, category.get_id());
        nodes[category.get_id()] = item;
    }
    for (const auto& category : this->catalog.get_categories())
    {
        auto* item = nodes[category.get_id()];
        const auto parent = nodes.find(category.get_parent_id());
        if (category.get_parent_id() != 0 && parent != nodes.end())
            parent->second->addChild(item);
        else
            ui->categories->addTopLevelItem(item);
    }

    ui->categories->expandAll();
    this->filters_category = -1;
    select_first_leaf();
}

// Выбор первой конечной категории с товарами
void MainWindow::select_first_leaf()
{
    std::function<void(QTreeWidgetItem*)> visit = [this, &visit](QTreeWidgetItem* item)
    {
        for (int i = 0; i < item->childCount(); i++)
            visit(item->child(i));

        const int id = item->data(0, Qt::UserRole).toInt();
        const bool leaf = item->childCount() == 0;
        if (leaf && id > 0 && this->catalog.get_products().count(id) > 0)
            ui->categories->setCurrentItem(item);
    };
    for (int i = 0; i < ui->categories->topLevelItemCount(); i++)
        visit(ui->categories->topLevelItem(i));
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
        Buyer buyer(this->current_user, this->cart, this->catalog, this->orders, this->reviews, this->history);
        buyer.add_to_cart(product.get_id());
        with_data_lock([this] { save_cart(); });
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
        Buyer buyer(this->current_user, this->cart, this->catalog, this->orders, this->reviews, this->history);
        buyer.remove_from_cart(product.get_id());
        with_data_lock([this] { save_cart(); });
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
        Buyer buyer(this->current_user, this->cart, this->catalog, this->orders, this->reviews, this->history);
        buyer.clear_cart();
        with_data_lock([this] { save_cart(); });
    }
    catch (const Error& error)
    {
        statusBar()->showMessage(QString::fromUtf8(error.message()), 5000);
        return;
    }
    update_cart_badge();
    emit cart_changed();
}

// Оформление заказа одной операцией: адрес, свежие данные под lock, заказ, сохранение всех данных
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
        with_data_lock([this, &address]
        {
            // Свежие данные с диска: другой экземпляр мог изменить каталог и заказы
            this->catalog.load(data_directory());
            load_orders(data_directory(), this->orders);
            Buyer buyer(this->current_user, this->cart, this->catalog, this->orders, this->reviews, this->history);
            buyer.place_order(to_model(address.trimmed()));
            // Сохраняются только затронутые покупкой данные: остатки, заказы, корзина;
            // чужие изменения аккаунтов и отзывов на диске не перезаписываются
            this->catalog.save(data_directory());
            save_orders(data_directory(), this->orders);
            save_cart();
        });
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
        with_data_lock([this, &new_password]
        {
            // Свежие аккаунты с диска: чужие регистрации не затираются сменой пароля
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
        });
        statusBar()->showMessage(tr("Пароль изменён."), 5000);
    }
    catch (const Error& error)
    {
        statusBar()->showMessage(QString::fromUtf8(error.message()), 8000);
    }
}

// Отмена последнего действия любого типа (единый стек History)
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
        with_data_lock([this, change]
        {
            // Под блокировкой перечитывается только затронутая коллекция:
            // отменяем поверх актуального состояния, чужие правки не затираются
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
        });
        delete change;
    }
    catch (const Error& error)
    {
        // Правка возвращается в стек, а состояние перечитывается с диска
        this->history.push(change);
        try
        {
            with_data_lock([this]
            {
                reload_data();
                load_cart();
            });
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
        with_data_lock([this, product_id, rating, &text]
        {
            Buyer buyer(this->current_user, this->cart, this->catalog, this->orders, this->reviews, this->history);
            buyer.submit_review(product_id, rating, to_model(text));
            save_reviews(data_directory(), this->reviews);
        });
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

// Перестроение фильтров по свойствам текущей конечной категории
void MainWindow::rebuild_filters()
{
    for (auto& control : this->filter_controls)
        delete control.row;
    this->filter_controls.clear();
    while (auto* item = ui->filtersLayout->takeAt(0))
    {
        delete item->widget();
        delete item;
    }

    const auto* category = ui->categories->currentItem();
    const int category_id = category ? category->data(0, Qt::UserRole).toInt() : 0;
    const auto found = this->catalog.get_products().find(category_id);

    for (const auto& definition : this->leaf_properties)
    {
        auto* row = new QWidget;
        auto* row_layout = new QVBoxLayout(row);
        row_layout->setContentsMargins(0, 0, 0, 0);
        row_layout->setSpacing(2);
        auto* label = new QLabel(to_qt(definition.get_name()));
        label->setObjectName("mutedLabel");
        row_layout->addWidget(label);

        FilterControl control;
        control.definition = definition;
        switch (definition.get_type())
        {
        case PropertyType::Text:
        {
            auto* combo = new QComboBox;
            combo->addItem(tr("Любое"), QString());
            // Все значения характеристики у товаров категории
            std::set<QString> values;
            if (found != this->catalog.get_products().end())
            {
                for (const auto* product : found->second.get_all_products())
                {
                    if (const auto* value = product->get_property_value(definition.get_id());
                        value && value->get_type() == PropertyType::Text)
                    {
                        const auto& text = static_cast<const TextPropertyValue&>(*value).get_value();
                        values.insert(to_qt(text));
                    }
                }
            }
            for (const auto& value : values)
                combo->addItem(value, value);
            connect(combo, &QComboBox::currentIndexChanged, this, [this] { update_catalog(); });
            row_layout->addWidget(combo);
            control.combo = combo;
            break;
        }
        case PropertyType::Boolean:
        {
            auto* combo = new QComboBox;
            combo->addItem(tr("Любое"), 2);
            combo->addItem(tr("Да"), 1);
            combo->addItem(tr("Нет"), 0);
            connect(combo, &QComboBox::currentIndexChanged, this, [this] { update_catalog(); });
            row_layout->addWidget(combo);
            control.combo = combo;
            break;
        }
        case PropertyType::Integer:
        case PropertyType::Real:
        {
            auto* any = new QCheckBox(tr("Любое"));
            any->setChecked(true);
            row_layout->addWidget(any);

            auto* range = new QWidget;
            auto* range_layout = new QHBoxLayout(range);
            range_layout->setContentsMargins(0, 0, 0, 0);
            range_layout->setSpacing(6);
            if (definition.get_type() == PropertyType::Integer)
            {
                auto* min_spin = new QSpinBox;
                min_spin->setRange(0, 1000000);
                auto* max_spin = new QSpinBox;
                max_spin->setRange(0, 1000000);
                max_spin->setValue(1000000);
                range_layout->addWidget(min_spin);
                range_layout->addWidget(max_spin);
                control.min_spin = min_spin;
                control.max_spin = max_spin;
                connect(min_spin, &QSpinBox::valueChanged, this, [this] { update_catalog(); });
                connect(max_spin, &QSpinBox::valueChanged, this, [this] { update_catalog(); });
            }
            else
            {
                auto* min_spin = new QDoubleSpinBox;
                min_spin->setRange(0, 1000000000.0);
                min_spin->setDecimals(2);
                auto* max_spin = new QDoubleSpinBox;
                max_spin->setRange(0, 1000000000.0);
                max_spin->setDecimals(2);
                max_spin->setValue(1000000000.0);
                range_layout->addWidget(min_spin);
                range_layout->addWidget(max_spin);
                control.min_double = min_spin;
                control.max_double = max_spin;
                connect(min_spin, &QDoubleSpinBox::valueChanged, this, [this] { update_catalog(); });
                connect(max_spin, &QDoubleSpinBox::valueChanged, this, [this] { update_catalog(); });
            }
            range->setEnabled(false);
            connect(any, &QCheckBox::toggled, range, [range](bool checked) { range->setEnabled(!checked); });
            connect(any, &QCheckBox::toggled, this, [this] { update_catalog(); });
            row_layout->addWidget(range);
            control.any_box = any;
            break;
        }
        }

        control.row = row;
        ui->filtersLayout->addWidget(row);
        this->filter_controls.push_back(control);
    }

    ui->filtersTitle->setVisible(!this->filter_controls.empty());
}

// Сброс всех фильтров и поиска
void MainWindow::reset_filters()
{
    const QSignalBlocker search_blocker(ui->search);
    ui->search->clear();
    for (auto& control : this->filter_controls)
        control.reset();
    update_catalog();
}

// Фильтр по всем активным контролам
ProductFilter MainWindow::build_filter() const
{
    ProductFilter filter;
    for (const auto& control : this->filter_controls)
        control.add_condition(filter);
    return filter;
}

// Условие задано: combo не на «Любое» или числовой диапазон выключен из «Любое»
bool FilterControl::is_active() const
{
    if (this->combo)
        return this->combo->currentIndex() > 0;
    if (this->any_box)
        return !this->any_box->isChecked();
    return false;
}

// Сброс контрола к состоянию «Любое» без срабатывания сигналов
void FilterControl::reset()
{
    if (this->combo)
    {
        const QSignalBlocker blocker(this->combo);
        this->combo->setCurrentIndex(0);
    }
    if (this->any_box)
    {
        const QSignalBlocker blocker(this->any_box);
        this->any_box->setChecked(true);
        if (this->min_spin)
            this->min_spin->parentWidget()->setEnabled(false);
        if (this->min_double)
            this->min_double->parentWidget()->setEnabled(false);
    }
}

// Условие контрола в фильтр по типу характеристики (для числовых -- только если не «Любое»)
void FilterControl::add_condition(ProductFilter& filter) const
{
    switch (this->definition.get_type())
    {
    case PropertyType::Text:
        if (this->combo->currentIndex() > 0)
            filter.add_condition(new TextFilterCondition(this->definition,
                                                     to_model(this->combo->currentData().toString())));
        break;
    case PropertyType::Boolean:
    {
        const int value = this->combo->currentData().toInt();
        if (value != 2)
            filter.add_condition(new BooleanFilterCondition(this->definition, value == 1));
        break;
    }
    case PropertyType::Integer:
        if (!this->any_box->isChecked())
            filter.add_condition(new IntegerFilterCondition(this->definition,
                                                       this->min_spin->value(), this->max_spin->value()));
        break;
    case PropertyType::Real:
        if (!this->any_box->isChecked())
            filter.add_condition(new RealFilterCondition(this->definition,
                                                    this->min_double->value(), this->max_double->value()));
        break;
    }
}

// Поиск и вывод товаров выбранной конечной категории
void MainWindow::update_catalog()
{
    const auto* category = ui->categories->currentItem();
    // Родительская категория только раскрывается в дереве, содержимое не меняем
    if (!category || category->childCount() > 0)
        return;

    const auto id = category->data(0, Qt::UserRole);
    if (!id.isValid())
        return;
    const int category_id = id.toInt();

    // Характеристики категории и фильтры перестраиваются только при смене категории или изменении каталога,
    // чтобы не сбрасывать ввод при каждом изменении поиска
    if (this->filters_category != category_id || this->catalog_dirty)
    {
        this->filters_category = category_id;
        this->catalog_dirty = false;
        this->leaf_properties.clear();
        for (const auto& item : this->catalog.get_categories())
        {
            if (item.get_id() == category_id)
            {
                item.collect_properties(this->catalog.get_categories(), this->leaf_properties);
                break;
            }
        }
        rebuild_filters();
    }

    QString category_name = category->text(0);
    QString path;
    for (const auto* item = category; item; item = item->parent())
        path.prepend(QStringLiteral("  /  ") + item->text(0));
    ui->breadcrumb->setText(tr("Каталог") + path);
    ui->categoryTitle->setText(category_name);
    ui->search->setEnabled(true);
    ui->sort->setEnabled(true);

    bool filters_active = !ui->search->text().isEmpty();
    for (const auto& control : this->filter_controls)
        filters_active = filters_active || control.is_active();
    ui->reset->setEnabled(filters_active);

    for (auto* card : this->cards)
        delete card;
    this->cards.clear();

    const auto found = this->catalog.get_products().find(category_id);
    if (found == this->catalog.get_products().end())
    {
        ui->catalogStatus->setText(tr("В этой категории пока нет товаров."));
        arrange_cards();
        return;
    }

    // Отбор выполняет модель: активность, фильтр и текстовый поиск -- до вставки в дерево сортировки;
    // рейтинг считаем один раз на товар и храним рядом со ссылкой
    const auto sort_order = static_cast<CatalogSort>(ui->sort->currentData().toInt());
    const QString query = ui->search->text().trimmed();
    const auto text_search = [query](const Product& product)
    {
        if (query.isEmpty())
            return true;
        const QString name = ProductCard::display_text(product.get_name());
        const QString brand = ProductCard::display_text(product.get_brand());
        return name.contains(query, Qt::CaseInsensitive) || brand.contains(query, Qt::CaseInsensitive);
    };
    BinaryTree<FilteredProduct> result([sort_order](const FilteredProduct& a, const FilteredProduct& b)
    {
        const auto& first = a.get_product();
        const auto& second = b.get_product();
        if (sort_order == CatalogSort::PriceAscending || sort_order == CatalogSort::PriceDescending)
        {
            if (first.get_price() != second.get_price())
                return sort_order == CatalogSort::PriceAscending
                    ? first.get_price() < second.get_price()
                    : first.get_price() > second.get_price();
        }
        else
        {
            // Рейтинг: товар без оценок имеет 0
            if (a.get_rating() != b.get_rating())
                return sort_order == CatalogSort::RatingDescending
                    ? a.get_rating() > b.get_rating()
                    : a.get_rating() < b.get_rating();
        }
        return a < b;
    });
    for (const auto& product : found->second.filter(build_filter(), text_search))
        result.add(FilteredProduct(product, average_rating(this->reviews, product.get_id())));

    for (const auto& entry : iterate(result))
    {
        const auto& product = entry.get_product();
        auto* card = new ProductCard(product, this->leaf_properties, ui->scroll->widget());
        card->quantity_of = [this](const Product& item) { return cart_quantity(item.get_id()); };
        card->rating_of = [this](int product_id) { return average_rating(this->reviews, product_id); };
        card->refresh_stepper();
        card->refresh_rating();
        connect(this, &MainWindow::cart_changed, card, [card] { card->refresh_stepper(); });
        connect(this, &MainWindow::reviews_changed, card, [card] { card->refresh_rating(); });
        connect(card, &ProductCard::add_to_cart, this, &MainWindow::add_to_cart);
        connect(card, &ProductCard::remove_from_cart, this, &MainWindow::remove_from_cart);
        connect(card, &ProductCard::details_requested, this, &MainWindow::show_product);
        this->cards.push_back(card);
    }

    ui->catalogStatus->setText(this->cards.empty()
        ? tr("По заданным условиям ничего не найдено.")
        : tr("Найдено товаров: %1").arg(this->cards.size()));
    arrange_cards();
}

// Раскладка карточек по числу столбцов для текущей ширины области прокрутки
void MainWindow::arrange_cards()
{
    for (auto* card : this->cards)
        ui->cardGrid->removeWidget(card);

    // Сброс stretch только у существующих столбцов -- иначе создастся лишний
    for (int i = 0; i < this->column_count; i++)
        ui->cardGrid->setColumnStretch(i, 0);
    this->column_count = columns_for_width(ui->scroll->viewport()->width());
    for (int i = 0; i < this->column_count; i++)
        ui->cardGrid->setColumnStretch(i, 1);

    int index = 0;
    for (auto* card : this->cards)
    {
        ui->cardGrid->addWidget(card, index / this->column_count, index % this->column_count);
        index++;
    }
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    arrange_cards();
}

void MainWindow::showEvent(QShowEvent* event)
{
    QMainWindow::showEvent(event);
    arrange_cards();
}

// Число столбцов карточек по ширине области прокрутки
static int columns_for_width(int width) { return std::clamp(width / 300, 2, 4); }
// Каталог данных рядом с исполняемым файлом
String MainWindow::data_directory() { return app_data_directory(); }
// Количество товара в корзине
int MainWindow::cart_quantity(int product_id) const { return this->cart.quantity_of(product_id); }
MainWindow::~MainWindow() { delete ui; }
