// Демонстрация алгоритмов раздела 3. Первая часть проверяет настоящий каталог модели
// (CategoryProducts::filter, ProductFilter, временное дерево сортировки -- как в MainWindow).
// Вторая часть -- отдельный учебный сценарий оформления заказа, к приложению отношения не имеет.
// Сборка из корня проекта:
// c++ -std=c++23 -Isrc examples/algorithms.cpp src/containers/String.cpp \
//     src/errors/Error.cpp src/errors/InputError.cpp src/errors/ContainerError.cpp \
//     src/storage/input.cpp src/model/validation.cpp \
//     src/model/catalog/Category.cpp src/model/catalog/CategoryProducts.cpp \
//     src/model/catalog/Product.cpp src/model/catalog/ProductFilter.cpp \
//     src/model/catalog/PropertyDefinition.cpp src/model/catalog/PropertyValue.cpp \
//     -o /tmp/marketplace-demo
#include "../src/containers/BinaryTree.h"
#include "../src/containers/String.h"
#include "../src/model/catalog/Category.h"
#include "../src/model/catalog/CategoryProducts.h"
#include "../src/model/catalog/FilteredProduct.h"
#include "../src/model/catalog/Product.h"
#include "../src/model/catalog/ProductFilter.h"

#include <cassert>
#include <cctype>
#include <generator>
#include <iostream>
#include <map>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

namespace algorithms_demo
{
enum class CatalogSort { PriceAscending, PriceDescending, RatingDescending, RatingAscending };

// Сортировка отобранных товаров временным деревом -- тот же маршрут, что в MainWindow::update_catalog.
// Возвращаемые указатели действительны, пока живо дерево категории.
std::vector<const Product*> sort_products(const std::vector<const Product*>& selected,
                                          CatalogSort sort_order,
                                          const std::map<int, double>& rating_of)
{
    BinaryTree<FilteredProduct> tree([sort_order](const FilteredProduct& a, const FilteredProduct& b)
    {
        const auto& first = a.get_product();
        const auto& second = b.get_product();
        if (sort_order == CatalogSort::PriceAscending || sort_order == CatalogSort::PriceDescending)
        {
            if (first.get_price() != second.get_price())
                return sort_order == CatalogSort::PriceAscending
                    ? first.get_price() < second.get_price()
                    : first.get_price() > second.get_price();
        }
        else if (a.get_rating() != b.get_rating())           // Рейтинг хранится рядом со ссылкой; без оценок -- 0
        {
            return sort_order == CatalogSort::RatingDescending
                ? a.get_rating() > b.get_rating()
                : a.get_rating() < b.get_rating();
        }
        return a < b;                                       // Равные ключи -- по ID товара
    });
    for (const auto* product : selected)
    {
        const auto found = rating_of.find(product->get_id());
        tree.add(FilteredProduct(*product, found != rating_of.end() ? found->second : 0.0));
    }

    std::vector<const Product*> sorted;
    for (const auto& entry : iterate(tree))
        sorted.push_back(&entry.get_product());
    return sorted;
}

// Материализация генератора отбора в вектор указателей (ссылки действительны, пока жива категория)
std::vector<const Product*> collect(std::generator<const Product&> selected)
{
    std::vector<const Product*> result;
    for (const auto& product : selected)
        result.push_back(&product);
    return result;
}
}

int main()
{
    using algorithms_demo::CatalogSort;
    using algorithms_demo::collect;
    using algorithms_demo::sort_products;

    // Характеристики и категории -- настоящие классы модели
    const PropertyDefinition memory(7, String("объём"), PropertyType::Integer);
    const PropertyDefinition color(8, String("цвет"), PropertyType::Text);
    const PropertyDefinition bluetooth(9, String("Bluetooth"), PropertyType::Boolean);
    const PropertyDefinition weight(10, String("масса"), PropertyType::Real, true);

    Category smartphones(11, 10, String("Смартфоны"));
    smartphones.add_property(memory);
    Category electronics(10, 0, String("Электроника"));
    electronics.add_property(color);
    const std::vector<Category> categories{electronics, smartphones};
    std::vector<PropertyDefinition> properties;
    smartphones.collect_properties(categories, properties);
    assert(properties.size() == 2 && properties[0].get_id() == 7 && properties[1].get_id() == 8);

    // Товары категории -- в настоящем дереве CategoryProducts (свойства задаём до вставки)
    CategoryProducts catalog;
    Product first(1, 11, String("Первый"), String("описание"), 3200, 5, String("BrandA"));
    Product second(2, 11, String("Второй"), String("описание"), 2700, 2, String("BrandB"));
    Product third(3, 11, String("Третий"), String("описание"), 2700, 1, String("BrandB"));
    Product hidden(4, 11, String("Скрытый"), String("описание"), 100, 1, String("BrandA"));
    first.set_property_value(memory, IntegerPropertyValue(16));
    second.set_property_value(memory, IntegerPropertyValue(8));
    for (auto* product : {&first, &second})
    {
        product->set_property_value(color, TextPropertyValue(String("белый")));
        product->set_property_value(bluetooth, BooleanPropertyValue(true));
    }
    first.set_property_value(weight, RealPropertyValue(1.25));
    second.set_property_value(weight, RealPropertyValue(2.5));
    third.set_property_value(color, TextPropertyValue(String("чёрный")));
    third.set_property_value(bluetooth, BooleanPropertyValue(false));
    hidden.set_active(false);
    catalog.add(first);
    catalog.add(second);
    catalog.add(third);
    catalog.add(hidden);

    const Product* first_ptr = catalog.find_product(1);
    const Product* second_ptr = catalog.find_product(2);
    const Product* third_ptr = catalog.find_product(3);

    // Пустая категория и неактивный товар не попадают в отбор
    const CategoryProducts empty_category;
    assert(collect(empty_category.filter(ProductFilter{})).empty());

    // Все четыре типа условий одним фильтром
    ProductFilter filter;
    filter.add_condition(new IntegerFilterCondition(memory, 8, 16));
    filter.add_condition(new TextFilterCondition(color, String("белый")));
    filter.add_condition(new BooleanFilterCondition(bluetooth, true));
    filter.add_condition(new RealFilterCondition(weight, 1.25, 2.5));
    const auto selected = collect(catalog.filter(filter));
    assert(selected.size() == 2);

    // Текстовый критерий передаётся вызываемым объектом: поиск по имени и марке без учёта регистра
    const auto by_text = collect(catalog.filter(ProductFilter{}, [](const Product& product)
    {
        const auto lowered = [](const String& value)
        {
            std::string text(value.begin(), value.end());
            for (auto& ch : text)
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            return text;
        };
        constexpr std::string_view needle = "brandb";
        return lowered(product.get_name()).find(needle) != std::string::npos
            || lowered(product.get_brand()).find(needle) != std::string::npos;
    }));
    assert(by_text.size() == 2 && by_text[0]->get_id() == 2 && by_text[1]->get_id() == 3);

    // Отсутствующая необязательная характеристика не исключает товар
    ProductFilter memory_filter;
    memory_filter.add_condition(new IntegerFilterCondition(memory, 8, 16));
    assert(collect(catalog.filter(memory_filter)).size() == (INCLUDE_PRODUCTS_WITH_MISSING_PROPERTY ? 3 : 2));

    // Сортировка по цене и рейтингу, при равных ключах -- по ID
    const std::map<int, double> rating_of{{1, 4.5}, {2, 0.0}, {3, 0.0}, {4, 0.0}};
    const auto all = collect(catalog.filter(ProductFilter{}));
    assert(all.size() == 3);                                // Неактивный товар не отобран
    const auto by_price = sort_products(all, CatalogSort::PriceAscending, rating_of);
    assert(by_price.size() == 3 && by_price[0] == second_ptr && by_price[1] == third_ptr && by_price[2] == first_ptr);
    const auto by_price_desc = sort_products(all, CatalogSort::PriceDescending, rating_of);
    assert(by_price_desc[0] == first_ptr && by_price_desc[1] == second_ptr && by_price_desc[2] == third_ptr);
    const auto by_rating = sort_products(all, CatalogSort::RatingDescending, rating_of);
    assert(by_rating[0] == first_ptr && by_rating[1] == second_ptr && by_rating[2] == third_ptr);

    // Отдельный учебный сценарий: оформление заказа (к приложению отношения не имеет)
    struct DemoProduct { int price; int quantity; };
    struct CartItem { int product_id; int quantity; };
    struct DemoOrder { int buyer_id; std::vector<std::pair<int, int>> items; };
    class Checkout
    {
        std::map<int, DemoProduct*> products;
        std::vector<DemoOrder> orders;
        std::mutex data_mutex;
    public:
        explicit Checkout(std::map<int, DemoProduct*> inventory) : products(std::move(inventory)) {}
        bool place_order(int buyer_id, const std::vector<CartItem>& cart)
        {
            if (cart.empty())
                return false;
            const std::lock_guard lock(data_mutex);         // Один объект координирует операции внутри процесса
            std::map<int, int> requested;
            for (const auto& item : cart)
            {
                const auto found = products.find(item.product_id);
                if (found == products.end())
                    return false;
                const int stock = found->second->quantity;
                int& total = requested[item.product_id];
                if (item.quantity <= 0 || item.quantity > stock - total)
                    return false;
                total += item.quantity;
            }
            orders.push_back({buyer_id, {requested.begin(), requested.end()}});
            for (const auto& [id, quantity] : requested)
                products.at(id)->quantity -= quantity;
            return true;
        }
        int order_count() const { return static_cast<int>(orders.size()); }
    };

    DemoProduct first_stock{3200, 5};
    DemoProduct second_stock{2700, 2};
    Checkout checkout({{1, &first_stock}, {2, &second_stock}});
    assert(!checkout.place_order(1, {}));
    assert(!checkout.place_order(1, {{1, 2}, {2, 1}, {2, 2}}));   // Недостаточный остаток
    assert(first_stock.quantity == 5 && second_stock.quantity == 2);
    assert(checkout.place_order(1, {{1, 2}, {2, 2}}));
    assert(first_stock.quantity == 3 && second_stock.quantity == 0 && checkout.order_count() == 1);

    std::cout << "Проверены сбор характеристик, фильтрация, сортировка и оформление заказа.\n";
}
