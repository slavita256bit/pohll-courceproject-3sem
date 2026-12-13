#pragma once
#include "../model/accounts/User.h"
#include <QMainWindow>
#include <functional>
#include <vector>

class Catalog;
class Category;
class Error;
class History;
class Order;
class Product;
class Review;
class QTableWidget;

namespace Ui { class AdminWindow; }

// Действие под блокировкой lock-файла данных (несколько экземпляров приложения)
using LockedAction = std::function<void(const std::function<void()>&)>;

class AdminWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit AdminWindow(const User& current_user, Catalog& catalog, std::vector<Review>& reviews,
                         std::vector<Order>& orders, std::vector<User>& users, History& history,
                         const String& data_dir, LockedAction run_locked, QWidget* parent = nullptr);
    ~AdminWindow() override;

    void refresh();                                          // Обновление всех таблиц

signals:
    void catalog_changed();
    void reviews_changed();
    void orders_changed();
    void users_changed();
    void undo_requested();

private:
    Ui::AdminWindow* ui = nullptr;
    User current_user;                                       // Текущий администратор (нельзя удалить себя)
    Catalog& catalog;
    std::vector<Review>& reviews;
    std::vector<Order>& orders;
    std::vector<User>& users;
    History& history;
    String data_dir;                                         // Каталог данных приложения
    LockedAction run_locked;                                 // Выполнение операции под блокировкой данных

    int selected_id(QTableWidget* table) const;              // ID выбранной строки таблицы (0 -- нет выбора)
    void show_error(const QString& message) const;           // Сообщение в статусную строку
    void show_error(const Error& error) const;               // Ошибка модели в статусную строку

    void add_product();                                      // Добавление/изменение/удаление товара одной операцией под lock
    void add_category();                                     // Добавление/изменение категории
    void reply_to_review();                                  // Ответ на отзыв
    void confirm_order();                                    // Подтверждение заказа
    void add_user();                                         // Добавление/изменение/удаление аккаунта
    void edit_product();
    void remove_product();
    void edit_category();
    void edit_user();
    void remove_user();

    void refresh_products_table();
    void refresh_categories_table();
    void refresh_reviews_table();
    void refresh_orders_table();
    void refresh_users_table();
};
