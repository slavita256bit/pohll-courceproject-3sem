#include "Category.h"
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
            const auto it = std::find_if(result.begin(), result.end(),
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
    stream >> category.id >> category.parent_id;
    stream >> category.name;
    input::read_text_list(stream, category.properties);
    return stream;
}

// Запись текстовой записи
std::ostream& operator<<(std::ostream& stream, const Category& category)
{
    stream << category.id << ' ' << category.parent_id << ' ';
    stream << category.name;
    stream << ' ';
    input::write_text_list(stream, category.properties);
    return stream;
}

int Category::get_id() const { return id; }
int Category::get_parent_id() const { return parent_id; }
const String& Category::get_name() const { return name; }
const std::vector<PropertyDefinition>& Category::get_properties() const { return properties; }
void Category::add_property(const PropertyDefinition& property) { properties.push_back(property); }
