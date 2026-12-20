#pragma once
#include "CartDialog.h"
#include "CatalogBrowser.h"
#include "../model/History.h"
#include "../model/accounts/User.h"
#include "../model/catalog/Catalog.h"
#include "../model/sales/Cart.h"
#include "../model/sales/Order.h"
#include "../model/sales/Review.h"
#include <QMainWindow>
#include <vector>

namespace Ui { class MainWindow; }

class AdminWindow;
class Product;
class ProductWindow;
class OrdersDialog;
class QResizeEvent;
class QShowEvent;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(const User& user, std::vector<User>& users, QWidget* parent = nullptr);
    ~MainWindow() override;

    void add_to_cart(const Product& product);
    void remove_from_cart(const Product& product);
    int cart_quantity(int product_id) const;

signals:
    void cart_changed();
    void reviews_changed();
    void orders_changed();

private:
    Ui::MainWindow* ui = nullptr;
    User current_user;
    std::vector<User>& users;                                // Все аккаунты (users.txt)
    History history;                                         // Общая история изменений текущей сессии
    Catalog catalog;
    std::vector<Review> reviews;                             // Все отзывы (replies.bin)
    std::vector<Order> orders;                               // Все заказы (orders/*.bin)
    Cart cart;                                               // Корзина текущего пользователя
    CatalogBrowser* browser = nullptr;                       // Браузер каталога (дерево, фильтры, карточки)
    CartDialog* cart_dialog = nullptr;
    OrdersDialog* orders_dialog = nullptr;
    ProductWindow* product_window = nullptr;
    AdminWindow* admin_window = nullptr;                     // Открытая админка (закрывается при смене аккаунта/роли)

    static String data_directory();

    void load_all();                                         // Загрузка всех данных
    void reload_data();                                      // Каталог, отзывы и заказы с диска
    void save_affected(const Change& change);                // Сохранение только затронутой отменой коллекции
    void refresh_views();                                    // Перестроение дерева категорий, карточек и значка корзины
    std::vector<CartEntry> cart_entries() const;             // Корзина с указателями на товары
    void change_password();                                 // Смена пароля текущего аккаунта
    void load_cart();
    void save_cart();
    void clear_cart();
    void checkout();
    void undo_last();
    void submit_review(int product_id, int rating, const QString& text);
    void show_product(const Product& product);
    void show_cart();
    void show_orders();
    void update_cart_badge();
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;
};
