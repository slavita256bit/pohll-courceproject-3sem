#include "CategoryProducts.h"
#include "../../errors/ContainerError.h"
#include "../../errors/InputError.h"

// Получение всех товаров категории
std::vector<const Product*> CategoryProducts::get_all_products() const
{
    std::vector<const Product*> result;
    for (const auto& product : iterate(products))
        result.push_back(&product);
    return result;
}

// Поиск товара по ID
const Product* CategoryProducts::find_product(int product_id) const
{
    for (const auto& product : iterate(products))
    {
        if (product.get_id() == product_id)
            return &product;
    }

    return nullptr;
}

// Поиск товара по ID (изменяемый)
Product* CategoryProducts::find_product(int product_id)
{
    Product dummy;
    dummy.set_id(product_id);
    try
    {
        return products.find(dummy)->get_value();
    }
    catch (const ContainerError&)
    {
        return nullptr;
    }
}

// Удаление товара из дерева по ID
bool CategoryProducts::remove_product(int product_id)
{
    const Product* found = find_product(product_id);
    if (!found)
        return false;

    return products.find(*found)->remove();
}

// Отбор активных товаров, подходящих под фильтр и текстовый критерий
std::generator<const Product&> CategoryProducts::filter(ProductFilter filter,
                                                        std::function<bool(const Product&)> text_search) const
{
    for (const auto& product : iterate(products))
    {
        if (!product.is_active() || !filter.matches(product))
            continue;
        if (text_search && !text_search(product))
            continue;
        co_yield product;
    }
}

// Добавление копии товара в дерево категории; дубликат ID отклоняется
void CategoryProducts::add(const Product& product)
{
    if (find_product(product.get_id()))
        throw InputError(ErrorCode::ValueOutOfRange, "Идентификатор товара уже занят", "товар");

    this->products.add(product);
}

const Product& FilteredProduct::get_product() const { return *product; }
double FilteredProduct::get_rating() const { return rating; }
bool FilteredProduct::operator<(const FilteredProduct& other) const { return *product < *other.product; }
bool FilteredProduct::operator==(const FilteredProduct& other) const { return *product == *other.product; }
