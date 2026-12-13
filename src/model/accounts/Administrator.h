#pragma once
#include "User.h"
#include <vector>

class Catalog;
class Category;
class History;
class Order;
class Product;
class PropertyDefinition;
class Review;

// Администратор: категории и их свойства, аккаунты, товары, заказы и отзывы
class Administrator : public User
{
private:
    Catalog* catalog = nullptr;
    std::vector<User>* users = nullptr;
    std::vector<Order>* orders = nullptr;
    std::vector<Review>* reviews = nullptr;
    History* history = nullptr;

public:
    Administrator(const User& user, Catalog& catalog, std::vector<User>& users,
                  std::vector<Order>& orders, std::vector<Review>& reviews, History& history);

    void add_category(const Category& category);             // Добавить категорию (с отменой)
    void edit_category(const Category& category);            // Изменить категорию (с отменой)
    void add_property(int category_id, const PropertyDefinition& property);  // Новое свойство, только необязательное

    void add_user(const User& user);                         // Добавить аккаунт (с отменой)
    void edit_user(const User& user);                        // Изменить аккаунт (с отменой)
    bool remove_user(int id);                                // Удалить аккаунт; себя удалить нельзя (с отменой)

    void add_product(const Product& product);                // Добавить товар (с отменой)
    void edit_product(const Product& product);               // Изменить товар (с отменой)
    void remove_product(int product_id);                     // Удалить товар (с отменой)
    void confirm_order(int order_id);                        // Подтвердить заказ
    void reply_to_review(int review_id, const String& text); // Ответить на отзыв (с отменой)
};
