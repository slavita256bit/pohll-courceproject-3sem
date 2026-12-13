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

Buyer::Buyer(const User& user, Cart& cart, Catalog& catalog, std::vector<Order>& orders,
             std::vector<Review>& reviews, History& history)
    : User(user), cart(&cart), catalog(&catalog), orders(&orders), reviews(&reviews), history(&history) {}

// +1 товара в корзину, но не больше остатка
void Buyer::add_to_cart(int product_id)
{
    const Product* product = this->catalog->find_product(product_id);
    if (!product || !product->is_active())
        throw ContainerError(ErrorCode::ObjectNotFound, "Товар не найден", product_id);

    if (history)
    {
        history->push(new CartChange(this->cart->get_items()));
    }

    const int current = this->cart->quantity_of(product_id);
    if (current < product->get_quantity())
        this->cart->add_product(product_id, 1);
}

// −1 товара из корзины
void Buyer::remove_from_cart(int product_id)
{
    if (history)
    {
        history->push(new CartChange(this->cart->get_items()));
    }

    const int current = this->cart->quantity_of(product_id);
    if (current > 0)
        this->cart->change_quantity(product_id, current - 1);
}

// Очистка корзины
void Buyer::clear_cart()
{
    if (history)
    {
        history->push(new CartChange(this->cart->get_items()));
    }

    this->cart->clear();
}

// Оформление заказа: остатки перепроверяются, затем списываются, заказ сохраняется, корзина очищается
bool Buyer::place_order(const String& address)
{
    validation::check_text(address, String("адрес доставки"));
    if (this->cart->get_items().empty())
        return false;

    // Повторная проверка остатков по актуальному каталогу
    for (const auto& item : this->cart->get_items())
    {
        const Product* product = this->catalog->find_product(item.get_product_id());
        if (!product || !product->is_active() || product->get_quantity() < item.get_quantity())
            throw InputError(ErrorCode::ValueOutOfRange, "Недостаточно товара на складе", "остаток");
    }

    Order order(next_order_id(*this->orders), this->get_id());
    order.set_delivery_address(address);
    for (const auto& item : this->cart->get_items())
    {
        const Product* product = this->catalog->find_product(item.get_product_id());
        order.add_item(OrderItem(item.get_product_id(), item.get_quantity(), product->get_price()));
    }

    // Списание остатков
    for (const auto& item : this->cart->get_items())
        this->catalog->find_product(item.get_product_id())->decrease_quantity(item.get_quantity());

    this->orders->push_back(order);
    this->cart->clear();
    return true;
}

// Отзыв на товар, который покупатель заказывал (один отзыв на товар, редактируемый)
bool Buyer::submit_review(int product_id, int rating, const String& text)
{
    if (!has_ordered(*this->orders, this->get_id(), product_id))
        throw InputError(ErrorCode::InvalidField, "Отзыв доступен только на заказанный товар", "товар");

    const int buyer_id = this->get_id();
    const auto existing = std::find_if(this->reviews->begin(), this->reviews->end(),
        [product_id, buyer_id](const Review& review)
        {
            return review.get_product_id() == product_id && review.get_buyer_id() == buyer_id;
        });
    if (existing != this->reviews->end())
    {
        Review previous = *existing;
        existing->set_review(rating, text);
        if (history)
            history->push(new RecordChange<Review>(*existing, std::move(previous), true));
        return true;
    }

    int id = 1;
    for (const auto& review : *this->reviews)
        id = std::max(id, review.get_id() + 1);

    this->reviews->emplace_back(id, product_id, this->get_id(), rating, text);
    if (history)
    {
        history->push(new RecordChange<Review>(this->reviews->back()));
    }
    return true;
}
