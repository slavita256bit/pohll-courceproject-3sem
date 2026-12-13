#pragma once
#include "../../containers/String.h"
#include "../../storage/input.h"
#include <istream>
#include <ostream>
#include <set>
#include <vector>

enum class OrderStatus
{
    Pending,
    Sent
};

// Позиция заказа: товар, количество и цена единицы при оформлении (копейки)
class OrderItem
{
private:
    int product_id = 0;                                      // Товар
    int quantity = 0;                                        // Количество
    int unit_price = 0;                                      // Цена единицы при оформлении

public:
    OrderItem() = default;
    OrderItem(int product_id, int quantity, int unit_price)
        : product_id(product_id), quantity(quantity), unit_price(unit_price) {}

    int get_product_id() const;                              // Товар
    int get_quantity() const;                                // Количество
    int get_unit_price() const;                              // Цена единицы при оформлении

    void read_binary(std::istream& stream);                  // Чтение бинарной записи одной строкой полей
    void write_binary(std::ostream& stream) const;           // Запись бинарной записи одной строкой полей

    bool operator<(const OrderItem& other) const;            // Порядок позиций -- по товару
};

class Order
{
private:
    int id = 0;                                              // Идентификатор заказа
    int buyer_id = 0;                                        // Покупатель
    String delivery_address;                                 // Адрес при оформлении
    OrderStatus status = OrderStatus::Pending;               // Состояние
    std::set<OrderItem> items;                               // Товарные позиции (по ID товара, без повторов)

public:
    Order() = default;
    Order(int id, int buyer_id) : id(id), buyer_id(buyer_id) {}

    int get_id() const;                                      // Идентификатор заказа
    int get_buyer_id() const;                                // Покупатель
    const String& get_delivery_address() const;              // Адрес при оформлении
    OrderStatus get_status() const;                          // Состояние
    const std::set<OrderItem>& get_items() const;            // Товарные позиции

    void set_delivery_address(const String& address);        // Установить адрес доставки
    void add_item(const OrderItem& item);                    // Добавить товарную позицию
    void confirm();                                          // Подтверждение продавцом

    void read_binary(std::istream& stream);                  // Чтение бинарной записи одной строкой полей
    void write_binary(std::ostream& stream) const;           // Запись бинарной записи одной строкой полей

    // Файлы orders/<buyer_id>.bin и операции со списком заказов (определения -- в Order.cpp)
    friend void load_orders(const String& directory, std::vector<Order>& orders);  // Загрузка всех orders/*.bin
    friend void save_orders(const String& directory, const std::vector<Order>& orders);  // Сохранение по покупателям
    friend int next_order_id(const std::vector<Order>& orders);      // Свободный идентификатор заказа
    friend Order* find_order(std::vector<Order>& orders, int order_id);  // Поиск заказа по ID
    friend std::vector<const Order*> orders_of_buyer(const std::vector<Order>& orders, int buyer_id);  // Заказы покупателя
    friend bool has_ordered(const std::vector<Order>& orders, int buyer_id, int product_id);  // Покупал ли товар (для отзыва)
    friend const Order* find_order(const std::vector<Order>& orders, int order_id);
};
