#pragma once
#include "../History.h"
#include "Category.h"
#include "CategoryProducts.h"
#include "Product.h"
#include <map>
#include <vector>

// Каталог приложения: категории и товары конечных категорий
class Catalog
{
private:
    std::vector<Category> categories;                        // Все категории
    std::map<int, CategoryProducts> products;                // Товары по ID конечной категории
    History* history = nullptr;                              // Единый стек отмены (nullptr -- без записи отмен)

    void push_undo(Change* change);                          // Добавление записи об изменении в историю
    void validate_category(const Category& category, bool is_new) const;  // Проверка категории

public:
    void set_history(History* stack);                             // Единый стек отмены (nullptr -- без записи)

    const std::vector<Category>& get_categories() const;          // Все категории
    const std::map<int, CategoryProducts>& get_products() const;  // Товары по ID конечной категории
    std::vector<Category>& get_categories();
    std::map<int, CategoryProducts>& get_products();

    CategoryProducts& products_of(int category_id);          // Товары категории (создаёт пустые при первом обращении)
    const Product* find_product(int product_id) const;       // Поиск товара по ID во всех категориях
    int next_product_id() const;                             // Свободный идентификатор товара
    int next_category_id() const;                            // Свободный идентификатор категории
    Product* find_product(int product_id);

    void add_category(const Category& category);             // Добавление категории (с отменой)
    void edit_category(const Category& category);            // Изменение категории (с отменой)
    void add_product(const Product& product);                // Добавление товара (с отменой)
    void edit_product(const Product& product);               // Изменение товара (с отменой)
    void delete_product(int product_id);                     // Удаление: товар становится неактивным (с отменой)
    void set_product_quantity(int product_id, int quantity); // Остаток без записи в стек отмены (восстановление при отмене заказа)

    void load(const String& directory);                      // Загрузка каталога из каталога данных
    void save(const String& directory) const;                // Сохранение каталога в каталог данных
};
