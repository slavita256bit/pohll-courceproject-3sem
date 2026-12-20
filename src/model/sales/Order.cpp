#include "Order.h"
#include "../../errors/ErrorFile.h"
#include "../../storage/BinaryFile.h"
#include "../../storage/File.h"
#include "../../storage/input.h"
#include <algorithm>
#include <filesystem>
#include <format>
#include <map>

// Загрузка всех файлов заказов orders/*.bin в список (отсутствующий каталог -- пустой список)
void load_orders(const String& directory, std::vector<Order>& orders)
{
    orders.clear();
    const String orders_dir = directory + "/orders";
    std::error_code error;
    if (!std::filesystem::is_directory(std::filesystem::path(orders_dir.begin(), orders_dir.end()), error))
        return;

    for (const auto& entry : std::filesystem::directory_iterator(
             std::filesystem::path(orders_dir.begin(), orders_dir.end()), error))
    {
        if (error || !entry.is_regular_file() || entry.path().extension() != ".bin")
            continue;

        const String path(entry.path().string().c_str());
        try
        {
            for (const auto& order : BinaryFile<Order>(path).load())
                orders.push_back(order);
        }
        catch (const ErrorFile& file_error)
        {
            if (file_error.get_code() != static_cast<int>(ErrorCode::FileOpen))
                throw;
        }
    }
}

// Сохранение: заказы каждого покупателя -- в свой файл orders/<buyer_id>.bin
void save_orders(const String& directory, const std::vector<Order>& orders)
{
    const String orders_dir = directory + "/orders";
    File::create_directories(orders_dir);

    std::map<int, std::vector<Order>> by_buyer;
    for (const auto& order : orders)
        by_buyer[order.get_buyer_id()].push_back(order);

    for (const auto& [buyer_id, buyer_orders] : by_buyer)
    {
        const String path(std::format("{}/{}.bin", orders_dir, buyer_id).c_str());
        BinaryFile<Order>(path).save(buyer_orders);
    }
}

// Свободный идентификатор заказа
int next_order_id(const std::vector<Order>& orders)
{
    int max_id = 0;
    for (const auto& order : orders)
        max_id = std::max(max_id, order.get_id());
    return max_id + 1;
}

// Поиск заказа по ID
Order* find_order(std::vector<Order>& orders, int order_id)
{
    for (auto& order : orders)
    {
        if (order.get_id() == order_id)
            return &order;
    }

    return nullptr;
}

const Order* find_order(const std::vector<Order>& orders, int order_id)
{
    for (const auto& order : orders)
    {
        if (order.get_id() == order_id)
            return &order;
    }

    return nullptr;
}

// Заказы покупателя
std::vector<const Order*> orders_of_buyer(const std::vector<Order>& orders, int buyer_id)
{
    std::vector<const Order*> result;
    for (const auto& order : orders)
    {
        if (order.get_buyer_id() == buyer_id)
            result.push_back(&order);
    }

    return result;
}

// Покупал ли товар хотя бы в одном заказе (любой статус)
bool has_ordered(const std::vector<Order>& orders, int buyer_id, int product_id)
{
    for (const auto& order : orders)
    {
        if (order.get_buyer_id() != buyer_id)
            continue;
        for (const auto& item : order.get_items())
        {
            if (item.get_product_id() == product_id)
                return true;
        }
    }

    return false;
}

// Подтверждение заказа переводит его в отправленный
void Order::confirm() { this->status = OrderStatus::Sent; }
// Порядок позиций заказа -- по ID товара
bool OrderItem::operator<(const OrderItem& other) const { return product_id < other.product_id; }
int OrderItem::get_product_id() const { return product_id; }
int OrderItem::get_quantity() const { return quantity; }
int OrderItem::get_unit_price() const { return unit_price; }

std::fstream& operator>>(std::fstream& stream, OrderItem& item)
{
    return stream >> item.product_id >> item.quantity >> item.unit_price;
}

std::fstream& operator<<(std::fstream& stream, const OrderItem& item)
{
    return stream << item.product_id << item.quantity << item.unit_price;
}

int Order::get_id() const { return id; }
int Order::get_buyer_id() const { return buyer_id; }
const String& Order::get_delivery_address() const { return delivery_address; }
OrderStatus Order::get_status() const { return status; }
const std::set<OrderItem>& Order::get_items() const { return items; }
void Order::set_delivery_address(const String& address) { delivery_address = address; }
void Order::add_item(const OrderItem& item) { items.insert(item); }

std::fstream& operator>>(std::fstream& stream, Order& order)
{
    return stream >> order.id >> order.buyer_id >> order.delivery_address >> order.status >> order.items;
}

std::fstream& operator<<(std::fstream& stream, const Order& order)
{
    return stream << order.id << order.buyer_id << order.delivery_address << order.status << order.items;
}
