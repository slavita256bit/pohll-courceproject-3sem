#include "PropertyValue.h"
#include "../../storage/input.h"

PropertyValue::~PropertyValue() = default;

namespace property_value_helpers
{
template<class T>
std::partial_ordering compare(const PropertyValue& left, const PropertyValue& right)
{
    // Типы уже совпадают (проверено в operator<=>), поэтому приведение безопасно
    const auto& lhs = static_cast<const T&>(left);
    const auto& rhs = static_cast<const T&>(right);
    return std::compare_partial_order_fallback(lhs.get_value(), rhs.get_value());
}
}

std::partial_ordering PropertyValue::operator<=>(const PropertyValue& other) const
{
    if (get_type() != other.get_type())
        return std::partial_ordering::unordered;

    switch (get_type())
    {
        case PropertyType::Text: return property_value_helpers::compare<TextPropertyValue>(*this, other);
        case PropertyType::Integer: return property_value_helpers::compare<IntegerPropertyValue>(*this, other);
        case PropertyType::Real: return property_value_helpers::compare<RealPropertyValue>(*this, other);
        case PropertyType::Boolean: return property_value_helpers::compare<BooleanPropertyValue>(*this, other);
    }
    return std::partial_ordering::unordered;
}

// По умолчанию характеристика содержит пустую строку
PropertyOperand::PropertyOperand() : value(new TextPropertyValue(String())) {}

PropertyOperand::PropertyOperand(const PropertyOperand& other)
{
    if (!other.value)
        return;

    const auto& source = other.as_value();
    switch (source.get_type())
    {
        case PropertyType::Text:
            value = new TextPropertyValue(static_cast<const TextPropertyValue&>(source));
            break;
        case PropertyType::Integer:
            value = new IntegerPropertyValue(static_cast<const IntegerPropertyValue&>(source));
            break;
        case PropertyType::Real:
            value = new RealPropertyValue(static_cast<const RealPropertyValue&>(source));
            break;
        case PropertyType::Boolean:
            value = new BooleanPropertyValue(static_cast<const BooleanPropertyValue&>(source));
            break;
    }
}

PropertyOperand::PropertyOperand(PropertyOperand&& other) noexcept
    : value(std::exchange(other.value, nullptr)) {}

PropertyOperand& PropertyOperand::operator=(const PropertyOperand& other)
{
    if (this != &other)
        *this = PropertyOperand(other);

    return *this;
}

PropertyOperand& PropertyOperand::operator=(PropertyOperand&& other) noexcept
{
    if (this != &other)
    {
        delete value;
        value = std::exchange(other.value, nullptr);
    }
    return *this;
}

PropertyOperand::~PropertyOperand() { delete value; }

const PropertyValue& PropertyOperand::as_value() const { return *value; }
PropertyValue& PropertyOperand::as_value() { return *value; }

// Чтение значения: тип, затем конкретное значение этого типа
std::fstream& operator>>(std::fstream& stream, PropertyOperand& operand)
{
    int type = 0;
    stream >> type;
    switch (static_cast<PropertyType>(type))
    {
        case PropertyType::Text:
        {
            String text;
            stream >> text;
            operand = PropertyOperand(TextPropertyValue(std::move(text)));
            break;
        }
        case PropertyType::Integer:
        {
            int number = 0;
            stream >> number;
            operand = PropertyOperand(IntegerPropertyValue(number));
            break;
        }
        case PropertyType::Real:
        {
            double number = 0;
            stream >> number;
            operand = PropertyOperand(RealPropertyValue(number));
            break;
        }
        case PropertyType::Boolean:
        {
            int flag = 0;
            stream >> flag;
            operand = PropertyOperand(BooleanPropertyValue(flag != 0));
            break;
        }
        default:
            stream.setstate(std::ios::failbit);
    }
    return stream;
}

// Запись кода типа и значения характеристики
std::fstream& operator<<(std::fstream& stream, const PropertyOperand& operand)
{
    const auto& source = operand.as_value();
    const auto type = source.get_type();
    stream << type;

    switch (type)
    {
        case PropertyType::Text:
            stream << static_cast<const TextPropertyValue&>(source).get_value();
            break;
        case PropertyType::Integer:
            stream << static_cast<const IntegerPropertyValue&>(source).get_value();
            break;
        case PropertyType::Real:
            stream << static_cast<const RealPropertyValue&>(source).get_value();
            break;
        case PropertyType::Boolean:
            stream << static_cast<int>(static_cast<const BooleanPropertyValue&>(source).get_value());
            break;
    }
    return stream;
}

bool PropertyValue::operator==(const PropertyValue& other) const { return (*this <=> other) == 0; }
PropertyType TextPropertyValue::get_type() const { return PropertyType::Text; }
const String& TextPropertyValue::get_value() const { return value; }
PropertyType IntegerPropertyValue::get_type() const { return PropertyType::Integer; }
int IntegerPropertyValue::get_value() const { return value; }
PropertyType RealPropertyValue::get_type() const { return PropertyType::Real; }
double RealPropertyValue::get_value() const { return value; }
PropertyType BooleanPropertyValue::get_type() const { return PropertyType::Boolean; }
bool BooleanPropertyValue::get_value() const { return value; }
