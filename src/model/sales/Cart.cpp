#include "Cart.h"
#include "../validation.h"
#include "../../storage/input.h"

int Cart::quantity_of(int product_id) const
{
    for (const auto& item : items)
    {
        if (item.get_product_id() == product_id)
            return item.get_quantity();
    }

    return 0;
}

int Cart::total_quantity() const
{
    int total = 0;
    for (const auto& item : items)
        total += item.get_quantity();
    return total;
}

void Cart::add_product(int product_id, int quantity)
{
    for (auto& item : items)
    {
        if (item.get_product_id() == product_id)
        {
            item = CartItem(buyer_id, product_id, item.get_quantity() + quantity);
            return;
        }
    }

    items.emplace_back(buyer_id, product_id, quantity);
}

void Cart::change_quantity(int product_id, int quantity)
{
    if (quantity <= 0)
    {
        remove_product(product_id);
        return;
    }

    for (auto& item : items)
    {
        if (item.get_product_id() == product_id)
        {
            item = CartItem(buyer_id, product_id, quantity);
            return;
        }
    }

    items.emplace_back(buyer_id, product_id, quantity);
}

void Cart::remove_product(int product_id)
{
    for (auto it = items.begin(); it != items.end(); ++it)
    {
        if (it->get_product_id() == product_id)
        {
            items.erase(it);
            return;
        }
    }
}

// Чтение текстовой записи позиции корзины
std::istream& operator>>(std::istream& stream, CartItem& item)
{
    stream >> input::Slot{item.buyer_id, ID_SLOT_WIDTH}
           >> input::Slot{item.product_id, ID_SLOT_WIDTH}
           >> input::Slot{item.quantity, QUANTITY_SLOT_WIDTH};
    if (stream)
    {
        validation::check_int(item.buyer_id, 1, MAX_TEXT_ID, String("идентификатор покупателя"));
        validation::check_int(item.product_id, 1, MAX_TEXT_ID, String("идентификатор товара"));
        validation::check_quantity(item.quantity);
    }
    return stream;
}
// Запись текстовой записи позиции корзины
std::ostream& operator<<(std::ostream& stream, const CartItem& item)
{
    validation::check_int(item.buyer_id, 1, MAX_TEXT_ID, String("идентификатор покупателя"));
    validation::check_int(item.product_id, 1, MAX_TEXT_ID, String("идентификатор товара"));
    validation::check_quantity(item.quantity);
    return stream << input::Slot{item.buyer_id, ID_SLOT_WIDTH}
                  << input::Slot{item.product_id, ID_SLOT_WIDTH}
                  << input::Slot{item.quantity, QUANTITY_SLOT_WIDTH};
}

int CartItem::get_buyer_id() const { return buyer_id; }

int CartItem::get_product_id() const { return product_id; }

int CartItem::get_quantity() const { return quantity; }

int Cart::get_buyer_id() const { return buyer_id; }

const std::vector<CartItem>& Cart::get_items() const { return items; }
void Cart::clear() { items.clear(); }
