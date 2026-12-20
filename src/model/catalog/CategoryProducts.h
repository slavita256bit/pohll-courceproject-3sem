#pragma once
#include "../../containers/BinaryTree.h"
#include "FilteredProduct.h"
#include "Product.h"
#include "ProductFilter.h"
#include <functional>
#include <generator>
#include <vector>

class CategoryProducts
{
private:
    BinaryTree<Product> products;                            // Товары категории в дереве по ID

public:
    void add(const Product& product);                        // Добавить товар в дерево
    std::vector<const Product*> get_all_products() const;    // Все товары категории
    const Product* find_product(int product_id) const;       // Поиск товара по ID
    Product* find_product(int product_id);                   // Поиск товара по ID (изменяемый)
    bool remove_product(int product_id);                     // Удаление товара из дерева
    // Отбор товаров. Ссылки действительны, пока дерево живо и товары не удалены.
    std::generator<const Product&> filter(ProductFilter filter,
                                          std::function<bool(const Product&)> text_search = {}) const;
};
