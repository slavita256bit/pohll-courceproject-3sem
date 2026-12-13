#include "AdminWindow.h"
#include "ui_AdminWindow.h"
#include "ProductCard.h"
#include "ProductDialog.h"
#include "CategoryDialog.h"
#include "UserDialog.h"
#include "qt_convert.h"
#include "../model/History.h"
#include "../model/accounts/Administrator.h"
#include "../model/catalog/Catalog.h"
#include "../model/sales/Order.h"
#include "../model/sales/Review.h"
#include "../errors/Error.h"
#include <QHeaderView>
#include <QInputDialog>
#include <QLineEdit>
#include <QLocale>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>

// Строка таблицы: ID в UserRole первой ячейки, далее текстовые ячейки
static void insert_row(QTableWidget* table, int row, int id, const std::vector<QString>& cells)
{
    table->insertRow(row);
    auto* id_item = new QTableWidgetItem(QString::number(id));
    id_item->setData(Qt::UserRole, id);
    table->setItem(row, 0, id_item);
    for (int column = 0; column < static_cast<int>(cells.size()); ++column)
        table->setItem(row, column + 1, new QTableWidgetItem(cells[column]));
}

AdminWindow::AdminWindow(const User& current_user, Catalog& catalog, std::vector<Review>& reviews,
                         std::vector<Order>& orders, std::vector<User>& users, History& history,
                         const String& data_dir, LockedAction run_locked, QWidget* parent)
    : QMainWindow(parent), current_user(current_user), catalog(catalog), reviews(reviews),
      orders(orders), users(users), history(history), data_dir(data_dir), run_locked(std::move(run_locked))
{
    ui = new Ui::AdminWindow;
    ui->setupUi(this);
    ui->dialogTitle->setObjectName("dialogTitle");
    ui->addButton->setObjectName("primaryButton");
    ui->editButton->setObjectName("secondaryButton");
    ui->deleteButton->setObjectName("secondaryButton");
    ui->undoButton->setObjectName("secondaryButton");
    ui->addCategoryButton->setObjectName("primaryButton");
    ui->editCategoryButton->setObjectName("secondaryButton");
    ui->replyButton->setObjectName("secondaryButton");
    ui->confirmOrderButton->setObjectName("primaryButton");
    ui->addUserButton->setObjectName("primaryButton");
    ui->editUserButton->setObjectName("secondaryButton");
    ui->deleteUserButton->setObjectName("secondaryButton");
    ui->closeButton->setObjectName("secondaryButton");
    for (auto* table : {ui->reviewsTable, ui->productsTable, ui->categoriesTable, ui->ordersTable, ui->usersTable})
    {
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    }
    ui->ordersTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);

    // Действия панели -- именованные операции ниже
    connect(ui->addButton, &QPushButton::clicked, this, &AdminWindow::add_product);
    connect(ui->editButton, &QPushButton::clicked, this, &AdminWindow::edit_product);
    connect(ui->deleteButton, &QPushButton::clicked, this, &AdminWindow::remove_product);
    connect(ui->addCategoryButton, &QPushButton::clicked, this, &AdminWindow::add_category);
    connect(ui->editCategoryButton, &QPushButton::clicked, this, &AdminWindow::edit_category);
    connect(ui->replyButton, &QPushButton::clicked, this, &AdminWindow::reply_to_review);
    connect(ui->confirmOrderButton, &QPushButton::clicked, this, &AdminWindow::confirm_order);
    connect(ui->addUserButton, &QPushButton::clicked, this, &AdminWindow::add_user);
    connect(ui->editUserButton, &QPushButton::clicked, this, &AdminWindow::edit_user);
    connect(ui->deleteUserButton, &QPushButton::clicked, this, &AdminWindow::remove_user);
    connect(ui->undoButton, &QPushButton::clicked, this, [this] { emit undo_requested(); });
    connect(ui->closeButton, &QPushButton::clicked, this, &AdminWindow::close);
    connect(ui->adminSearch, &QLineEdit::textChanged, this, [this] { refresh_products_table(); });

    refresh();
}

// Добавление товара: диалог, затем одна операция под блокировкой данных
void AdminWindow::add_product()
{
    ProductDialog dialog(this->catalog, nullptr, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    try
    {
        this->run_locked([this, product = dialog.product()]() mutable
        {
            this->catalog.load(this->data_dir);
            // Новый ID выдаётся после загрузки под блокировкой, а не из открытой формы
            product.set_id(this->catalog.next_product_id());
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).add_product(product);
            this->catalog.save(this->data_dir);
        });
        emit catalog_changed();
        refresh_products_table();
        statusBar()->showMessage(tr("Товар добавлен."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Изменение выбранного товара
void AdminWindow::edit_product()
{
    const int product_id = selected_id(ui->productsTable);
    const Product* product = product_id > 0 ? this->catalog.find_product(product_id) : nullptr;
    if (!product)
    {
        show_error(tr("Выберите товар в таблице."));
        return;
    }
    ProductDialog dialog(this->catalog, product, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    try
    {
        this->run_locked([this, product = dialog.product()]()
        {
            this->catalog.load(this->data_dir);
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).edit_product(product);
            this->catalog.save(this->data_dir);
        });
        emit catalog_changed();
        refresh_products_table();
        statusBar()->showMessage(tr("Товар изменён."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Удаление выбранного товара (товар становится неактивным)
void AdminWindow::remove_product()
{
    const int product_id = selected_id(ui->productsTable);
    if (product_id <= 0)
    {
        show_error(tr("Выберите товар в таблице."));
        return;
    }
    try
    {
        this->run_locked([this, product_id]()
        {
            this->catalog.load(this->data_dir);
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).remove_product(product_id);
            this->catalog.save(this->data_dir);
        });
        emit catalog_changed();
        refresh_products_table();
        statusBar()->showMessage(tr("Товар удалён."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Добавление категории
void AdminWindow::add_category()
{
    CategoryDialog dialog(this->catalog, nullptr, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    try
    {
        this->run_locked([this, category = dialog.category()]()
        {
            this->catalog.load(this->data_dir);
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).add_category(category);
            this->catalog.save(this->data_dir);
        });
        emit catalog_changed();
        refresh_categories_table();
        statusBar()->showMessage(tr("Категория добавлена."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Изменение выбранной категории
void AdminWindow::edit_category()
{
    const int category_id = selected_id(ui->categoriesTable);
    const Category* category = nullptr;
    for (const auto& item : this->catalog.get_categories())
    {
        if (item.get_id() == category_id)
        {
            category = &item;
            break;
        }
    }
    if (!category)
    {
        show_error(tr("Выберите категорию в таблице."));
        return;
    }
    CategoryDialog dialog(this->catalog, category, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    try
    {
        this->run_locked([this, category = dialog.category()]()
        {
            this->catalog.load(this->data_dir);
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).edit_category(category);
            this->catalog.save(this->data_dir);
        });
        emit catalog_changed();
        refresh_categories_table();
        statusBar()->showMessage(tr("Категория изменена."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Ответ на выбранный отзыв
void AdminWindow::reply_to_review()
{
    const int review_id = selected_id(ui->reviewsTable);
    if (review_id <= 0)
    {
        show_error(tr("Выберите отзыв в таблице."));
        return;
    }
    bool ok = false;
    const QString text = QInputDialog::getMultiLineText(this, tr("Ответ на отзыв"), tr("Текст ответа:"),
                                                        QString(), &ok);
    if (!ok)
        return;
    try
    {
        this->run_locked([this, review_id, reply = to_model(text.trimmed())]()
        {
            load_reviews(this->data_dir, this->reviews);       // свежие отзывы с диска
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history)
                .reply_to_review(review_id, reply);
            save_reviews(this->data_dir, this->reviews);
        });
        emit reviews_changed();
        refresh_reviews_table();
        statusBar()->showMessage(tr("Ответ сохранён."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Подтверждение выбранного заказа ( заказ уходит в статус «Отправлен»)
void AdminWindow::confirm_order()
{
    const int order_id = selected_id(ui->ordersTable);
    if (order_id <= 0)
    {
        show_error(tr("Выберите заказ в таблице."));
        return;
    }
    try
    {
        this->run_locked([this, order_id]()
        {
            load_orders(this->data_dir, this->orders);         // свежие заказы с диска
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).confirm_order(order_id);
            save_orders(this->data_dir, this->orders);
        });
        emit orders_changed();
        refresh_orders_table();
        statusBar()->showMessage(tr("Заказ подтверждён."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Добавление аккаунта
void AdminWindow::add_user()
{
    UserDialog dialog(nullptr, next_user_id(this->users), this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    try
    {
        this->run_locked([this, user = dialog.user()]()
        {
            load_users(this->data_dir, this->users);           // свежие аккаунты с диска
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).add_user(user);
            save_users(this->data_dir, this->users);
        });
        emit users_changed();
        refresh_users_table();
        statusBar()->showMessage(tr("Аккаунт добавлен."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Изменение выбранного аккаунта
void AdminWindow::edit_user()
{
    const int user_id = selected_id(ui->usersTable);
    const User* user = user_id > 0 ? find_user_by_id(this->users, user_id) : nullptr;
    if (!user)
    {
        show_error(tr("Выберите аккаунт в таблице."));
        return;
    }
    UserDialog dialog(user, user_id, this);
    if (dialog.exec() != QDialog::Accepted)
        return;
    try
    {
        this->run_locked([this, user = dialog.user()]()
        {
            load_users(this->data_dir, this->users);
            Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).edit_user(user);
            save_users(this->data_dir, this->users);
        });
        emit users_changed();
        refresh_users_table();
        statusBar()->showMessage(tr("Аккаунт изменён."), 5000);
    }
    catch (const Error& error) { show_error(error); }
}

// Удаление выбранного аккаунта (свой удалить нельзя)
void AdminWindow::remove_user()
{
    const int user_id = selected_id(ui->usersTable);
    if (user_id <= 0)
    {
        show_error(tr("Выберите аккаунт в таблице."));
        return;
    }
    bool removed = false;
    try
    {
        this->run_locked([this, user_id, &removed]()
        {
            load_users(this->data_dir, this->users);
            removed = Administrator(this->current_user, this->catalog, this->users, this->orders, this->reviews, this->history).remove_user(user_id);
            if (removed)
                save_users(this->data_dir, this->users);
        });
        if (removed)
        {
            emit users_changed();
            refresh_users_table();
            statusBar()->showMessage(tr("Аккаунт удалён."), 5000);
        }
    }
    catch (const Error& error) { show_error(error); }
}

// ID выбранной строки таблицы (0 -- ничего не выбрано)
int AdminWindow::selected_id(QTableWidget* table) const
{
    const auto items = table->selectedItems();
    if (items.empty())
        return 0;

    return items.first()->data(Qt::UserRole).toInt();
}

// Обновление обеих таблиц
void AdminWindow::refresh()
{
    refresh_products_table();
    refresh_categories_table();
    refresh_reviews_table();
    refresh_orders_table();
    refresh_users_table();
}

// Таблица активных товаров всех категорий с поиском (неактивные скрыты, но хранятся в файле)
void AdminWindow::refresh_products_table()
{
    const QString query = ui->adminSearch->text().trimmed();
    ui->productsTable->setRowCount(0);
    ui->undoButton->setEnabled(!this->history.empty());

    int row = 0;
    for (const auto& [category_id, category_products] : this->catalog.get_products())
    {
        for (const auto* product : category_products.get_all_products())
        {
            if (!product->is_active())
                continue;

            const QString name = ProductCard::display_text(product->get_name());
            const QString brand = ProductCard::display_text(product->get_brand());
            if (!query.isEmpty() && !name.contains(query, Qt::CaseInsensitive)
                && !brand.contains(query, Qt::CaseInsensitive))
                continue;

            const auto* warranty = product->get_property_value(1);
            const QString warranty_text = warranty && warranty->get_type() == PropertyType::Integer
                ? QString::number(static_cast<const IntegerPropertyValue&>(*warranty).get_value()) + " мес."
                : QStringLiteral("--");
            insert_row(ui->productsTable, row, product->get_id(),
                       {name, brand, format_price(product->get_price()),
                        QString::number(product->get_quantity()), warranty_text});
            row++;
        }
    }
    statusBar()->showMessage(tr("Товаров: %1").arg(row));
}

// Таблица отзывов с ответами продавца
void AdminWindow::refresh_reviews_table()
{
    ui->reviewsTable->setRowCount(0);

    int row = 0;
    for (const auto& review : this->reviews)
    {
        QString product_name;
        if (const Product* product = this->catalog.find_product(review.get_product_id()))
            product_name = ProductCard::display_text(product->get_name());

        insert_row(ui->reviewsTable, row, review.get_id(),
                   {product_name, QString::number(review.get_rating()), to_qt(review.get_text()),
                    review.has_reply() ? to_qt(review.get_reply()) : QString()});
        row++;
    }
}

// Таблица категорий
void AdminWindow::refresh_categories_table()
{
    ui->categoriesTable->setRowCount(0);

    int row = 0;
    for (const auto& category : this->catalog.get_categories())
    {
        QString parent_name;
        for (const auto& item : this->catalog.get_categories())
        {
            if (item.get_id() == category.get_parent_id())
            {
                parent_name = ProductCard::display_text(item.get_name());
                break;
            }
        }

        insert_row(ui->categoriesTable, row, category.get_id(),
                   {ProductCard::display_text(category.get_name()), parent_name});
        row++;
    }
}

// Таблица всех заказов с подтверждением продавцом
void AdminWindow::refresh_orders_table()
{
    ui->ordersTable->setRowCount(0);

    int row = 0;
    for (const auto& order : this->orders)
    {
        QString buyer_login;
        if (const User* buyer = find_user_by_id(this->users, order.get_buyer_id()))
            buyer_login = to_qt(buyer->get_login());

        QString items_text;
        int total = 0;
        for (const auto& item : order.get_items())
        {
            QString name = QStringLiteral("#%1").arg(item.get_product_id());
            if (const Product* product = this->catalog.find_product(item.get_product_id()))
                name = ProductCard::display_text(product->get_name());
            if (!items_text.isEmpty())
                items_text += QStringLiteral(", ");
            items_text += QStringLiteral("%1 × %2").arg(name).arg(item.get_quantity());
            total += item.get_unit_price() * item.get_quantity();
        }

        insert_row(ui->ordersTable, row, order.get_id(),
                   {buyer_login, items_text, to_qt(order.get_delivery_address()), format_price(total),
                    order.get_status() == OrderStatus::Sent ? tr("Отправлен") : tr("В обработке")});
        row++;
    }
}

// Таблица аккаунтов
void AdminWindow::refresh_users_table()
{
    ui->usersTable->setRowCount(0);

    int row = 0;
    for (const auto& user : this->users)
    {
        QString role_name;
        switch (user.get_role())
        {
        case Role::Buyer: role_name = tr("Покупатель"); break;
        case Role::Administrator: role_name = tr("Администратор"); break;
        }
        insert_row(ui->usersTable, row, user.get_id(),
                   {to_qt(user.get_login()), role_name,
                    to_qt(user.get_phone()), to_qt(user.get_address())});
        row++;
    }
}

// Сообщение в статусную строку
void AdminWindow::show_error(const QString& message) const { statusBar()->showMessage(message, 5000); }
// Ошибка модели в статусную строку
void AdminWindow::show_error(const Error& error) const { statusBar()->showMessage(QString::fromUtf8(error.message()), 5000); }
AdminWindow::~AdminWindow() { delete ui; }
