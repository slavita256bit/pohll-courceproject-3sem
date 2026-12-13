#pragma once
#include <QDialog>
#include "../model/catalog/Product.h"

class Catalog;

namespace Ui { class ProductDialog; }

// Форма добавления и редактирования товара
class ProductDialog : public QDialog
{
    Q_OBJECT
public:
    // product == nullptr -- создание нового товара, иначе редактирование
    ProductDialog(const Catalog& catalog, const Product* product, QWidget* parent = nullptr);
    ~ProductDialog() override;

    Product product() const;                                 // Товар из полей формы; вызывать после accept

private:
    Ui::ProductDialog* ui = nullptr;
    const Catalog& catalog;
    Product edited;                                          // Копия редактируемого товара; для нового -- пустой (ID 0)

    void fill_categories();
};
