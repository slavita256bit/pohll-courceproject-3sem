#include "Product.h"
#include "../validation.h"
#include "../../errors/InputError.h"
#include "../../storage/input.h"

// Установка значения характеристики с проверкой типа
void Product::set_property_value(const PropertyDefinition& definition, PropertyOperand value)
{
    if (value.as_value().get_type() != definition.get_type())
        throw InputError(ErrorCode::InvalidField, "Значение не соответствует типу характеристики", definition.get_name());

    property_values.insert_or_assign(definition.get_id(), std::move(value));
}

// Получение значения характеристики по ID
const PropertyValue* Product::get_property_value(int property_id) const
{
    const auto it = property_values.find(property_id);
    return it == property_values.end() ? nullptr : &it->second.as_value();
}

// Уменьшение остатка; отрицательный остаток -- ошибка
void Product::decrease_quantity(int amount)
{
    if (amount < 0)
        throw InputError(ErrorCode::ValueOutOfRange, "Количество не может быть отрицательным", "количество");
    if (amount > this->quantity)
        throw InputError(ErrorCode::ValueOutOfRange, "Остаток станет отрицательным", "остаток");

    this->quantity -= amount;
}

// Установка остатка напрямую (восстановление при отмене заказа)
void Product::set_quantity(int value)
{
    validation::check_quantity(value);
    this->quantity = value;
}

// Чтение бинарной записи с централизованной проверкой полей
std::fstream& operator>>(std::fstream& stream, Product& product)
{
    stream >> product.id >> product.category_id >> product.name >> product.description
           >> product.price >> product.quantity >> product.brand >> product.image_path
           >> product.active >> product.property_values;

    validation::check_int(product.id, 1, MAX_TEXT_ID, String("идентификатор товара"));
    validation::check_int(product.category_id, 1, MAX_TEXT_ID, String("идентификатор категории"));
    validation::check_text(product.name, String("название"));
    validation::check_text(product.description, String("описание"));
    validation::check_brand(product.brand);
    validation::check_price(product.price);
    validation::check_quantity(product.quantity);
    return stream;
}

// Запись полей товара
std::fstream& operator<<(std::fstream& stream, const Product& product)
{
    validation::check_int(product.id, 1, MAX_TEXT_ID, String("идентификатор товара"));
    validation::check_int(product.category_id, 1, MAX_TEXT_ID, String("идентификатор категории"));
    stream << product.id << product.category_id << product.name << product.description
           << product.price << product.quantity << product.brand << product.image_path
           << product.active << product.property_values;
    return stream;
}

int Product::get_id() const { return id; }
void Product::set_id(int value) { id = value; }
int Product::get_category_id() const { return category_id; }
void Product::set_category_id(int value) { category_id = value; }
const String& Product::get_name() const { return name; }
void Product::set_name(const String& value) { name = value; }
const String& Product::get_brand() const { return brand; }
void Product::set_brand(const String& value) { brand = value; }
const String& Product::get_description() const { return description; }
void Product::set_description(const String& value) { description = value; }
const String& Product::get_image_path() const { return image_path; }
int Product::get_price() const { return price; }
void Product::set_price(int value) { price = value; }
int Product::get_quantity() const { return quantity; }
bool Product::is_active() const { return active; }
void Product::set_active(bool value) { active = value; }
bool Product::operator<(const Product& other) const { return id < other.id; }
bool Product::operator==(const Product& other) const { return id == other.id; }
