#pragma once
#include "User.h"
#include <vector>

class Cart;
class Catalog;
class History;
class Order;
class Review;

// Покупатель: корзина, заказы и отзывы поверх коллекций приложения
class Buyer : public User
{
private:
    Cart* cart = nullptr;
    Catalog* catalog = nullptr;
    std::vector<Order>* orders = nullptr;
    std::vector<Review>* reviews = nullptr;
    History* history = nullptr;

public:
    Buyer(const User& user, Cart& cart, Catalog& catalog, std::vector<Order>& orders,
          std::vector<Review>& reviews, History& history);

    void add_to_cart(int product_id);                        // +1, но не больше остатка (со снимком корзины в отмене)
    void remove_from_cart(int product_id);                   // −1 (со снимком корзины в отмене)
    void clear_cart();                                       // Очистка корзины (со снимком в отмене)

    bool place_order(const String& address);                 // Оформление заказа: проверка остатков, списание, заказ
    bool submit_review(int product_id, int rating, const String& text);  // Отзыв только на заказанный товар
};
