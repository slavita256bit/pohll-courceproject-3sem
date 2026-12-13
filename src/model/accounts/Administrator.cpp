#include "Administrator.h"
#include "../History.h"
#include "../catalog/Catalog.h"
#include "../catalog/Category.h"
#include "../catalog/Product.h"
#include "../catalog/PropertyDefinition.h"
#include "../sales/Order.h"
#include "../sales/Review.h"
#include "../../errors/ContainerError.h"
#include "../../errors/InputError.h"
#include <algorithm>
#include <vector>

Administrator::Administrator(const User& user, Catalog& catalog, std::vector<User>& users,
                             std::vector<Order>& orders, std::vector<Review>& reviews, History& history)
    : User(user), catalog(&catalog), users(&users), orders(&orders), reviews(&reviews), history(&history) {}

// Подтверждение заказа
void Administrator::confirm_order(int order_id)
{
    for (auto& order : *this->orders)
    {
        if (order.get_id() == order_id)
        {
            order.confirm();
            return;
        }
    }

    throw ContainerError(ErrorCode::ObjectNotFound, "Заказ не найден", order_id);
}

// Ответ на отзыв (с записью в стек отмены)
void Administrator::reply_to_review(int review_id, const String& text)
{
    for (auto& review : *this->reviews)
    {
        if (review.get_id() == review_id)
        {
            Review previous = review;
            review.set_reply(text);
            if (history)
                history->push(new RecordChange<Review>(review, std::move(previous), true));
            return;
        }
    }

    throw ContainerError(ErrorCode::ObjectNotFound, "Отзыв не найден", review_id);
}

// Новое свойство категории; при редактировании существующей категории -- только необязательное
void Administrator::add_property(int category_id, const PropertyDefinition& property)
{
    for (auto& category : this->catalog->get_categories())
    {
        if (category.get_id() != category_id)
            continue;

        if (property.is_required())
            throw InputError(ErrorCode::InvalidField, "Новое свойство может быть только необязательным", property.get_name());

        // Новый ID выше всех характеристик цепочки: собственных и наследуемых
        std::vector<PropertyDefinition> chain;
        category.collect_properties(this->catalog->get_categories(), chain);
        int max_id = 0;
        for (const auto& existing : chain)
            max_id = std::max(max_id, existing.get_id());

        Category updated = category;
        updated.add_property(PropertyDefinition(max_id + 1, property.get_name(), property.get_type(), false));
        this->catalog->edit_category(updated);
        return;
    }

    throw ContainerError(ErrorCode::ObjectNotFound, "Категория не найдена", category_id);
}

// Добавление аккаунта (с записью в стек отмены)
void Administrator::add_user(const User& user)
{
    if (find_user_by_login(*this->users, user.get_login()))
        throw ContainerError(ErrorCode::ValueOutOfRange, "Логин уже занят", user.get_id());

    this->users->push_back(user);
    if (history)
    {
        history->push(new RecordChange<User>(user));
    }
}

// Замена аккаунта по ID (с записью в стек отмены); логин должен остаться уникальным
void Administrator::edit_user(const User& user)
{
    if (const User* same_login = find_user_by_login(*this->users, user.get_login()))
    {
        if (same_login->get_id() != user.get_id())
            throw ContainerError(ErrorCode::ValueOutOfRange, "Логин уже занят", user.get_id());
    }

    User* existing = find_user_by_id(*this->users, user.get_id());
    if (!existing)
        throw ContainerError(ErrorCode::ObjectNotFound, "Аккаунт не найден", user.get_id());

    User previous = *existing;
    *existing = user;
    if (history)
        history->push(new RecordChange<User>(user, std::move(previous), true));
}

// Удаление аккаунта; свой аккаунт удалить нельзя (с записью в стек отмены)
bool Administrator::remove_user(int id)
{
    if (id == this->get_id())
        throw InputError(ErrorCode::InvalidField, "Нельзя удалить свой аккаунт", "аккаунт");

    const auto it = std::find_if(this->users->begin(), this->users->end(),
        [id](const User& user) { return user.get_id() == id; });
    if (it == this->users->end())
        return false;

    User previous = *it;
    this->users->erase(it);
    if (history)
        history->push(new RecordChange<User>(previous, previous, true));

    return true;
}

void Administrator::add_category(const Category& category) { this->catalog->add_category(category); }
void Administrator::edit_category(const Category& category) { this->catalog->edit_category(category); }
void Administrator::add_product(const Product& product) { this->catalog->add_product(product); }
void Administrator::edit_product(const Product& product) { this->catalog->edit_product(product); }
void Administrator::remove_product(int product_id) { this->catalog->delete_product(product_id); }
