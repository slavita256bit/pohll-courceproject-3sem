#include "Buyer.h"
#include "../History.h"
#include "../catalog/Catalog.h"
#include "../catalog/Product.h"
#include "../sales/Cart.h"
#include "../sales/Order.h"
#include "../sales/Review.h"
#include "../validation.h"
#include "../../errors/ContainerError.h"
#include "../../errors/InputError.h"
#include <algorithm>

Buyer::Buyer(const User& user) : User(user) {}

// +1 товара в корзину, но не больше остатка
void Buyer::add_to_cart(int product_id, Cart& cart, const Catalog& catalog, History& history)
{
    const Product* product = catalog.find_product(product_id);
    if (!product || !product->is_active())
        throw ContainerError(ErrorCode::ObjectNotFound, "Товар не найден", product_id);

    const int current = cart.quantity_of(product_id);
    if (current < product->get_quantity())
    {
        history.push(new CartChange(cart.get_items()));
        cart.add_product(product_id, 1);
    }
}

// −1 товара из корзины
void Buyer::remove_from_cart(int product_id, Cart& cart, History& history)
{
    const int current = cart.quantity_of(product_id);
    if (current > 0)
    {
        history.push(new CartChange(cart.get_items()));
        cart.change_quantity(product_id, current - 1);
    }
}

// Очистка корзины
void Buyer::clear_cart(Cart& cart, History& history)
{
    if (!cart.get_items().empty())
    {
        history.push(new CartChange(cart.get_items()));
        cart.clear();
    }
}

// Оформление заказа: остатки перепроверяются, затем списываются, заказ сохраняется, корзина очищается
bool Buyer::place_order(const String& address, Cart& cart, Catalog& catalog, std::vector<Order>& orders)
{
    validation::check_text(address, String("адрес доставки"));
    if (cart.get_items().empty())
        return false;

    // Повторная проверка остатков по актуальному каталогу
    for (const auto& item : cart.get_items())
    {
        const Product* product = catalog.find_product(item.get_product_id());
        if (!product || !product->is_active() || product->get_quantity() < item.get_quantity())
            throw InputError(ErrorCode::ValueOutOfRange, "Недостаточно товара на складе", "остаток");
    }

    Order order(next_order_id(orders), this->get_id());
    order.set_delivery_address(address);
    for (const auto& item : cart.get_items())
    {
        const Product* product = catalog.find_product(item.get_product_id());
        order.add_item(OrderItem(item.get_product_id(), item.get_quantity(), product->get_price()));
    }

    // Списание остатков
    for (const auto& item : cart.get_items())
        catalog.find_product(item.get_product_id())->decrease_quantity(item.get_quantity());

    orders.push_back(std::move(order));
    cart.clear();
    return true;
}

// Отзыв на товар, который покупатель заказывал (один отзыв на товар, редактируемый)
void Buyer::submit_review(int product_id, int rating, const String& text,
                          const std::vector<Order>& orders, std::vector<Review>& reviews, History& history)
{
    if (!has_ordered(orders, this->get_id(), product_id))
        throw InputError(ErrorCode::InvalidField, "Отзыв доступен только на заказанный товар", "товар");

    const int buyer_id = this->get_id();
    const auto existing = std::ranges::find_if(reviews,
        [product_id, buyer_id](const Review& review)
        {
            return review.get_product_id() == product_id && review.get_buyer_id() == buyer_id;
        });
    if (existing != reviews.end())
    {
        Review previous = *existing;
        existing->set_review(rating, text);
        history.push(new RecordChange<Review>(*existing, std::move(previous), true));
        return;
    }

    int id = 1;
    for (const auto& review : reviews)
        id = std::max(id, review.get_id() + 1);

    reviews.emplace_back(id, product_id, this->get_id(), rating, text);
    history.push(new RecordChange<Review>(reviews.back()));
}
