#pragma once
#include "CartDialog.h"
#include "../model/History.h"
#include "../model/accounts/User.h"
#include "../model/catalog/Catalog.h"
#include "../model/sales/Cart.h"
#include "../model/sales/Order.h"
#include "../model/sales/Review.h"
#include "../storage/FileLock.h"
#include <QMainWindow>
#include <vector>

namespace Ui { class MainWindow; }

class AdminWindow;
class Product;
class ProductCard;
class ProductFilter;
class ProductWindow;
class OrdersDialog;
class QComboBox;
class QCheckBox;
class QDoubleSpinBox;
class QSpinBox;
class QResizeEvent;
class QShowEvent;
class QWidget;

// Контролы одного фильтра по характеристике категории
struct FilterControl
{
    PropertyDefinition definition;
    QWidget* row = nullptr;
    QComboBox* combo = nullptr;                              // Текстовое/логическое значение
    QCheckBox* any_box = nullptr;                            // «Любое» для числовых диапазонов
    QSpinBox* min_spin = nullptr;
    QSpinBox* max_spin = nullptr;
    QDoubleSpinBox* min_double = nullptr;
    QDoubleSpinBox* max_double = nullptr;

    bool is_active() const;                                  // Задано ли условие (не «Любое»)
    void reset();                                            // Сброс к «Любое»
    void add_condition(ProductFilter& filter) const;         // Условие этого контрола в фильтр
};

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
    PropertyDefinition warranty{1, String("Гарантия"), PropertyType::Integer, true};
    User current_user;
    std::vector<User>& users;                                // Все аккаунты (users.txt)
    History history;                                         // Единый стек отмены всех действий
    Catalog catalog;
    std::vector<Review> reviews;                             // Все отзывы (replies.bin)
    std::vector<Order> orders;                               // Все заказы (orders/*.bin)
    Cart cart;                                               // Корзина текущего пользователя
    std::vector<PropertyDefinition> leaf_properties;         // Свойства текущей конечной категории
    std::vector<FilterControl> filter_controls;             // Динамические фильтры
    int filters_category = -1;                               // Категория, под которую собраны фильтры
    bool catalog_dirty = true;                               // Каталог изменился -- перестроить характеристики и фильтры
    std::vector<ProductCard*> cards;
    CartDialog* cart_dialog = nullptr;
    OrdersDialog* orders_dialog = nullptr;
    ProductWindow* product_window = nullptr;
    AdminWindow* admin_window = nullptr;                     // Открытая админка (закрывается при смене аккаунта/роли)
    int column_count = 0;

    static String data_directory();

    // Операция чтения/записи данных под блокировкой lock-файла (несколько экземпляров приложения)
    template<typename F>
    auto with_data_lock(F&& action) -> decltype(action())
    {
        FileLock lock(data_directory() + "/.lock");
        return action();
    }
    void load_all();                                         // Все данные под lock
    void reload_data();                                      // Каталог, отзывы, заказы с диска (под lock)
    void save_affected(const Change& change);                // Сохранение только затронутой отменой коллекции (под lock)
    void refresh_views();                                    // Перестроение дерева категорий, карточек и значка корзины
    std::vector<CartEntry> cart_entries() const;             // Корзина с указателями на товары
    void change_password();                                 // Смена пароля текущего аккаунта
    void rebuild_filters();                                  // Фильтры по свойствам текущей категории
    void ensure_data_images();
    void load_catalog();
    void build_category_tree();
    void select_first_leaf();
    void load_cart();
    void save_cart();
    void clear_cart();
    void checkout();
    void undo_last();
    void submit_review(int product_id, int rating, const QString& text);
    void update_catalog();
    void reset_filters();
    ProductFilter build_filter() const;
    void arrange_cards();
    void show_product(const Product& product);
    void show_cart();
    void show_orders();
    void update_cart_badge();
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;
};
