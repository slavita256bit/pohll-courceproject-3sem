#pragma once
#include "../../containers/String.h"
#include "../../storage/input.h"
#include <istream>
#include <ostream>
#include <utility>

enum class PropertyType
{
    Text,
    Integer,
    Real,
    Boolean
};

// Определение характеристики категории
class PropertyDefinition
{
private:
    int id = 0;
    String name;
    PropertyType type = PropertyType::Text;
    bool required = false;

public:
    PropertyDefinition() = default;
    PropertyDefinition(int id, String name, PropertyType type, bool required = false)
        : id(id), name(std::move(name)), type(type), required(required) {}

    int get_id() const;                                      // Идентификатор характеристики
    const String& get_name() const;                          // Название
    PropertyType get_type() const;                           // Тип значения
    bool is_required() const;                                // Обязательность для товаров категории

    friend std::istream& operator>>(std::istream& stream, PropertyDefinition& property);   // Текстовая запись: id название тип флаг
    friend std::ostream& operator<<(std::ostream& stream, const PropertyDefinition& property);  // Текстовая запись
};
