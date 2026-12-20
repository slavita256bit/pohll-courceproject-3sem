#pragma once
#include "../../containers/String.h"
#include "PropertyValue.h"
#include <fstream>
#include <map>
#include <utility>

class Product
{
private:
    int id = 0;                                              // Идентификатор товара
    int category_id = 0;                                     // Категория товара
    String name;                                             // Название
    String description;                                      // Описание
    int price = 0;                                           // Цена в копейках
    int quantity = 0;                                        // Остаток на складе
    String brand;                                            // Марка
    String image_path;                                       // Путь к изображению
    bool active = true;                                      // Активность (неактивные скрыты, но хранятся)
    std::map<int, PropertyOperand> property_values;          // Значения характеристик по ID

public:
    Product() = default;
    Product(int id, int category_id, String name, String description,
            int price, int quantity, String brand, String image_path = String())
        : id(id), category_id(category_id), name(std::move(name)), description(std::move(description)),
          price(price), quantity(quantity), brand(std::move(brand)), image_path(std::move(image_path)) {}

    int get_id() const;
    void set_id(int value);                               // Идентификатор (новый назначается моделью при добавлении)
    int get_category_id() const;
    void set_category_id(int value);                      // Категория товара

    const String& get_name() const;
    void set_name(const String& value);                   // Название
    const String& get_brand() const;
    void set_brand(const String& value);                  // Марка

    const String& get_description() const;
    void set_description(const String& value);            // Описание
    const String& get_image_path() const;

    int get_price() const;
    void set_price(int value);                            // Цена в копейках
    int get_quantity() const;
    void set_quantity(int value);
    void decrease_quantity(int amount);

    bool is_active() const;
    void set_active(bool value);                          // Активность (неактивные скрыты, но хранятся)

    const PropertyValue* get_property_value(int property_id) const;
    void set_property_value(const PropertyDefinition& definition, PropertyOperand value);

    bool operator<(const Product& other) const;
    bool operator==(const Product& other) const;

    friend std::fstream& operator>>(std::fstream& stream, Product& product);  // Чтение бинарной записи
    friend std::fstream& operator<<(std::fstream& stream, const Product& product);  // Запись бинарной записи
};
