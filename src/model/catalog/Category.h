#pragma once
#include "../../containers/String.h"
#include "PropertyDefinition.h"
#include <istream>
#include <ostream>
#include <utility>
#include <vector>

class Category
{
private:
    int id = 0;                                              // Идентификатор категории
    int parent_id = 0;                                       // Родительская категория (0 -- корень)
    String name;                                             // Название
    std::vector<PropertyDefinition> properties;              // Собственные определения свойств

public:
    Category() = default;
    Category(int id, int parent_id, String name) : id(id), parent_id(parent_id), name(std::move(name)) {}

    int get_id() const;                                      // Идентификатор категории
    int get_parent_id() const;                               // Родительская категория (0 -- корень)
    const String& get_name() const;                          // Название
    const std::vector<PropertyDefinition>& get_properties() const;  // Собственные определения свойств
    void add_property(const PropertyDefinition& property);   // Добавить определение свойства

    void collect_properties(const std::vector<Category>& categories,
                            std::vector<PropertyDefinition>& result) const;  // Свойства категории и предков по ID

    friend std::istream& operator>>(std::istream& stream, Category& category);   // Чтение текстовой записи
    friend std::ostream& operator<<(std::ostream& stream, const Category& category);  // Запись текстовой записи
};
