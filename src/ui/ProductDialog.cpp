#include "ProductDialog.h"
#include "ui_ProductDialog.h"
#include "qt_convert.h"
#include "../model/catalog/Catalog.h"
#include "../model/validation.h"
#include "../errors/InputError.h"
#include <QPushButton>

ProductDialog::ProductDialog(const Catalog& catalog, const Product* product, QWidget* parent)
    : QDialog(parent), catalog(catalog)
{
    ui = new Ui::ProductDialog;
    ui->setupUi(this);
    ui->dialogTitle->setObjectName("dialogTitle");
    ui->okButton->setObjectName("primaryButton");
    ui->cancelButton->setObjectName("secondaryButton");
    ui->errorLabel->setStyleSheet("color: #c62828;");

    fill_categories();

    if (product)
    {
        // Редактирование: работаем с копией товара, форма меняет только свои поля;
        // image_path, активность и остальные характеристики сохраняются
        this->edited = *product;
        // Товар не перемещается в другую категорию
        ui->categoryCombo->setCurrentIndex(ui->categoryCombo->findData(product->get_category_id()));
        ui->categoryCombo->setEnabled(false);
        ui->nameEdit->setText(to_qt(product->get_name()));
        ui->brandEdit->setText(to_qt(product->get_brand()));
        ui->priceSpin->setValue(product->get_price() / 100.0);
        ui->quantitySpin->setValue(product->get_quantity());
        ui->descriptionEdit->setPlainText(to_qt(product->get_description()));
        if (const auto* warranty = product->get_property_value(1);
            warranty && warranty->get_type() == PropertyType::Integer)
            ui->warrantySpin->setValue(static_cast<const IntegerPropertyValue&>(*warranty).get_value());
    }
    // Для нового товара ID 0: его назначает модель после загрузки данных под блокировкой

    connect(ui->okButton, &QPushButton::clicked, this, [this]
    {
        try
        {
            validation::check_text(to_model(ui->nameEdit->text().trimmed()), String("название"));
            validation::check_brand(to_model(ui->brandEdit->text().trimmed()));
            validation::check_text(to_model(ui->descriptionEdit->toPlainText().trimmed()), String("описание"));
            validation::check_price(static_cast<int>(ui->priceSpin->value() * 100 + 0.5));
            validation::check_quantity(ui->quantitySpin->value());
            validation::check_int(ui->warrantySpin->value(), 0, 120, String("гарантия"));
            accept();
        }
        catch (const InputError& error)
        {
            ui->errorLabel->setText(QStringLiteral("Ошибка %1 (%2): %3.")
                .arg(error.get_code())
                .arg(to_qt(error.get_field()), QString::fromUtf8(error.message())));
        }
    });
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

// Конечные категории для выбора
void ProductDialog::fill_categories()
{
    for (const auto& category : this->catalog.get_categories())
    {
        const bool leaf = std::none_of(this->catalog.get_categories().begin(), this->catalog.get_categories().end(),
            [&category](const Category& item) { return item.get_parent_id() == category.get_id(); });
        if (leaf)
            ui->categoryCombo->addItem(to_qt(category.get_name()), category.get_id());
    }
}

// Товар из полей формы: копия существующего с изменёнными полями формы;
// для нового товара ID остаётся 0 -- его назначает модель при добавлении
Product ProductDialog::product() const
{
    const int category_id = ui->categoryCombo->currentData().toInt();
    Product product = this->edited;
    product.set_category_id(category_id);
    product.set_name(to_model(ui->nameEdit->text().trimmed()));
    product.set_description(to_model(ui->descriptionEdit->toPlainText().trimmed()));
    product.set_price(static_cast<int>(ui->priceSpin->value() * 100 + 0.5));
    product.set_quantity(ui->quantitySpin->value());
    product.set_brand(to_model(ui->brandEdit->text().trimmed()));

    // Гарантия -- редактируемая характеристика категории (ID 1)
    for (const auto& category : this->catalog.get_categories())
    {
        if (category.get_id() != category_id)
            continue;

        std::vector<PropertyDefinition> properties;
        category.collect_properties(this->catalog.get_categories(), properties);
        for (const auto& definition : properties)
        {
            if (definition.get_id() == 1 && definition.get_type() == PropertyType::Integer)
                product.set_property_value(definition, IntegerPropertyValue(ui->warrantySpin->value()));
        }
        break;
    }

    return product;
}

ProductDialog::~ProductDialog() { delete ui; }
