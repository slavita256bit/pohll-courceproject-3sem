#include "Catalog.h"
#include "../validation.h"
#include "../../errors/ContainerError.h"
#include "../../errors/ErrorFile.h"
#include "../../errors/InputError.h"
#include "../../storage/BinaryFile.h"
#include "../../storage/TextFile.h"
#include "../../storage/input.h"
#include <algorithm>
#include <filesystem>
#include <set>

// Проверка цепочки родителей с учётом редактируемой категории
static bool has_category_cycle(const Category& category, const std::vector<Category>& categories)
{
    std::set<int> visited{category.get_id()};
    int parent_id = category.get_parent_id();
    while (parent_id != 0)
    {
        if (!visited.insert(parent_id).second)
            return true;

        const auto parent = std::ranges::find_if(categories,
            [parent_id](const Category& item) { return item.get_id() == parent_id; });
        if (parent == categories.end())
            return false;

        parent_id = parent->get_parent_id();
    }

    return false;
}

// Проверка полей категории и ее собственных характеристик
static void validate_category_fields(const Category& category)
{
    validation::check_int(category.get_id(), 1, MAX_TEXT_ID, String("идентификатор категории"));
    validation::check_int(category.get_parent_id(), 0, MAX_TEXT_ID, String("родительская категория"));
    validation::check_text(category.get_name(), String("название категории"), MAX_CATEGORY_NAME_LENGTH);
    validation::check_int(static_cast<int>(category.get_properties().size()), 0, MAX_CATEGORY_PROPERTIES,
                          String("число свойств"));
    std::set<int> property_ids;
    for (const auto& property : category.get_properties())
    {
        validation::check_int(property.get_id(), 1, MAX_TEXT_ID, String("идентификатор характеристики"));
        if (!property_ids.insert(property.get_id()).second)
            throw InputError(ErrorCode::ValueOutOfRange, "Повторяющийся идентификатор характеристики", property.get_name());
        validation::check_text(property.get_name(), String("название характеристики"), PROPERTY_NAME_SLOT_WIDTH);
        validation::check_int(static_cast<int>(property.get_type()), 0, static_cast<int>(PropertyType::Boolean),
                              String("тип характеристики"));
    }
}

// Поиск товара по ID во всех категориях
const Product* Catalog::find_product(int product_id) const
{
    for (const auto& [category_id, category_products] : products)
    {
        if (const Product* product = category_products.find_product(product_id))
            return product;
    }

    return nullptr;
}

// Поиск товара по ID во всех категориях (изменяемый)
Product* Catalog::find_product(int product_id)
{
    for (auto& [category_id, category_products] : products)
    {
        if (const Product* product = category_products.find_product(product_id))
            return const_cast<Product*>(product);
    }

    return nullptr;
}

// Свободный идентификатор товара
int Catalog::next_product_id() const
{
    int max_id = 0;
    for (const auto& [category_id, category_products] : products)
    {
        for (const auto* product : category_products.get_all_products())
            max_id = std::max(max_id, product->get_id());
    }

    validation::check_int(max_id, 0, MAX_TEXT_ID - 1, String("идентификатор товара"));
    return max_id + 1;
}

// Свободный идентификатор категории
int Catalog::next_category_id() const
{
    int max_id = 0;
    for (const auto& category : categories)
        max_id = std::max(max_id, category.get_id());

    validation::check_int(max_id, 0, MAX_TEXT_ID - 1, String("идентификатор категории"));
    return max_id + 1;
}

// Запись правки в общую историю изменений
void Catalog::push_undo(Change* change)
{
    if (history)
        history->push(change);
    else
        delete change;
}

// Проверка категории: имя, ID, родитель, запрет подкатегории над товарами
void Catalog::validate_category(const Category& category, bool is_new) const
{
    validate_category_fields(category);

    if (is_new && std::ranges::any_of(categories,
            [&category](const Category& item) { return item.get_id() == category.get_id(); }))
        throw InputError(ErrorCode::ValueOutOfRange, "Идентификатор категории уже занят", "категория");

    if (category.get_parent_id() != 0
        && std::ranges::none_of(categories,
            [&category](const Category& item) { return item.get_id() == category.get_parent_id(); }))
        throw InputError(ErrorCode::ValueOutOfRange, "Несуществующая родительская категория", "категория");

    if (has_category_cycle(category, categories))
        throw InputError(ErrorCode::ValueOutOfRange, "Цикл в иерархии категорий", "категория");

    // Подкатегорию нельзя добавить, если в родительской категории есть товары
    if (const auto it = products.find(category.get_parent_id()); it != products.end()
        && !it->second.get_all_products().empty())
        throw InputError(ErrorCode::ValueOutOfRange, "В родительской категории уже есть товары", "категория");
}

// Добавление категории
void Catalog::add_category(const Category& category)
{
    validate_category(category, true);
    categories.push_back(category);
}

// Изменение категории
void Catalog::edit_category(const Category& category)
{
    const auto it = std::ranges::find_if(categories,
        [&category](const Category& item) { return item.get_id() == category.get_id(); });
    if (it == categories.end())
        throw ContainerError(ErrorCode::ObjectNotFound, "Категория не найдена", category.get_id());

    validate_category(category, false);
    *it = category;
}

// Добавление товара с возможностью отмены; дубликат ID отклоняется во всех категориях
void Catalog::add_product(const Product& product)
{
    validation::check_int(product.get_id(), 1, MAX_TEXT_ID, String("идентификатор товара"));
    validation::check_int(product.get_category_id(), 1, MAX_TEXT_ID, String("идентификатор категории"));
    if (find_product(product.get_id()))
        throw InputError(ErrorCode::ValueOutOfRange, "Идентификатор товара уже занят", "товар");

    products_of(product.get_category_id()).add(product);
    push_undo(new RecordChange<Product>(product, Product(), false, product.get_category_id()));
}

// Изменение товара: прежняя запись сохраняется для отмены
void Catalog::edit_product(const Product& product)
{
    validation::check_int(product.get_id(), 1, MAX_TEXT_ID, String("идентификатор товара"));
    validation::check_int(product.get_category_id(), 1, MAX_TEXT_ID, String("идентификатор категории"));
    auto it = products.find(product.get_category_id());
    if (it == products.end())
        throw ContainerError(ErrorCode::ObjectNotFound, "Категория не найдена", product.get_category_id());

    const Product* old = it->second.find_product(product.get_id());
    if (!old)
        throw ContainerError(ErrorCode::ObjectNotFound, "Товар не найден", product.get_id());

    Product previous = *old;
    it->second.remove_product(product.get_id());
    it->second.add(product);
    push_undo(new RecordChange<Product>(product, std::move(previous), true, product.get_category_id()));
}

// Удаление товара: запись остаётся неактивной для истории заказов
void Catalog::delete_product(int product_id)
{
    for (auto& [category_id, category_products] : products)
    {
        const Product* found = category_products.find_product(product_id);
        if (!found)
            continue;

        Product previous = *found;
        Product removed = previous;
        removed.set_active(false);
        category_products.remove_product(product_id);
        category_products.add(removed);
        push_undo(new RecordChange<Product>(removed, std::move(previous), true, category_id));
        return;
    }

    throw ContainerError(ErrorCode::ObjectNotFound, "Товар не найден", product_id);
}

// Остаток товара без записи в историю (для восстановления при отмене)
void Catalog::set_product_quantity(int product_id, int quantity)
{
    if (Product* product = find_product(product_id))
        product->set_quantity(quantity);
}

// Загрузка каталога: чтение во временные данные, проверка ссылок, затем замена состояния
void Catalog::load(const String& directory)
{
    std::vector<Category> loaded_categories;
    std::map<int, CategoryProducts> loaded_products;
    try
    {
        TextFile<Category> categories_file(directory + "/categories.txt");
        loaded_categories = categories_file.load();

        // Проверка ID и ссылок на родителя до принятия данных
        for (const auto& category : loaded_categories)
        {
            validate_category_fields(category);
            if (std::ranges::any_of(loaded_categories,
                    [&category](const Category& item)
                    {
                        return &item != &category && item.get_id() == category.get_id();
                    }))
                throw ErrorFile(ErrorCode::FileRead, "Повторяющийся идентификатор категории");
            if (category.get_parent_id() != 0
                && std::ranges::none_of(loaded_categories,
                    [&category](const Category& item) { return item.get_id() == category.get_parent_id(); }))
                throw ErrorFile(ErrorCode::FileRead, "Несуществующая родительская категория");
            if (has_category_cycle(category, loaded_categories))
                throw ErrorFile(ErrorCode::FileRead, "Цикл в иерархии категорий");
        }

        // Товары хранятся в отдельных файлах конечных категорий; ID уникальны по всему каталогу
        std::set<int> product_ids;
        for (const auto& category : loaded_categories)
        {
            const bool has_children = std::ranges::any_of(loaded_categories,
                [&category](const Category& item) { return item.get_parent_id() == category.get_id(); });
            if (has_children)
                continue;

            const String file_path = directory + "/products/" + String(std::to_string(category.get_id()).c_str()) + ".bin";
            const std::filesystem::path path(file_path.begin(), file_path.end());
            std::error_code error;
            const bool exists = std::filesystem::exists(path, error);
            if (error)
                throw ErrorFile(ErrorCode::FileRead, "Не удалось проверить файл категории");
            if (!exists)
                continue;

            BinaryFile<Product> products_file(file_path);
            for (const auto& product : products_file.load())
            {
                if (product.get_category_id() != category.get_id())
                    throw ErrorFile(ErrorCode::FileRead, "Товар находится в файле другой категории");
                if (!product_ids.insert(product.get_id()).second)
                    throw ErrorFile(ErrorCode::FileRead, "Повторяющийся идентификатор товара");
                loaded_products[category.get_id()].add(product);
            }
        }
    }
    catch (const InputError&)
    {
        throw ErrorFile(ErrorCode::FileRead, "В файле недопустимое поле объекта");
    }

    categories = std::move(loaded_categories);
    products = std::move(loaded_products);
}

// Сохранение каталога: categories.txt и products/<id>.bin для каждой конечной категории
void Catalog::save(const String& directory) const
{
    File::create_directories(directory);
    File::create_directories(directory + "/products");

    TextFile<Category>(directory + "/categories.txt").save(categories);
    for (const auto& [category_id, category_products] : products)
    {
        std::vector<Product> records;
        for (const auto* product : category_products.get_all_products())
            records.push_back(*product);

        const String file_path = directory + "/products/" + String(std::to_string(category_id).c_str()) + ".bin";
        BinaryFile<Product>(file_path).save(records);
    }
}

void Catalog::set_history(History* stack) { this->history = stack; }
const std::vector<Category>& Catalog::get_categories() const { return categories; }
std::vector<Category>& Catalog::get_categories() { return categories; }
const std::map<int, CategoryProducts>& Catalog::get_products() const { return products; }
std::map<int, CategoryProducts>& Catalog::get_products() { return products; }
CategoryProducts& Catalog::products_of(int category_id) { return products[category_id]; }
