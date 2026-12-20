#include "Category.h"
#include "../validation.h"
#include "../../errors/InputError.h"
#include "../../storage/input.h"
#include <algorithm>

// Свойства категории и предков: собственные имеют приоритет по ID
void Category::collect_properties(const std::vector<Category>& categories,
                                  std::vector<PropertyDefinition>& result) const
{
    result.clear();

    const Category* current = this;
    while (current)
    {
        for (const auto& property : current->properties)
        {
            const auto it = std::ranges::find_if(result,
                [&property](const PropertyDefinition& item) { return item.get_id() == property.get_id(); });
            if (it == result.end())
                result.push_back(property);
        }

        const int parent_id = current->parent_id;
        current = nullptr;
        for (const auto& category : categories)
        {
            if (category.get_id() == parent_id)
            {
                current = &category;
                break;
            }
        }
    }
}

// Чтение текстовой записи: id родитель название список_свойств
std::istream& operator>>(std::istream& stream, Category& category)
{
    int count = 0;
    stream >> input::Slot{category.id, ID_SLOT_WIDTH}
           >> input::Slot{category.parent_id, ID_SLOT_WIDTH}
           >> input::Slot{category.name, CATEGORY_NAME_SLOT_WIDTH}
           >> input::Slot{count, PROPERTY_COUNT_SLOT_WIDTH};
    category.properties.clear();
    for (int i = 0; i < count && stream; i++)
    {
        PropertyDefinition property;
        stream >> property;
        if (stream)
            category.properties.push_back(std::move(property));
    }
    return stream;
}

// Запись текстовой записи
std::ostream& operator<<(std::ostream& stream, const Category& category)
{
    int count = static_cast<int>(category.properties.size());
    stream << input::Slot{category.id, ID_SLOT_WIDTH}
           << input::Slot{category.parent_id, ID_SLOT_WIDTH}
           << input::Slot{category.name, CATEGORY_NAME_SLOT_WIDTH}
           << input::Slot{count, PROPERTY_COUNT_SLOT_WIDTH};
    for (const auto& property : category.properties)
        stream << property;
    return stream;
}

int Category::get_id() const { return id; }
int Category::get_parent_id() const { return parent_id; }
const String& Category::get_name() const { return name; }
const std::vector<PropertyDefinition>& Category::get_properties() const { return properties; }
void Category::add_property(const PropertyDefinition& property)
{
    validation::check_text(property.get_name(), String("название характеристики"), PROPERTY_NAME_SLOT_WIDTH);

    if (std::ranges::any_of(properties,
            [&property](const PropertyDefinition& existing) { return existing.get_id() == property.get_id(); }))
        throw InputError(ErrorCode::ValueOutOfRange, "Идентификатор характеристики уже занят", property.get_name());

    validation::check_int(static_cast<int>(properties.size()), 0, MAX_CATEGORY_PROPERTIES - 1,
                          String("число свойств"));
    properties.push_back(property);
}
