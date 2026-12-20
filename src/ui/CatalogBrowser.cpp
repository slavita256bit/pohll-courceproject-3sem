#include "CatalogBrowser.h"
#include "ProductCard.h"
#include "qt_convert.h"
#include "../model/accounts/Buyer.h"
#include "../model/catalog/FilteredProduct.h"
#include "../model/validation.h"
#include "../errors/ErrorFile.h"
#include "../errors/InputError.h"
#include "../storage/TextFile.h"
#include "SampleCatalog.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QHBoxLayout>
#include <QSignalBlocker>
#include <QTimer>
#include <algorithm>
#include <map>
#include <set>

static int columns_for_width(int width);

CatalogBrowser::CatalogBrowser(Catalog& catalog, std::vector<Review>& reviews, Cart& cart,
                               QTreeWidget* categories, QVBoxLayout* filtersLayout,
                               QScrollArea* scroll, QGridLayout* cardGrid,
                               QLabel* breadcrumb, QLabel* categoryTitle, QLabel* catalogStatus,
                               QLineEdit* search, QComboBox* sort, QPushButton* reset,
                               QLabel* filtersTitle)
    : catalog(catalog), reviews(reviews), cart(cart),
      categories(categories), filtersLayout(filtersLayout), scroll(scroll), cardGrid(cardGrid),
      breadcrumb(breadcrumb), categoryTitle(categoryTitle), catalogStatus(catalogStatus),
      search(search), sort(sort), reset(reset), filtersTitle(filtersTitle)
{
}

void CatalogBrowser::mark_dirty()
{
    this->catalog_dirty = true;
}

// Загрузка каталога из файлов; если данных нет -- демонстрационный каталог и сохранение
void CatalogBrowser::load_catalog(const String& directory)
{
    try
    {
        this->catalog.load(directory);
    }
    catch (const ErrorFile& error)
    {
        // Повреждённые данные не перезаписываются: только показываем ошибку
        if (error.get_code() != static_cast<int>(ErrorCode::FileOpen))
            throw;

        build_sample_catalog(this->catalog);
        this->catalog.save(directory);
    }
}

// Картинки товаров копируются в data/images рядом с исполняемым файлом
void CatalogBrowser::ensure_data_images()
{
    const QString source = QCoreApplication::applicationDirPath() + QStringLiteral("/assets/products");
    const QString target = QCoreApplication::applicationDirPath() + QStringLiteral("/data/images");
    if (QDir(target).exists() && !QDir(target).entryList(QDir::Files).isEmpty())
        return;

    QDir().mkpath(target);
    const auto files = QDir(source).entryList(QDir::Files);
    for (const auto& file : files)
        QFile::copy(source + QLatin1Char('/') + file, target + QLatin1Char('/') + file);
}

// Построение дерева категорий по parent_id
void CatalogBrowser::build_category_tree()
{
    categories->clear();

    std::map<int, QTreeWidgetItem*> nodes;
    for (const auto& category : this->catalog.get_categories())
    {
        auto* item = new QTreeWidgetItem({to_qt(category.get_name())});
        item->setData(0, Qt::UserRole, category.get_id());
        nodes[category.get_id()] = item;
    }
    for (const auto& category : this->catalog.get_categories())
    {
        auto* item = nodes[category.get_id()];
        const auto parent = nodes.find(category.get_parent_id());
        if (category.get_parent_id() != 0 && parent != nodes.end())
            parent->second->addChild(item);
        else
            categories->addTopLevelItem(item);
    }

    categories->expandAll();
    this->filters_category = -1;
    select_first_leaf();
}

// Выбор первой конечной категории с товарами
void CatalogBrowser::select_first_leaf()
{
    std::function<void(QTreeWidgetItem*)> visit = [this, &visit](QTreeWidgetItem* item)
    {
        for (int i = 0; i < item->childCount(); i++)
            visit(item->child(i));

        const int id = item->data(0, Qt::UserRole).toInt();
        const bool leaf = item->childCount() == 0;
        if (leaf && id > 0 && this->catalog.get_products().count(id) > 0)
            categories->setCurrentItem(item);
    };
    for (int i = 0; i < categories->topLevelItemCount(); i++)
        visit(categories->topLevelItem(i));
}

// Перестроение фильтров по свойствам текущей конечной категории
void CatalogBrowser::rebuild_filters()
{
    for (auto& control : this->filter_controls)
        delete control.row;
    this->filter_controls.clear();
    while (auto* item = filtersLayout->takeAt(0))
    {
        delete item->widget();
        delete item;
    }

    const auto* category = categories->currentItem();
    const int category_id = category ? category->data(0, Qt::UserRole).toInt() : 0;
    const auto found = this->catalog.get_products().find(category_id);

    for (const auto& definition : this->leaf_properties)
    {
        auto* row = new QWidget;
        auto* row_layout = new QVBoxLayout(row);
        row_layout->setContentsMargins(0, 0, 0, 0);
        row_layout->setSpacing(2);
        auto* label = new QLabel(to_qt(definition.get_name()));
        label->setObjectName("mutedLabel");
        row_layout->addWidget(label);

        FilterControl control;
        control.definition = definition;
        switch (definition.get_type())
        {
        case PropertyType::Text:
        {
            auto* combo = new QComboBox;
            combo->addItem(QObject::tr("Любое"), QString());
            // Все значения характеристики у товаров категории
            std::set<QString> values;
            if (found != this->catalog.get_products().end())
            {
                for (const auto* product : found->second.get_all_products())
                {
                    if (const auto* value = product->get_property_value(definition.get_id());
                        value && value->get_type() == PropertyType::Text)
                    {
                        const auto& text = static_cast<const TextPropertyValue&>(*value).get_value();
                        values.insert(to_qt(text));
                    }
                }
            }
            for (const auto& value : values)
                combo->addItem(value, value);
            row_layout->addWidget(combo);
            control.combo = combo;
            break;
        }
        case PropertyType::Boolean:
        {
            auto* combo = new QComboBox;
            combo->addItem(QObject::tr("Любое"), 2);
            combo->addItem(QObject::tr("Да"), 1);
            combo->addItem(QObject::tr("Нет"), 0);
            row_layout->addWidget(combo);
            control.combo = combo;
            break;
        }
        case PropertyType::Integer:
        case PropertyType::Real:
        {
            auto* any = new QCheckBox(QObject::tr("Любое"));
            any->setChecked(true);
            row_layout->addWidget(any);

            auto* range = new QWidget;
            auto* range_layout = new QHBoxLayout(range);
            range_layout->setContentsMargins(0, 0, 0, 0);
            range_layout->setSpacing(6);
            if (definition.get_type() == PropertyType::Integer)
            {
                auto* min_spin = new QSpinBox;
                min_spin->setRange(0, 1000000);
                auto* max_spin = new QSpinBox;
                max_spin->setRange(0, 1000000);
                max_spin->setValue(1000000);
                range_layout->addWidget(min_spin);
                range_layout->addWidget(max_spin);
                control.min_spin = min_spin;
                control.max_spin = max_spin;
            }
            else
            {
                auto* min_spin = new QDoubleSpinBox;
                min_spin->setRange(0, 1000000000.0);
                min_spin->setDecimals(2);
                auto* max_spin = new QDoubleSpinBox;
                max_spin->setRange(0, 1000000000.0);
                max_spin->setDecimals(2);
                max_spin->setValue(1000000000.0);
                range_layout->addWidget(min_spin);
                range_layout->addWidget(max_spin);
                control.min_double = min_spin;
                control.max_double = max_spin;
            }
            range->setEnabled(false);
            QObject::connect(any, &QCheckBox::toggled, range, [range](bool checked) { range->setEnabled(!checked); });
            row_layout->addWidget(range);
            control.any_box = any;
            break;
        }
        }

        control.row = row;
        filtersLayout->addWidget(row);
        this->filter_controls.push_back(control);
    }

    filtersTitle->setVisible(!this->filter_controls.empty());
}

// Сброс всех фильтров и поиска
void CatalogBrowser::reset_filters()
{
    const QSignalBlocker search_blocker(search);
    search->clear();
    for (auto& control : this->filter_controls)
        control.reset();
    update_catalog();
}

// Фильтр по всем активным контролам
ProductFilter CatalogBrowser::build_filter() const
{
    ProductFilter filter;
    for (const auto& control : this->filter_controls)
        control.add_condition(filter);
    return filter;
}

// Условие задано: combo не на «Любое» или числовой диапазон выключен из «Любое»
bool FilterControl::is_active() const
{
    if (this->combo)
        return this->combo->currentIndex() > 0;
    if (this->any_box)
        return !this->any_box->isChecked();
    return false;
}

// Сброс контрола к состоянию «Любое» без срабатывания сигналов
void FilterControl::reset()
{
    if (this->combo)
    {
        const QSignalBlocker blocker(this->combo);
        this->combo->setCurrentIndex(0);
    }
    if (this->any_box)
    {
        const QSignalBlocker blocker(this->any_box);
        this->any_box->setChecked(true);
        if (this->min_spin)
            this->min_spin->parentWidget()->setEnabled(false);
        if (this->min_double)
            this->min_double->parentWidget()->setEnabled(false);
    }
}

// Условие контрола в фильтр по типу характеристики (для числовых -- только если не «Любое»)
void FilterControl::add_condition(ProductFilter& filter) const
{
    switch (this->definition.get_type())
    {
    case PropertyType::Text:
        if (this->combo->currentIndex() > 0)
            filter.add_condition(new TextFilterCondition(this->definition,
                                                     to_model(this->combo->currentData().toString())));
        break;
    case PropertyType::Boolean:
    {
        const int value = this->combo->currentData().toInt();
        if (value != 2)
            filter.add_condition(new BooleanFilterCondition(this->definition, value == 1));
        break;
    }
    case PropertyType::Integer:
        if (!this->any_box->isChecked())
            filter.add_condition(new IntegerFilterCondition(this->definition,
                                                       this->min_spin->value(), this->max_spin->value()));
        break;
    case PropertyType::Real:
        if (!this->any_box->isChecked())
            filter.add_condition(new RealFilterCondition(this->definition,
                                                    this->min_double->value(), this->max_double->value()));
        break;
    }
}

enum class CatalogSort
{
    PriceAscending,
    PriceDescending,
    RatingDescending,
    RatingAscending
};

// Поиск и вывод товаров выбранной конечной категории
void CatalogBrowser::update_catalog()
{
    const auto* category = categories->currentItem();
    // Родительская категория только раскрывается в дереве, содержимое не меняем
    if (!category || category->childCount() > 0)
        return;

    const auto id = category->data(0, Qt::UserRole);
    if (!id.isValid())
        return;
    const int category_id = id.toInt();

    // Характеристики категории и фильтры перестраиваются только при смене категории или изменении каталога
    if (this->filters_category != category_id || this->catalog_dirty)
    {
        this->filters_category = category_id;
        this->catalog_dirty = false;
        this->leaf_properties.clear();
        for (const auto& item : this->catalog.get_categories())
        {
            if (item.get_id() == category_id)
            {
                item.collect_properties(this->catalog.get_categories(), this->leaf_properties);
                break;
            }
        }
        rebuild_filters();
    }

    QString category_name = category->text(0);
    QString path;
    for (const auto* item = category; item; item = item->parent())
        path.prepend(QStringLiteral("  /  ") + item->text(0));
    breadcrumb->setText(QObject::tr("Каталог") + path);
    categoryTitle->setText(category_name);
    search->setEnabled(true);
    sort->setEnabled(true);

    bool filters_active = !search->text().isEmpty();
    for (const auto& control : this->filter_controls)
        filters_active = filters_active || control.is_active();
    reset->setEnabled(filters_active);

    for (auto* card : this->cards)
        delete card;
    this->cards.clear();

    const auto found = this->catalog.get_products().find(category_id);
    if (found == this->catalog.get_products().end())
    {
        catalogStatus->setText(QObject::tr("В этой категории пока нет товаров."));
        arrange_cards();
        return;
    }

    // Отбор выполняет модель: активность, фильтр и текстовый поиск -- до вставки в дерево сортировки
    const auto sort_order = static_cast<CatalogSort>(sort->currentData().toInt());
    const QString query = search->text().trimmed();
    const auto text_search = [query](const Product& product)
    {
        if (query.isEmpty())
            return true;
        const QString name = ProductCard::display_text(product.get_name());
        const QString brand = ProductCard::display_text(product.get_brand());
        return name.contains(query, Qt::CaseInsensitive) || brand.contains(query, Qt::CaseInsensitive);
    };
    BinaryTree<FilteredProduct> result([sort_order](const FilteredProduct& a, const FilteredProduct& b)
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
        else
        {
            // Рейтинг: товар без оценок имеет 0
            if (a.get_rating() != b.get_rating())
                return sort_order == CatalogSort::RatingDescending
                    ? a.get_rating() > b.get_rating()
                    : a.get_rating() < b.get_rating();
        }
        return a < b;
    });
    for (const auto& product : found->second.filter(build_filter(), text_search))
        result.add(FilteredProduct(product, rating_of ? rating_of(product.get_id()) : 0.0));

    for (const auto& entry : iterate(result))
    {
        const auto& product = entry.get_product();
        auto* card = new ProductCard(product, this->leaf_properties, scroll->widget());
        if (cart_quantity_of)
            card->quantity_of = [this](const Product& item) { return cart_quantity_of(item.get_id()); };
        if (rating_of)
            card->rating_of = [this](int product_id) { return rating_of(product_id); };
        card->refresh_stepper();
        card->refresh_rating();
        if (on_add_to_cart)
            QObject::connect(card, &ProductCard::add_to_cart, [this](const Product& p) { on_add_to_cart(p); });
        if (on_remove_from_cart)
            QObject::connect(card, &ProductCard::remove_from_cart, [this](const Product& p) { on_remove_from_cart(p); });
        if (on_show_product)
            QObject::connect(card, &ProductCard::details_requested, [this](const Product& p) { on_show_product(p); });
        this->cards.push_back(card);
    }

    catalogStatus->setText(this->cards.empty()
        ? QObject::tr("По заданным условиям ничего не найдено.")
        : QObject::tr("Найдено товаров: %1").arg(this->cards.size()));
    arrange_cards();
}

// Раскладка карточек по числу столбцов для текущей ширины области прокрутки
void CatalogBrowser::arrange_cards()
{
    for (auto* card : this->cards)
        cardGrid->removeWidget(card);

    // Сброс stretch только у существующих столбцов -- иначе создастся лишний
    for (int i = 0; i < this->column_count; i++)
        cardGrid->setColumnStretch(i, 0);
    this->column_count = columns_for_width(scroll->viewport()->width());
    for (int i = 0; i < this->column_count; i++)
        cardGrid->setColumnStretch(i, 1);

    int index = 0;
    for (auto* card : this->cards)
    {
        cardGrid->addWidget(card, index / this->column_count, index % this->column_count);
        index++;
    }
}

// Число столбцов карточек по ширине области прокрутки
static int columns_for_width(int width) { return std::clamp(width / 300, 2, 4); }
