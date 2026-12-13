#pragma once
#include <QDialog>
#include "../model/catalog/Category.h"

class Catalog;

namespace Ui { class CategoryDialog; }

// Форма добавления и редактирования категории и её характеристик
class CategoryDialog : public QDialog
{
    Q_OBJECT
public:
    // category == nullptr -- создание новой категории, иначе редактирование
    CategoryDialog(const Catalog& catalog, const Category* category, QWidget* parent = nullptr);
    ~CategoryDialog() override;

    Category category() const;                               // Категория из полей формы; вызывать после accept

private:
    Ui::CategoryDialog* ui = nullptr;
    const Catalog& catalog;
    int category_id = 0;
    std::vector<PropertyDefinition> properties;              // Характеристики в списке

    void rebuild_properties_list();                          // Перестроение списка характеристик
};
