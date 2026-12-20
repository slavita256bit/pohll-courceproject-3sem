#pragma once
#include "User.h"
#include <vector>

class Catalog;
class History;
class Order;
class PropertyDefinition;
class Review;

// Администратор: характеристики категорий, аккаунты, заказы и отзывы
class Administrator : public User
{
public:
    explicit Administrator(const User& user);

    void add_property(int category_id, const PropertyDefinition& property, Catalog& catalog);

    void add_user(const User& user, std::vector<User>& users, History& history);
    void edit_user(const User& user, std::vector<User>& users, History& history);
    bool remove_user(int id, std::vector<User>& users, History& history);

    void confirm_order(int order_id, std::vector<Order>& orders);
    void reply_to_review(int review_id, const String& text, std::vector<Review>& reviews, History& history);
};
