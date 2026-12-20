#pragma once
#include "../../containers/String.h"
#include "PropertyDefinition.h"
#include <compare>
#include <fstream>

// Базовый класс значения характеристики
class PropertyValue
{
public:
    virtual ~PropertyValue();

    virtual PropertyType get_type() const = 0;
    std::partial_ordering operator<=>(const PropertyValue& other) const;
    bool operator==(const PropertyValue& other) const;
};

// Текстовое значение характеристики
class TextPropertyValue : public PropertyValue
{
private:
    String value;

public:
    explicit TextPropertyValue(String value) : value(std::move(value)) {}
    PropertyType get_type() const override;
    const String& get_value() const;
};

class IntegerPropertyValue : public PropertyValue
{
private:
    int value = 0;

public:
    explicit IntegerPropertyValue(int value) : value(value) {}
    PropertyType get_type() const override;
    int get_value() const;
};

class RealPropertyValue : public PropertyValue
{
private:
    double value = 0;

public:
    explicit RealPropertyValue(double value) : value(value) {}
    PropertyType get_type() const override;
    double get_value() const;
};

class BooleanPropertyValue : public PropertyValue
{
private:
    bool value = false;

public:
    explicit BooleanPropertyValue(bool value) : value(value) {}
    PropertyType get_type() const override;
    bool get_value() const;
};

// В бинарной записи код типа предшествует значению характеристики
class PropertyOperand
{
private:
    PropertyValue* value = nullptr;                          // Значение удаляется при замене или уничтожении

public:
    PropertyOperand();                                       // Пустое текстовое значение
    PropertyOperand(const PropertyOperand& other);           // Копирование значения
    PropertyOperand(PropertyOperand&& other) noexcept;
    PropertyOperand& operator=(const PropertyOperand& other);
    PropertyOperand& operator=(PropertyOperand&& other) noexcept;
    ~PropertyOperand();

    PropertyOperand(TextPropertyValue concrete)
        : value(new TextPropertyValue(std::move(concrete))) {}

    PropertyOperand(IntegerPropertyValue concrete)
        : value(new IntegerPropertyValue(concrete)) {}

    PropertyOperand(RealPropertyValue concrete)
        : value(new RealPropertyValue(concrete)) {}

    PropertyOperand(BooleanPropertyValue concrete)
        : value(new BooleanPropertyValue(concrete)) {}

    const PropertyValue& as_value() const;                   // Значение как PropertyValue
    PropertyValue& as_value();

    friend std::fstream& operator>>(std::fstream& stream, PropertyOperand& operand);  // Чтение: тип, затем значение
    friend std::fstream& operator<<(std::fstream& stream, const PropertyOperand& operand);  // Запись: тип, затем значение
};
