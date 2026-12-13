#include "PropertyValue.h"
#include "../../storage/input.h"

PropertyValue::~PropertyValue() = default;

namespace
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
        case PropertyType::Text: return compare<TextPropertyValue>(*this, other);
        case PropertyType::Integer: return compare<IntegerPropertyValue>(*this, other);
        case PropertyType::Real: return compare<RealPropertyValue>(*this, other);
        case PropertyType::Boolean: return compare<BooleanPropertyValue>(*this, other);
    }
    return std::partial_ordering::unordered;
}

// --- PropertyOperand: владение полиморфным значением ---

PropertyOperand::PropertyOperand() : value(new TextPropertyValue(String())) {}

PropertyOperand::PropertyOperand(const PropertyOperand& other)
    : value(other.value ? other.value->clone() : nullptr) {}

PropertyOperand::PropertyOperand(PropertyOperand&& other) noexcept
    : value(std::exchange(other.value, nullptr)) {}

PropertyOperand& PropertyOperand::operator=(const PropertyOperand& other)
{
    if (this != &other)
    {
        PropertyValue* copy = other.value ? other.value->clone() : nullptr;
        delete value;
        value = copy;
    }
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
void PropertyOperand::read_binary(std::istream& stream)
{
    int type = 0;
    input::read_number(stream, type);
    switch (static_cast<PropertyType>(type))
    {
        case PropertyType::Text:
        {
            String text;
            input::read_binary(stream, text);
            *this = PropertyOperand(TextPropertyValue(std::move(text)));
            break;
        }
        case PropertyType::Integer:
        {
            int number = 0;
            input::read_number(stream, number);
            *this = PropertyOperand(IntegerPropertyValue(number));
            break;
        }
        case PropertyType::Real:
        {
            double number = 0;
            input::read_number(stream, number);
            *this = PropertyOperand(RealPropertyValue(number));
            break;
        }
        case PropertyType::Boolean:
        {
            int flag = 0;
            input::read_number(stream, flag);
            *this = PropertyOperand(BooleanPropertyValue(flag != 0));
            break;
        }
        default:
            stream.setstate(std::ios::failbit);
    }
}

// Запись значения: тип, затем значение через виртуальную запись
void PropertyOperand::write_binary(std::ostream& stream) const
{
    input::write_number(stream, static_cast<int>(value->get_type()));
    value->write_binary(stream);
}

bool PropertyValue::operator==(const PropertyValue& other) const { return (*this <=> other) == 0; }

PropertyType TextPropertyValue::get_type() const { return PropertyType::Text; }
PropertyValue* TextPropertyValue::clone() const { return new TextPropertyValue(*this); }
void TextPropertyValue::write_binary(std::ostream& stream) const { input::write_binary(stream, value); }
const String& TextPropertyValue::get_value() const { return value; }

PropertyType IntegerPropertyValue::get_type() const { return PropertyType::Integer; }
PropertyValue* IntegerPropertyValue::clone() const { return new IntegerPropertyValue(*this); }
void IntegerPropertyValue::write_binary(std::ostream& stream) const { input::write_number(stream, value); }
int IntegerPropertyValue::get_value() const { return value; }

PropertyType RealPropertyValue::get_type() const { return PropertyType::Real; }
PropertyValue* RealPropertyValue::clone() const { return new RealPropertyValue(*this); }
void RealPropertyValue::write_binary(std::ostream& stream) const { input::write_number(stream, value); }
double RealPropertyValue::get_value() const { return value; }

PropertyType BooleanPropertyValue::get_type() const { return PropertyType::Boolean; }
PropertyValue* BooleanPropertyValue::clone() const { return new BooleanPropertyValue(*this); }
void BooleanPropertyValue::write_binary(std::ostream& stream) const { input::write_number(stream, value ? 1 : 0); }
bool BooleanPropertyValue::get_value() const { return value; }
