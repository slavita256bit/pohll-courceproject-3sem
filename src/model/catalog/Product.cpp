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

// Уменьшение остатка; отрицательный остаток — ошибка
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

// Чтение бинарной записи: все поля одной строкой, затем централизованная проверка полей
void Product::read_binary(std::istream& stream)
{
    input::read_fields(stream, id, category_id, name, description, price, quantity, brand, image_path, active, property_values);

    validation::check_text(name, String("название"));
    validation::check_text(description, String("описание"));
    validation::check_brand(brand);
    validation::check_price(price);
    validation::check_quantity(quantity);
}

// Запись бинарной записи: все поля одной строкой
void Product::write_binary(std::ostream& stream) const { input::write_fields(stream, id, category_id, name, description, price, quantity, brand, image_path, active, property_values); }
int Product::get_id() const { return id; }
int Product::get_category_id() const { return category_id; }
const String& Product::get_name() const { return name; }
const String& Product::get_description() const { return description; }
int Product::get_price() const { return price; }
int Product::get_quantity() const { return quantity; }
const String& Product::get_brand() const { return brand; }
const String& Product::get_image_path() const { return image_path; }
bool Product::is_active() const { return active; }
bool Product::operator<(const Product& other) const { return id < other.id; }
bool Product::operator==(const Product& other) const { return id == other.id; }
void Product::set_active(bool value) { active = value; }
