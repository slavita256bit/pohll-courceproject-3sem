#include "Administrator.h"
#include "../History.h"
#include "../catalog/Catalog.h"
#include "../catalog/Category.h"
#include "../catalog/PropertyDefinition.h"
#include "../sales/Order.h"
#include "../sales/Review.h"
#include "../../errors/ContainerError.h"
#include "../../errors/InputError.h"
#include <algorithm>
#include <vector>

Administrator::Administrator(const User& user) : User(user) {}

// Подтверждение заказа
void Administrator::confirm_order(int order_id, std::vector<Order>& orders)
{
    for (auto& order : orders)
    {
        if (order.get_id() == order_id)
        {
            order.confirm();
            return;
        }
    }

    throw ContainerError(ErrorCode::ObjectNotFound, "Заказ не найден", order_id);
}

// Ответ на отзыв с записью в историю изменений
void Administrator::reply_to_review(int review_id, const String& text,
                                    std::vector<Review>& reviews, History& history)
{
    for (auto& review : reviews)
    {
        if (review.get_id() == review_id)
        {
            Review previous = review;
            review.set_reply(text);
            history.push(new RecordChange<Review>(review, std::move(previous), true));
            return;
        }
    }

    throw ContainerError(ErrorCode::ObjectNotFound, "Отзыв не найден", review_id);
}

// Новое свойство категории; при редактировании существующей категории -- только необязательное
void Administrator::add_property(int category_id, const PropertyDefinition& property, Catalog& catalog)
{
    for (auto& category : catalog.get_categories())
    {
        if (category.get_id() != category_id)
            continue;

        if (property.is_required())
            throw InputError(ErrorCode::InvalidField, "Новое свойство может быть только необязательным", property.get_name());

        // Новый ID выше всех характеристик цепочки: собственных и наследуемых
        std::vector<PropertyDefinition> chain;
        category.collect_properties(catalog.get_categories(), chain);
        int max_id = 0;
        for (const auto& existing : chain)
            max_id = std::max(max_id, existing.get_id());

        Category updated = category;
        updated.add_property(PropertyDefinition(max_id + 1, property.get_name(), property.get_type(), false));
        catalog.edit_category(updated);
        return;
    }

    throw ContainerError(ErrorCode::ObjectNotFound, "Категория не найдена", category_id);
}

// Добавление аккаунта с записью в историю изменений
void Administrator::add_user(const User& user, std::vector<User>& users, History& history)
{
    if (find_user_by_login(users, user.get_login()))
        throw ContainerError(ErrorCode::ValueOutOfRange, "Логин уже занят", user.get_id());
    if (find_user_by_id(users, user.get_id()))
        throw ContainerError(ErrorCode::ValueOutOfRange, "Идентификатор аккаунта уже занят", user.get_id());

    users.push_back(user);
    history.push(new RecordChange<User>(user));
}

// Замена аккаунта по ID с записью в историю изменений; логин должен остаться уникальным
void Administrator::edit_user(const User& user, std::vector<User>& users, History& history)
{
    if (const User* same_login = find_user_by_login(users, user.get_login()))
    {
        if (same_login->get_id() != user.get_id())
            throw ContainerError(ErrorCode::ValueOutOfRange, "Логин уже занят", user.get_id());
    }

    User* existing = find_user_by_id(users, user.get_id());
    if (!existing)
        throw ContainerError(ErrorCode::ObjectNotFound, "Аккаунт не найден", user.get_id());

    User previous = *existing;
    *existing = user;
    history.push(new RecordChange<User>(user, std::move(previous), true));
}

// Удаление аккаунта с записью в историю изменений; свой аккаунт удалить нельзя
bool Administrator::remove_user(int id, std::vector<User>& users, History& history)
{
    if (id == this->get_id())
        throw InputError(ErrorCode::InvalidField, "Нельзя удалить свой аккаунт", "аккаунт");

    const auto it = std::ranges::find_if(users,
        [id](const User& user) { return user.get_id() == id; });
    if (it == users.end())
        return false;

    User previous = *it;
    users.erase(it);
    history.push(new RecordChange<User>(previous, previous, true));

    return true;
}
