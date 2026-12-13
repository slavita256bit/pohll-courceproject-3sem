#pragma once
#include "../../containers/String.h"
#include "../../storage/input.h"
#include "PropertyDefinition.h"
#include <compare>
#include <istream>
#include <ostream>

// Базовый класс значения характеристики
class PropertyValue
{
public:
    virtual ~PropertyValue();

    virtual PropertyType get_type() const = 0;
    virtual PropertyValue* clone() const = 0;                // Полиморфная копия (владение переходит вызывающему)
    virtual void write_binary(std::ostream& stream) const = 0;  // Запись значения (тип записывает PropertyOperand)
    std::partial_ordering operator<=>(const PropertyValue& other) const;
    bool operator==(const PropertyValue& other) const;
};

// Конкретные значения хранятся целиком (без умных указателей)
class TextPropertyValue : public PropertyValue
{
private:
    String value;

public:
    explicit TextPropertyValue(String value) : value(std::move(value)) {}
    PropertyType get_type() const override;
    PropertyValue* clone() const override;
    void write_binary(std::ostream& stream) const override;
    const String& get_value() const;
};

class IntegerPropertyValue : public PropertyValue
{
private:
    int value = 0;

public:
    explicit IntegerPropertyValue(int value) : value(value) {}
    PropertyType get_type() const override;
    PropertyValue* clone() const override;
    void write_binary(std::ostream& stream) const override;
    int get_value() const;
};

class RealPropertyValue : public PropertyValue
{
private:
    double value = 0;

public:
    explicit RealPropertyValue(double value) : value(value) {}
    PropertyType get_type() const override;
    PropertyValue* clone() const override;
    void write_binary(std::ostream& stream) const override;
    double get_value() const;
};

class BooleanPropertyValue : public PropertyValue
{
private:
    bool value = false;

public:
    explicit BooleanPropertyValue(bool value) : value(value) {}
    PropertyType get_type() const override;
    PropertyValue* clone() const override;
    void write_binary(std::ostream& stream) const override;
    bool get_value() const;
};

// Значение характеристики в бинарной записи: тип + полиморфное значение
class PropertyOperand
{
private:
    PropertyValue* value = nullptr;                          // Владеемое значение (копия -- через clone)

public:
    PropertyOperand();                                       // Пустое текстовое значение
    PropertyOperand(const PropertyOperand& other);           // Глубокая копия
    PropertyOperand(PropertyOperand&& other) noexcept;
    PropertyOperand& operator=(const PropertyOperand& other);
    PropertyOperand& operator=(PropertyOperand&& other) noexcept;
    ~PropertyOperand();

    PropertyOperand(TextPropertyValue concrete) : value(new TextPropertyValue(std::move(concrete))) {}
    PropertyOperand(IntegerPropertyValue concrete) : value(new IntegerPropertyValue(concrete)) {}
    PropertyOperand(RealPropertyValue concrete) : value(new RealPropertyValue(concrete)) {}
    PropertyOperand(BooleanPropertyValue concrete) : value(new BooleanPropertyValue(concrete)) {}

    const PropertyValue& as_value() const;                   // Значение как PropertyValue
    PropertyValue& as_value();

    void read_binary(std::istream& stream);                  // Чтение: тип, затем значение
    void write_binary(std::ostream& stream) const;           // Запись: тип, затем значение
};
