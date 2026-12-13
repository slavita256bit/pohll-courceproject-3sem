#pragma once
#include "FilterSettings.h"
#include "PropertyValue.h"
#include <map>

class Product;

// Базовое условие фильтра по одной характеристике
class FilterCondition
{
protected:
    PropertyDefinition definition;                           // Характеристика условия

public:
    explicit FilterCondition(const PropertyDefinition& definition) : definition(definition) {}
    virtual ~FilterCondition();

    const PropertyDefinition& get_definition() const;        // Характеристика условия
    virtual FilterCondition* clone() const = 0;              // Полиморфная копия (владение переходит вызывающему)
    virtual bool matches(const PropertyValue& value) const = 0;  // Проверка значения характеристики
};

// Условие «текстовое значение равно expected»
class TextFilterCondition : public FilterCondition
{
private:
    TextPropertyValue expected;                              // Ожидаемое значение

public:
    TextFilterCondition(const PropertyDefinition& definition, const String& expected);
    FilterCondition* clone() const override;
    bool matches(const PropertyValue& value) const override;
};

// Условие «целое в диапазоне [minimum, maximum]»
class IntegerFilterCondition : public FilterCondition
{
private:
    int minimum = 0;                                         // Нижняя граница
    int maximum = 0;                                         // Верхняя граница

public:
    IntegerFilterCondition(const PropertyDefinition& definition, int minimum, int maximum);
    FilterCondition* clone() const override;
    bool matches(const PropertyValue& value) const override;
};

// Условие «число в диапазоне [minimum, maximum]»
class RealFilterCondition : public FilterCondition
{
private:
    double minimum = 0;                                      // Нижняя граница
    double maximum = 0;                                      // Верхняя граница

public:
    RealFilterCondition(const PropertyDefinition& definition, double minimum, double maximum);
    FilterCondition* clone() const override;
    bool matches(const PropertyValue& value) const override;
};

// Условие «логическое значение равно expected»
class BooleanFilterCondition : public FilterCondition
{
private:
    BooleanPropertyValue expected;                           // Ожидаемое значение

public:
    BooleanFilterCondition(const PropertyDefinition& definition, bool expected);
    FilterCondition* clone() const override;
    bool matches(const PropertyValue& value) const override;
};

// Фильтр товаров: одно условие на характеристику (ключ -- ID характеристики).
// Товар подходит, если выполнены все условия; отсутствующее необязательное свойство
// не исключает товар (INCLUDE_PRODUCTS_WITH_MISSING_PROPERTY)
class ProductFilter
{
private:
    std::map<int, FilterCondition*> conditions;              // Условия по ID характеристики (владение)

public:
    ProductFilter() = default;
    ~ProductFilter();
    ProductFilter(const ProductFilter& other);               // Глубокая копия через clone
    ProductFilter& operator=(const ProductFilter& other);
    ProductFilter(ProductFilter&& other) noexcept;
    ProductFilter& operator=(ProductFilter&& other) noexcept;

    void add_condition(FilterCondition* condition);          // Владение переходит; по тому же ID -- замена
    bool remove_condition(int property_id);                  // Убрать условие по ID характеристики
    bool matches(const Product& product) const;              // Подходит ли товар под все условия
};
