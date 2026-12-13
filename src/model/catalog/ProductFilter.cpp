#include "ProductFilter.h"
#include "Product.h"
#include "../../errors/InputError.h"

namespace
{
    // Проверка типа характеристики в условии
    void check_condition_type(const PropertyDefinition& definition, PropertyType type)
    {
        if (definition.get_type() != type)
            throw InputError(ErrorCode::InvalidField, "Условие не соответствует типу характеристики", definition.get_name());
    }
}

FilterCondition::~FilterCondition() = default;
const PropertyDefinition& FilterCondition::get_definition() const { return definition; }

TextFilterCondition::TextFilterCondition(const PropertyDefinition& definition, const String& expected)
    : FilterCondition(definition), expected(TextPropertyValue(expected))
{
    check_condition_type(definition, PropertyType::Text);
}

IntegerFilterCondition::IntegerFilterCondition(const PropertyDefinition& definition, int minimum, int maximum)
    : FilterCondition(definition), minimum(minimum), maximum(maximum)
{
    check_condition_type(definition, PropertyType::Integer);
    if (this->minimum > this->maximum)
        throw InputError(ErrorCode::ValueOutOfRange, "Минимум больше максимума", definition.get_name());
}

RealFilterCondition::RealFilterCondition(const PropertyDefinition& definition, double minimum, double maximum)
    : FilterCondition(definition), minimum(minimum), maximum(maximum)
{
    check_condition_type(definition, PropertyType::Real);
    if (this->minimum > this->maximum)
        throw InputError(ErrorCode::ValueOutOfRange, "Минимум больше максимума", definition.get_name());
}

BooleanFilterCondition::BooleanFilterCondition(const PropertyDefinition& definition, bool expected)
    : FilterCondition(definition), expected(expected)
{
    check_condition_type(definition, PropertyType::Boolean);
}

// --- ProductFilter: владение условиями ---

ProductFilter::~ProductFilter()
{
    for (auto& [property_id, condition] : conditions)
        delete condition;
}

ProductFilter::ProductFilter(const ProductFilter& other)
{
    for (const auto& [property_id, condition] : other.conditions)
        conditions.emplace(property_id, condition->clone());
}

ProductFilter& ProductFilter::operator=(const ProductFilter& other)
{
    if (this != &other)
    {
        ProductFilter copy(other);
        *this = std::move(copy);
    }
    return *this;
}

ProductFilter::ProductFilter(ProductFilter&& other) noexcept
    : conditions(std::move(other.conditions)) {}

ProductFilter& ProductFilter::operator=(ProductFilter&& other) noexcept
{
    if (this != &other)
    {
        for (auto& [property_id, condition] : conditions)
            delete condition;
        conditions = std::move(other.conditions);
    }
    return *this;
}

// Добавление условия; прежнее условие той же характеристики заменяется
void ProductFilter::add_condition(FilterCondition* condition)
{
    const int property_id = condition->get_definition().get_id();
    const auto it = conditions.find(property_id);
    if (it != conditions.end())
    {
        delete it->second;
        it->second = condition;
    }
    else
        conditions.emplace(property_id, condition);
}

// Удаление условия по ID характеристики
bool ProductFilter::remove_condition(int property_id)
{
    const auto it = conditions.find(property_id);
    if (it == conditions.end())
        return false;
    delete it->second;
    conditions.erase(it);
    return true;
}

// Проверка товара по всем условиям
bool ProductFilter::matches(const Product& product) const
{
    for (const auto& [property_id, condition] : conditions)
    {
        const auto& definition = condition->get_definition();
        const auto* value = product.get_property_value(definition.get_id());
        if (!value)
        {
            if (!(INCLUDE_PRODUCTS_WITH_MISSING_PROPERTY && !definition.is_required()))
                return false;
            continue;
        }
        if (!condition->matches(*value))
            return false;
    }

    return true;
}

// --- Конкретные условия ---

FilterCondition* TextFilterCondition::clone() const { return new TextFilterCondition(*this); }
bool TextFilterCondition::matches(const PropertyValue& value) const { return value == expected; }

FilterCondition* IntegerFilterCondition::clone() const { return new IntegerFilterCondition(*this); }
bool IntegerFilterCondition::matches(const PropertyValue& value) const
{
    if (value.get_type() != PropertyType::Integer)
        return false;
    // Тип проверен, поэтому приведение безопасно
    const int number = static_cast<const IntegerPropertyValue&>(value).get_value();
    return minimum <= number && number <= maximum;
}

FilterCondition* RealFilterCondition::clone() const { return new RealFilterCondition(*this); }
bool RealFilterCondition::matches(const PropertyValue& value) const
{
    if (value.get_type() != PropertyType::Real)
        return false;
    // Тип проверен, поэтому приведение безопасно
    const double number = static_cast<const RealPropertyValue&>(value).get_value();
    return minimum <= number && number <= maximum;
}

FilterCondition* BooleanFilterCondition::clone() const { return new BooleanFilterCondition(*this); }
bool BooleanFilterCondition::matches(const PropertyValue& value) const { return value == expected; }
