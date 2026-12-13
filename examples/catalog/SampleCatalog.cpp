#include "SampleCatalog.h"
#include "model/catalog/Catalog.h"
#include <functional>

// Демонстрационные категории и товары для первого запуска
void build_sample_catalog(Catalog& catalog)
{
    const PropertyDefinition warranty(1, String("Гарантия"), PropertyType::Integer, true);
    const PropertyDefinition memory(2, String("Объём памяти"), PropertyType::Integer);
    const PropertyDefinition laptop_ram(6, String("Оперативная память, ГБ"), PropertyType::Integer);
    const PropertyDefinition laptop_storage(7, String("Объём SSD, ГБ"), PropertyType::Integer);
    const PropertyDefinition screen_type(9, String("Тип экрана"), PropertyType::Text);
    const PropertyDefinition touchscreen(10, String("Сенсорный экран"), PropertyType::Boolean);
    const PropertyDefinition network_5g(12, String("Поддержка 5G"), PropertyType::Boolean);

    auto add_category = [&](int id, int parent, const char* name, std::initializer_list<PropertyDefinition> properties = {})
    {
        Category category(id, parent, String(name));
        for (const auto& property : properties)
            category.add_property(property);
        catalog.get_categories().push_back(category);
    };
    add_category(1, 0, "Ноутбуки", {warranty, laptop_ram, laptop_storage, screen_type, touchscreen});
    add_category(6, 0, "Смартфоны", {warranty, memory, screen_type, network_5g});

    // extra -- дополнительные характеристики товара (задаются до вставки в дерево)
    auto add_product = [&](int id, int category, const char* name, const char* description,
                              int price, int quantity, const char* brand, int warranty_months, const char* photo,
                              const std::function<void(Product&)>& extra = {})
    {
        const String path = "data/images/" + String(photo);
        Product product(id, category, String(name), String(description), price, quantity, String(brand), path);
        product.set_property_value(warranty, IntegerPropertyValue(warranty_months));
        if (extra)
            extra(product);
        catalog.products_of(category).add(product);
    };

    // Ноутбуки
    auto add_laptop = [&](int id, const char* name, const char* description, int price, int quantity,
                          const char* brand, int warranty_months, const char* photo, int ram, int storage,
                          const char* display, int touch)
    {
        add_product(id, 1, name, description, price, quantity, brand, warranty_months, photo,
                    [&](Product& product)
                    {
                        if (ram > 0)
                            product.set_property_value(laptop_ram, IntegerPropertyValue(ram));
                        if (storage > 0)
                            product.set_property_value(laptop_storage, IntegerPropertyValue(storage));
                        if (display[0] != '\0')
                            product.set_property_value(screen_type, TextPropertyValue(String(display)));
                        if (touch >= 0)
                            product.set_property_value(touchscreen, BooleanPropertyValue(touch != 0));
                    });
    };
    add_laptop(1, "IdeaPad 1", "Ноутбук с экраном 15,6 дюйма и SSD на 512 ГБ.",
                169900, 8, "Lenovo", 12, "ideapad-1.jpg", 16, 512, "", -1);
    add_laptop(2, "Vivobook 16", "Ноутбук с экраном 16 дюймов и матрицей IPS.",
                149900, 4, "ASUS", 24, "vivobook-16.jpg", 0, 0, "IPS", -1);
    add_laptop(3, "ThinkPad T14 Gen 5", "Ноутбук с экраном 14 дюймов и зарядкой через USB-C.",
                229900, 2, "Lenovo", 24, "thinkpad-t14.jpg", 0, 0, "", -1);
    add_laptop(6, "Vivobook 16, 8/256 ГБ", "Ноутбук с 8 ГБ ОЗУ и SSD на 256 ГБ.",
                129900, 7, "ASUS", 12, "vivobook-16.jpg", 8, 256, "IPS", -1);
    add_laptop(7, "IdeaPad 1, 8/512 ГБ", "Ноутбук с 8 ГБ ОЗУ и SSD на 512 ГБ.",
                154900, 5, "Lenovo", 12, "ideapad-1.jpg", 8, 512, "", -1);
    add_laptop(8, "Vivobook 16, 16 ГБ / 512 ГБ SSD", "Ноутбук с 16 ГБ ОЗУ и SSD на 512 ГБ.",
                189900, 3, "ASUS", 24, "vivobook-16.jpg", 16, 512, "IPS", -1);
    add_laptop(23, "MacBook Air 13,3 (2020)", "Ноутбук Apple с дисплеем Retina 13,3 дюйма.",
                329900, 4, "Apple", 12, "macbook-air-2020.jpg", 0, 0, "Retina", -1);

    // Учебные конфигурации для демонстрации фильтрации
    add_laptop(31, "Vivobook 16 IPS, 16/1024 ГБ", "Учебная конфигурация с экраном IPS и SSD на 1 ТБ.",
               209900, 6, "ASUS", 24, "vivobook-16.jpg", 16, 1024, "IPS", 0);
    add_laptop(32, "Vivobook 16 OLED Touch, 16/512 ГБ", "Учебная конфигурация с сенсорным OLED-экраном.",
               249900, 5, "ASUS", 24, "vivobook-16.jpg", 16, 512, "OLED", 1);
    add_laptop(33, "IdeaPad 1 IPS, 8/256 ГБ", "Учебная конфигурация с экраном IPS и SSD на 256 ГБ.",
               119900, 8, "Lenovo", 12, "ideapad-1.jpg", 8, 256, "IPS", 0);
    add_laptop(34, "ThinkPad T14 OLED Touch, 32/1024 ГБ", "Учебная конфигурация с сенсорным OLED-экраном.",
               369900, 4, "Lenovo", 24, "thinkpad-t14.jpg", 32, 1024, "OLED", 1);
    add_laptop(35, "ThinkPad T14 IPS, 16/512 ГБ", "Учебная конфигурация с экраном IPS и SSD на 512 ГБ.",
               259900, 7, "Lenovo", 24, "thinkpad-t14.jpg", 16, 512, "IPS", 0);

    // Смартфоны
    auto add_phone = [&](int id, const char* name, const char* description,
                         int price, int quantity, const char* brand, const char* photo, int memory_gb, const char* display, bool has_5g)
    {
        add_product(id, 6, name, description, price, quantity, brand, 12, photo,
                    [&](Product& product)
                    {
                        product.set_property_value(memory, IntegerPropertyValue(memory_gb));
                        product.set_property_value(screen_type, TextPropertyValue(String(display)));
                        product.set_property_value(network_5g, BooleanPropertyValue(has_5g));
                    });
    };
    add_phone(9, "Galaxy S23, 128 ГБ", "Смартфон с AMOLED-экраном 6,1 дюйма и камерой 50 Мп.",
              269900, 7, "Samsung", "galaxy-s23.jpg", 128, "AMOLED", true);
    add_phone(10, "Redmi Note 11", "Смартфон с экраном AMOLED и аккумулятором 5000 мА·ч.",
              74900, 12, "Xiaomi", "redmi-note-11.jpg", 128, "AMOLED", false);
    add_phone(15, "iPhone 15", "Смартфон с OLED-экраном 6,1 дюйма и двойной камерой.",
              349900, 6, "Apple", "iphone-15-blue.jpg", 256, "OLED", true);
    add_phone(38, "Redmi Note 11, 64 ГБ", "Учебная конфигурация смартфона с памятью 64 ГБ.",
              69900, 9, "Xiaomi", "redmi-note-11.jpg", 64, "AMOLED", false);
    add_phone(39, "iPhone 15, 128 ГБ", "Учебная конфигурация смартфона с памятью 128 ГБ.",
              299900, 6, "Apple", "iphone-15-blue.jpg", 128, "OLED", true);
    add_phone(16, "Galaxy S23, 256 ГБ", "Смартфон с экраном 6,1 дюйма и накопителем на 256 ГБ.",
              289900, 8, "Samsung", "galaxy-s23.jpg", 256, "AMOLED", true);

}
