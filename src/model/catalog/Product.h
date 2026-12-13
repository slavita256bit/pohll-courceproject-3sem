#pragma once
#include "../../containers/String.h"
#include "PropertyValue.h"
#include <istream>
#include <map>
#include <ostream>

class Product
{
private:
    int id = 0;
    int category_id = 0;
    String name;
    String description;
    int price = 0;
    int quantity = 0;
    String brand;
    String image_path;
    bool active = true;
    std::map<int, PropertyOperand> property_values;

public:
    Product() = default;
    Product(int id, int category_id, const String& name, const String& description,
            int price, int quantity, const String& brand, const String& image_path = String())
        : id(id), category_id(category_id), name(name), description(description),
          price(price), quantity(quantity), brand(brand), image_path(image_path) {}

    void set_active(bool value);                          // Активность (неактивные скрыты, но хранятся)
    int get_id() const;
    int get_category_id() const;
    const String& get_name() const;
    const String& get_description() const;
    int get_price() const;
    int get_quantity() const;
    const String& get_brand() const;
    const String& get_image_path() const;
    bool is_active() const;
    void set_property_value(const PropertyDefinition& definition, PropertyOperand value);
    const PropertyValue* get_property_value(int property_id) const;
    void decrease_quantity(int amount);
    void set_quantity(int value);
    bool operator<(const Product& other) const;
    bool operator==(const Product& other) const;

    void read_binary(std::istream& stream);                 // Чтение бинарной записи
    void write_binary(std::ostream& stream) const;           // Запись бинарной записи
};
