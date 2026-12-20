#pragma once
#include "User.h"
#include <vector>

class Cart;
class Catalog;
class History;
class Order;
class Review;

// Покупатель: операции с корзиной, заказами и отзывами
class Buyer : public User
{
public:
    explicit Buyer(const User& user);

    void add_to_cart(int product_id, Cart& cart, const Catalog& catalog, History& history);
    void remove_from_cart(int product_id, Cart& cart, History& history);
    void clear_cart(Cart& cart, History& history);

    bool place_order(const String& address, Cart& cart, Catalog& catalog, std::vector<Order>& orders);
    void submit_review(int product_id, int rating, const String& text,
                       const std::vector<Order>& orders, std::vector<Review>& reviews, History& history);
};
