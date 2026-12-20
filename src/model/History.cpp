#include "History.h"
#include "catalog/Catalog.h"
#include <algorithm>

// Отмена товара: удаление записи после действия, восстановление прежней записи
void undo_record(const Product& record, const Product& previous, bool had_previous, int category_id, UndoContext& context)
{
    auto& category_products = context.catalog.products_of(category_id);
    category_products.remove_product(record.get_id());
    if (had_previous)
        category_products.add(previous);
}

// Отмена отзыва: по ID -- восстановление прежней записи или удаление добавленной
void undo_record(const Review& record, const Review& previous, bool had_previous, int, UndoContext& context)
{
    const int id = record.get_id();
    const auto it = std::ranges::find_if(context.reviews,
        [id](const Review& review) { return review.get_id() == id; });
    if (it == context.reviews.end())
    {
        if (had_previous)
            context.reviews.push_back(previous);
        return;
    }
    if (had_previous)
        *it = previous;
    else
        context.reviews.erase(it);
}

// Отмена аккаунта: по ID -- восстановление прежней записи или удаление добавленной
void undo_record(const User& record, const User& previous, bool had_previous, int, UndoContext& context)
{
    const int id = record.get_id();
    const auto it = std::ranges::find_if(context.users,
        [id](const User& user) { return user.get_id() == id; });
    if (it == context.users.end())
    {
        if (had_previous)
            context.users.push_back(previous);
        return;
    }

    if (had_previous)
        *it = previous;
    else
        context.users.erase(it);
}

// Отмена корзины: восстановление снимка до изменения
void CartChange::undo(UndoContext& context) const
{
    context.cart = Cart(context.cart.get_buyer_id());
    for (const auto& item : this->cart)
        context.cart.add_product(item.get_product_id(), item.get_quantity());
}

Change::Target target_of(const Product&) { return Change::Target::Catalog; }
Change::Target target_of(const Review&) { return Change::Target::Reviews; }
Change::Target target_of(const User&) { return Change::Target::Users; }

CartChange::CartChange(std::vector<CartItem> cart) : cart(std::move(cart)) {}
Change::Target CartChange::target() const { return Target::Cart; }

History::~History() { clear(); }
void History::push(Change* change) { stack.push(change); }
Change* History::pop() { Change* change = stack.top(); stack.pop(); return change; }
bool History::empty() const { return stack.empty(); }
void History::clear() { while (!stack.empty()) { delete stack.top(); stack.pop(); } }
Change::~Change() = default;
