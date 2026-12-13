#include "SampleCatalog.h"
#include "model/catalog/Catalog.h"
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
    add_category(14, 10, "Умные часы");
    add_category(15, 10, "Портативные колонки");
    add_category(16, 10, "Сетевое оборудование");
    add_category(17, 3, "Веб-камеры");
    add_category(18, 3, "Внешние накопители");
    add_category(19, 3, "Внешние аккумуляторы");
    add_category(20, 3, "Игровые контроллеры");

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
    add_product(1, 1, "IdeaPad 1", "Ноутбук с экраном 15,6 дюйма и SSD на 512 ГБ.",
                169900, 8, "Lenovo", 12, "ideapad-1.jpg");
    add_product(2, 1, "Vivobook 16", "Ноутбук с экраном 16 дюймов и матрицей IPS.",
                149900, 4, "ASUS", 24, "vivobook-16.jpg");
    add_product(3, 1, "ThinkPad T14 Gen 5", "Ноутбук с экраном 14 дюймов и зарядкой через USB-C.",
                229900, 2, "Lenovo", 24, "thinkpad-t14.jpg");
    add_product(6, 1, "Vivobook 16, 8/256 ГБ", "Ноутбук с 8 ГБ ОЗУ и SSD на 256 ГБ.",
                129900, 7, "ASUS", 12, "vivobook-16.jpg");
    add_product(7, 1, "IdeaPad 1, 8/512 ГБ", "Ноутбук с 8 ГБ ОЗУ и SSD на 512 ГБ.",
                154900, 5, "Lenovo", 12, "ideapad-1.jpg");
    add_product(8, 1, "Vivobook 16, 16 ГБ / 512 ГБ SSD", "Ноутбук с 16 ГБ ОЗУ и SSD на 512 ГБ.",
                189900, 3, "ASUS", 24, "vivobook-16.jpg");
    add_product(23, 1, "MacBook Air 13,3 (2020)", "Ноутбук Apple с дисплеем Retina 13,3 дюйма.",
                329900, 4, "Apple", 12, "macbook-air-2020.jpg");

    // Мониторы
    auto add_monitor = [&](int id, int category, const char* name, const char* description,
                           int price, int quantity, const char* brand, int warranty_months, const char* photo, double diagonal)
    {
        add_product(id, category, name, description, price, quantity, brand, warranty_months, photo,
                    [&](Product& product) { product.set_property_value(diagonal_monitor, RealPropertyValue(diagonal)); });
    };
    add_monitor(4, 4, "UltraSharp U2724D", "Монитор IPS с экраном 27 дюймов и частотой 120 Гц.",
                81900, 6, "Dell", 36, "dell-u2724d.jpg", 27.0);
    add_monitor(5, 5, "24G42E", "Игровой монитор с частотой обновления 180 Гц.",
                56900, 9, "AOC", 24, "aoc-24g42e.jpg", 23.8);
    add_monitor(24, 5, "Odyssey G5", "Игровой изогнутый монитор с экраном 27 дюймов и частотой 165 Гц.",
                99900, 5, "Samsung", 24, "odyssey-g5-27.jpg", 27.0);

    // Смартфоны
    auto add_phone = [&](int id, const char* name, const char* description,
                         int price, int quantity, const char* brand, const char* photo, int memory_gb)
    {
        add_product(id, 6, name, description, price, quantity, brand, 12, photo,
                    [&](Product& product) { product.set_property_value(memory, IntegerPropertyValue(memory_gb)); });
    };
    add_phone(9, "Galaxy S23, 128 ГБ", "Смартфон с AMOLED-экраном 6,1 дюйма и камерой 50 Мп.",
              269900, 7, "Samsung", "galaxy-s23.jpg", 128);
    add_phone(10, "Redmi Note 11", "Смартфон с экраном AMOLED и аккумулятором 5000 мА·ч.",
              74900, 12, "Xiaomi", "redmi-note-11.jpg", 128);
    add_phone(15, "iPhone 15", "Смартфон с OLED-экраном 6,1 дюйма и двойной камерой.",
              349900, 6, "Apple", "iphone-15-blue.jpg", 256);
    add_phone(16, "Galaxy S23, 256 ГБ", "Смартфон с экраном 6,1 дюйма и накопителем на 256 ГБ.",
              289900, 8, "Samsung", "galaxy-s23.jpg", 256);

    // Планшеты
    auto add_tablet = [&](int id, const char* name, const char* description,
                          int price, int quantity, const char* brand, const char* photo, double diagonal)
    {
        add_product(id, 7, name, description, price, quantity, brand, 12, photo,
                    [&](Product& product) { product.set_property_value(diagonal_tablet, RealPropertyValue(diagonal)); });
    };
    add_tablet(11, "iPad Pro", "Планшет Apple для работы с графикой и документами.",
               129900, 5, "Apple", "ipad-pro.jpg", 12.9);
    add_tablet(12, "Galaxy Tab, SM-X406B", "Планшет с поддержкой 5G и накопителем на 128 ГБ.",
               79900, 8, "Samsung", "samsung-sm-x406b.jpg", 10.9);

    // Наушники
    auto add_headphones = [&](int id, const char* name, const char* description,
                              int price, int quantity, const char* brand, const char* photo)
    {
        add_product(id, 8, name, description, price, quantity, brand, 12, photo,
                    [&](Product& product) { product.set_property_value(bluetooth, BooleanPropertyValue(true)); });
    };
    add_headphones(18, "AirPods", "Беспроводные наушники с зарядным футляром.", 89900, 15, "Apple", "apple-airpods.jpg");
    add_headphones(19, "Galaxy Buds", "Внутриканальные наушники с зарядным футляром.", 54900, 20, "Samsung", "samsung-galaxy-buds.jpg");
    add_headphones(20, "Sony Bluetooth", "Накладные беспроводные наушники.", 24900, 9, "Sony", "sony-headphones.jpg");

    // Аксессуары
    add_product(13, 12, "Чехол для iPhone 16", "Прозрачный противоударный чехол.",
                3900, 20, "Smart-Cases", 6, "iphone-16-clear-case.jpg");
    add_product(21, 12, "Чехол для iPhone 16 Pro", "Прозрачный чехол с выступающими краями вокруг камеры.",
                4900, 25, "Smart-Cases", 6, "iphone-16-clear-case.jpg");
    add_product(14, 13, "G PRO 2 LIGHTSPEED", "Беспроводная игровая мышь белого цвета.",
                35900, 7, "Logitech", 12, "logitech-g-pro-2.jpg");
    add_product(22, 13, "BlackWidow V4 X", "Механическая клавиатура с подсветкой.",
                49900, 6, "Razer", 24, "blackwidow-v4-x.jpg");
    add_product(17, 17, "HD Webcam C505", "Веб-камера с микрофоном для видеосвязи.",
                13900, 7, "Logitech", 12, "logitech-c505.jpg");
    add_product(25, 14, "Apple Watch GPS", "Умные часы с черным спортивным ремешком.",
                99900, 6, "Apple", 12, "apple-watch.jpg");
    add_product(26, 15, "JBL Bluetooth", "Портативная беспроводная колонка.",
                34900, 8, "JBL", 12, "jbl-bluetooth-speaker.jpg");
    add_product(27, 16, "SWR-1200L4", "Беспроводной маршрутизатор с внешними антеннами.",
                19900, 6, "Softel", 12, "softel-swr-1200l4.jpg");
    add_product(28, 18, "Portable SSD T5", "Внешний твердотельный накопитель с подключением USB.",
                45900, 7, "Samsung", 24, "samsung-portable-ssd-t5.jpg");
    add_product(29, 19, "RAVPower 26800", "Внешний аккумулятор емкостью 26 800 мА·ч.",
                18900, 12, "RAVPower", 12, "ravpower-26800.jpg");
    add_product(30, 20, "Xbox Wireless Controller", "Беспроводной игровой контроллер черного цвета.",
                25900, 9, "Microsoft", 12, "xbox-wireless-controller.jpg");
}
