#include "PropertyDefinition.h"

int PropertyDefinition::get_id() const { return id; }
const String& PropertyDefinition::get_name() const { return name; }
PropertyType PropertyDefinition::get_type() const { return type; }
bool PropertyDefinition::is_required() const { return required; }

// Текстовая запись: id название тип флаг
std::istream& operator>>(std::istream& stream, PropertyDefinition& property)
{
    int type = 0;
    int required = 0;
    stream >> property.id;
    stream >> property.name;
    stream >> type >> required;
    property.type = static_cast<PropertyType>(type);
    property.required = required != 0;
    return stream;
}

// Текстовая запись: id название тип флаг
std::ostream& operator<<(std::ostream& stream, const PropertyDefinition& property)
{
    stream << property.id << ' ';
    stream << property.name;
    return stream << ' ' << static_cast<int>(property.type) << ' ' << (property.required ? 1 : 0);
}
