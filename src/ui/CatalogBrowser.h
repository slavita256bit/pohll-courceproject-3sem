#pragma once
#include "../model/catalog/Catalog.h"

enum class CatalogSort
{
    PriceAscending,
    PriceDescending,
    RatingDescending,
    RatingAscending
};
#include "../model/catalog/ProductFilter.h"
#include "../model/sales/Review.h"
#include <QComboBox>
#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <functional>
#include <vector>

class ProductCard;
class Cart;

// Контролы одного фильтра по характеристике категории
struct FilterControl
{
    PropertyDefinition definition;
    QWidget* row = nullptr;
    QComboBox* combo = nullptr;                              // Текстовое/логическое значение
    QCheckBox* any_box = nullptr;                            // «Любое» для числовых диапазонов
    QSpinBox* min_spin = nullptr;
    QSpinBox* max_spin = nullptr;
    QDoubleSpinBox* min_double = nullptr;
    QDoubleSpinBox* max_double = nullptr;

    bool is_active() const;                                  // Задано ли условие (не «Любое»)
    void reset();                                            // Сброс к «Любое»
    void add_condition(ProductFilter& filter) const;         // Условие этого контрола в фильтр
};

// Браузер каталога: дерево категорий, фильтры, сортировка и карточки товаров.
// Владеет UI-логикой отображения каталога; данные принадлежат вызывающему.
class CatalogBrowser
{
public:
    CatalogBrowser(Catalog& catalog, std::vector<Review>& reviews, Cart& cart,
                   QTreeWidget* categories, QVBoxLayout* filtersLayout,
                   QScrollArea* scroll, QGridLayout* cardGrid,
                   QLabel* breadcrumb, QLabel* categoryTitle, QLabel* catalogStatus,
                   QLineEdit* search, QComboBox* sort, QPushButton* reset,
                   QLabel* filtersTitle);

    void load_catalog(const String& directory);              // Загрузка каталога с диска
    void build_category_tree();                              // Построение дерева категорий
    void update_catalog();                                   // Обновление списка товаров
    void reset_filters();                                    // Сброс фильтров и поиска
    void arrange_cards();                                    // Раскладка карточек по ширине
    void ensure_data_images();                               // Копирование изображений товаров
    void mark_dirty();                                       // Пометить каталог изменённым

    // Обратные вызовы к главному окну
    std::function<void(const Product&)> on_add_to_cart;
    std::function<void(const Product&)> on_remove_from_cart;
    std::function<void(const Product&)> on_show_product;
    std::function<int(int)> cart_quantity_of;
    std::function<double(int)> rating_of;

private:
    Catalog& catalog;
    std::vector<Review>& reviews;
    Cart& cart;

    QTreeWidget* categories;
    QVBoxLayout* filtersLayout;
    QScrollArea* scroll;
    QGridLayout* cardGrid;
    QLabel* breadcrumb;
    QLabel* categoryTitle;
    QLabel* catalogStatus;
    QLineEdit* search;
    QComboBox* sort;
    QPushButton* reset;
    QLabel* filtersTitle;

    std::vector<PropertyDefinition> leaf_properties;         // Свойства текущей конечной категории
    std::vector<FilterControl> filter_controls;              // Динамические фильтры
    int filters_category = -1;                               // Категория, под которую собраны фильтры
    bool catalog_dirty = true;                               // Каталог изменился -- перестроить фильтры
    std::vector<ProductCard*> cards;
    int column_count = 0;

    void select_first_leaf();                                // Выбор первой конечной категории
    void rebuild_filters();                                  // Фильтры по свойствам текущей категории
    ProductFilter build_filter() const;                      // Фильтр по всем активным контролам
};
