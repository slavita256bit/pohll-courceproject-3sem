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
    stream >> input::Slot{property.id, ID_SLOT_WIDTH}
           >> input::Slot{property.name, PROPERTY_NAME_SLOT_WIDTH}
           >> input::Slot{type, FLAG_SLOT_WIDTH}
           >> input::Slot{required, FLAG_SLOT_WIDTH};
    if (stream && (type < 0 || type > static_cast<int>(PropertyType::Boolean) || required < 0 || required > 1))
        stream.setstate(std::ios::failbit);
    if (stream)
    {
        property.type = static_cast<PropertyType>(type);
        property.required = required != 0;
    }
    return stream;
}

// Текстовая запись: id название тип флаг
std::ostream& operator<<(std::ostream& stream, const PropertyDefinition& property)
{
    int type = static_cast<int>(property.type);
    int required = property.required ? 1 : 0;
    return stream << input::Slot{property.id, ID_SLOT_WIDTH}
                  << input::Slot{property.name, PROPERTY_NAME_SLOT_WIDTH}
                  << input::Slot{type, FLAG_SLOT_WIDTH}
                  << input::Slot{required, FLAG_SLOT_WIDTH};
}
