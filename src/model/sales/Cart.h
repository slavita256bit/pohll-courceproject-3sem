#pragma once
#include <istream>
#include <ostream>
#include <vector>

// Позиция корзины: покупатель, товар, количество
class CartItem
{
private:
    int buyer_id = 0;                                        // Покупатель
    int product_id = 0;                                      // Товар
    int quantity = 0;                                        // Количество

public:
    CartItem() = default;
    CartItem(int buyer_id, int product_id, int quantity)
        : buyer_id(buyer_id), product_id(product_id), quantity(quantity) {}

    int get_buyer_id() const;                                // Покупатель
    int get_product_id() const;                              // Товар
    int get_quantity() const;                                // Количество

    friend std::istream& operator>>(std::istream& stream, CartItem& item);             // Чтение текстовой записи
    friend std::ostream& operator<<(std::ostream& stream, const CartItem& item);      // Запись текстовой записи
};

// Корзина покупателя
class Cart
{
private:
    int buyer_id = 0;
    std::vector<CartItem> items;

public:
    explicit Cart(int buyer_id = 0) : buyer_id(buyer_id) {}

    int get_buyer_id() const;                                // Покупатель корзины
    const std::vector<CartItem>& get_items() const;          // Позиции корзины

    int quantity_of(int product_id) const;                   // Количество товара в корзине
    int total_quantity() const;                              // Общее число товаров
    void add_product(int product_id, int quantity);          // Добавить количество (не больше остатка -- проверяет вызывающий)
    void change_quantity(int product_id, int quantity);      // Установить количество; 0 -- удалить позицию
    void remove_product(int product_id);
    void clear();
};
