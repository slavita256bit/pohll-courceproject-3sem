#include "SampleCatalog.h"
#include "Category.h"
#include "Product.h"
#include <functional>

// Демонстрационные категории и товары для первого запуска
void build_sample_catalog(Catalog& catalog)
{
    const PropertyDefinition warranty(1, String("Гарантия"), PropertyType::Integer, true);
    const PropertyDefinition memory(2, String("Объём памяти"), PropertyType::Integer);
    const PropertyDefinition diagonal_tablet(3, String("Диагональ планшета"), PropertyType::Real);
    const PropertyDefinition bluetooth(4, String("Bluetooth"), PropertyType::Boolean);
    const PropertyDefinition diagonal_monitor(5, String("Диагональ монитора"), PropertyType::Real);

    auto add_category = [&](int id, int parent, const char* name, std::initializer_list<PropertyDefinition> properties = {})
    {
        Category category(id, parent, String(name));
        for (const auto& property : properties)
            category.add_property(property);
        catalog.get_categories().push_back(category);
    };
    add_category(10, 0, "Электроника", {warranty});
    add_category(3, 0, "Аксессуары", {warranty});
    add_category(1, 10, "Ноутбуки");
    add_category(2, 10, "Мониторы", {diagonal_monitor});
    add_category(4, 2, "Офисные мониторы");
    add_category(5, 2, "Игровые мониторы");
    add_category(6, 10, "Смартфоны", {memory});
    add_category(7, 10, "Планшеты", {diagonal_tablet});
    add_category(8, 10, "Наушники", {bluetooth});
    add_category(12, 3, "Чехлы");
    add_category(13, 3, "Клавиатуры и мыши");

    // extra — дополнительные характеристики товара (задаются до вставки в дерево)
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
    add_product(1, 1, "IdeaPad Slim 3", "Ноутбук с экраном IPS, 16 ГБ ОЗУ и SSD на 512 ГБ.",
                169900, 8, "Lenovo", 12, "ideapad.jpg");
    add_product(2, 1, "Vivobook 15", "Ноутбук с экраном 15,6 дюйма и клавиатурой с подсветкой.",
                149900, 4, "ASUS", 24, "vivobook.jpg");
    add_product(3, 1, "ThinkPad E14", "Компактный ноутбук с экраном 14 дюймов и зарядкой USB-C.",
                229900, 2, "Lenovo", 24, "thinkpad.jpg");
    add_product(6, 1, "Vivobook 15, 8/256 ГБ", "Ноутбук с 8 ГБ ОЗУ и SSD на 256 ГБ.",
                129900, 7, "ASUS", 12, "vivobook.jpg");
    add_product(7, 1, "IdeaPad Slim 3, 8/512 ГБ", "Ноутбук с 8 ГБ ОЗУ и SSD на 512 ГБ.",
                154900, 5, "Lenovo", 12, "ideapad.jpg");
    add_product(8, 1, "Vivobook 15, 16/512 ГБ", "Ноутбук с 16 ГБ ОЗУ и SSD на 512 ГБ.",
                189900, 3, "ASUS", 24, "vivobook.jpg");
    add_product(23, 1, "MacBook Air 13", "Тонкий ноутбук с чипом M3 и экраном 13,6 дюйма.",
                329900, 4, "Apple", 12, "macbook.jpg");

    // Мониторы
    auto add_monitor = [&](int id, int category, const char* name, const char* description,
                           int price, int quantity, const char* brand, int warranty_months, const char* photo, double diagonal)
    {
        add_product(id, category, name, description, price, quantity, brand, warranty_months, photo,
                    [&](Product& product) { product.set_property_value(diagonal_monitor, RealPropertyValue(diagonal)); });
    };
    add_monitor(4, 4, "UltraSharp U2424H", "Монитор IPS с экраном 24 дюйма и частотой 120 Гц.",
                81900, 6, "Dell", 36, "ultrasharp.jpg", 24.0);
    add_monitor(5, 5, "24G4X", "Игровой монитор с частотой обновления 180 Гц.",
                56900, 9, "AOC", 24, "aoc.jpg", 24.0);
    add_monitor(24, 5, "Odyssey G5", "Игровой изогнутый монитор с экраном 27 дюймов и частотой 165 Гц.",
                99900, 5, "Samsung", 24, "odyssey.jpg", 27.0);

    // Смартфоны
    auto add_phone = [&](int id, const char* name, const char* description,
                         int price, int quantity, const char* brand, const char* photo, int memory_gb)
    {
        add_product(id, 6, name, description, price, quantity, brand, 12, photo,
                    [&](Product& product) { product.set_property_value(memory, IntegerPropertyValue(memory_gb)); });
    };
    add_phone(9, "Galaxy A55", "Смартфон с AMOLED-экраном 6,4 дюйма и камерой 50 Мп.",
              269900, 7, "Samsung", "galaxy.jpg", 128);
    add_phone(10, "Redmi Note 13", "Смартфон с экраном 6,6 дюйма и батареей 5000 мА·ч.",
              74900, 12, "Xiaomi", "redmi.jpg", 128);
    add_phone(15, "iPhone 15", "Смартфон с OLED-экраном 6,1 дюйма и двойной камерой.",
              349900, 6, "Apple", "iphone.jpg", 256);
    add_phone(16, "Galaxy S24", "Смартфон с экраном 6,2 дюйма и камерой 50 Мп.",
              289900, 8, "Samsung", "galaxy.jpg", 256);

    // Планшеты
    auto add_tablet = [&](int id, const char* name, const char* description,
                          int price, int quantity, const char* brand, const char* photo, double diagonal)
    {
        add_product(id, 7, name, description, price, quantity, brand, 12, photo,
                    [&](Product& product) { product.set_property_value(diagonal_tablet, RealPropertyValue(diagonal)); });
    };
    add_tablet(11, "iPad 10", "Планшет с экраном 10,9 дюйма и чипом A14.",
               129900, 5, "Apple", "ipad.jpg", 10.9);
    add_tablet(12, "Galaxy Tab A9", "Планшет с экраном 11 дюймов для учёбы и работы.",
               79900, 8, "Samsung", "tab.jpg", 11.0);
    add_tablet(17, "Lenovo Tab M10", "Бюджетный планшет с экраном 10,1 дюйма для фильмов.",
               59900, 10, "Lenovo", "tab.jpg", 10.1);

    // Наушники
    auto add_headphones = [&](int id, const char* name, const char* description,
                              int price, int quantity, const char* brand, bool has_bluetooth)
    {
        add_product(id, 8, name, description, price, quantity, brand, 12, "buds.jpg",
                    [&](Product& product) { product.set_property_value(bluetooth, BooleanPropertyValue(has_bluetooth)); });
    };
    add_headphones(18, "AirPods Pro 2", "Беспроводные наушники с шумоподавлением.", 89900, 15, "Apple", true);
    add_headphones(19, "Galaxy Buds3", "Вкладыши с активным шумоподавлением.", 54900, 20, "Samsung", true);
    add_headphones(20, "Проводные наушники", "Проводные вкладыши с пультом на кабеле.", 9900, 30, "Xiaomi", false);

    // Аксессуары
    add_product(13, 12, "Чехол Forcell 15.6", "Влагостойкий чехол с отделением для документов.",
                8900, 20, "Forcell", 6, "case.jpg");
    add_product(21, 12, "Чехол Apple для iPhone", "Силиконовый чехол с защитой камеры.",
                12900, 25, "Apple", 6, "case.jpg");
    add_product(14, 13, "Мышь беспроводная", "Беспроводная мышь с тихими кнопками и USB-приёмником.",
                6900, 15, "Baseus", 12, "mouse.jpg");
    add_product(22, 13, "Клавиатура механическая", "Механическая клавиатура с подсветкой и сменными свитчами.",
                18900, 10, "A4Tech", 24, "keyboard.jpg");
}
