#include "CategoryDialog.h"
#include "ui_CategoryDialog.h"
#include "qt_convert.h"
#include "../model/catalog/Catalog.h"
#include "../model/validation.h"
#include "../errors/InputError.h"
#include <QListWidget>
#include <QPushButton>
#include <algorithm>

CategoryDialog::CategoryDialog(const Catalog& catalog, const Category* category, QWidget* parent)
    : QDialog(parent), catalog(catalog)
{
    ui = new Ui::CategoryDialog;
    ui->setupUi(this);
    ui->dialogTitle->setObjectName("dialogTitle");
    ui->propertiesTitle->setObjectName("sectionTitle");
    ui->okButton->setObjectName("primaryButton");
    ui->cancelButton->setObjectName("secondaryButton");
    ui->addPropertyButton->setObjectName("secondaryButton");
    ui->removePropertyButton->setObjectName("secondaryButton");
    ui->errorLabel->setStyleSheet("color: #c62828;");

    ui->parentCombo->addItem(tr("Корневая"), 0);
    for (const auto& item : this->catalog.get_categories())
    {
        if (category && item.get_id() == category->get_id())
            continue; // категория не может быть родителем самой себя
        ui->parentCombo->addItem(to_qt(item.get_name()), item.get_id());
    }

    ui->propertyTypeCombo->addItem(tr("Текст"), static_cast<int>(PropertyType::Text));
    ui->propertyTypeCombo->addItem(tr("Целое число"), static_cast<int>(PropertyType::Integer));
    ui->propertyTypeCombo->addItem(tr("Дробное число"), static_cast<int>(PropertyType::Real));
    ui->propertyTypeCombo->addItem(tr("Да/Нет"), static_cast<int>(PropertyType::Boolean));

    if (category)
    {
        this->category_id = category->get_id();
        this->properties = category->get_properties();
        ui->nameEdit->setText(to_qt(category->get_name()));
        ui->parentCombo->setCurrentIndex(ui->parentCombo->findData(category->get_parent_id()));
        // При редактировании новой характеристики только необязательные
        ui->propertyRequiredCheck->setEnabled(false);
        ui->propertyRequiredCheck->setChecked(false);
    }
    else
        this->category_id = this->catalog.next_category_id();

    rebuild_properties_list();

    connect(ui->addPropertyButton, &QPushButton::clicked, this, [this]
    {
        try
        {
            const String name = to_model(ui->propertyNameEdit->text().trimmed());
            validation::check_text(name, String("название характеристики"));
            validation::check_int(static_cast<int>(this->properties.size()), 0, MAX_CATEGORY_PROPERTIES - 1,
                                  String("число свойств"));

            // Новый ID выше всех характеристик цепочки: собственных и наследуемых от выбранного родителя
            int max_id = 0;
            for (const auto& property : this->properties)
                max_id = std::max(max_id, property.get_id());
            const int parent_id = ui->parentCombo->currentData().toInt();
            for (const auto& item : this->catalog.get_categories())
            {
                if (item.get_id() != parent_id)
                    continue;

                std::vector<PropertyDefinition> inherited;
                item.collect_properties(this->catalog.get_categories(), inherited);
                for (const auto& property : inherited)
                    max_id = std::max(max_id, property.get_id());
            }

            validation::check_int(max_id, 0, MAX_TEXT_ID - 1, String("идентификатор характеристики"));
            const auto type = static_cast<PropertyType>(ui->propertyTypeCombo->currentData().toInt());
            // Новое свойство существующей категории -- только необязательное
            const bool required = ui->propertyRequiredCheck->isEnabled() && ui->propertyRequiredCheck->isChecked();
            this->properties.emplace_back(max_id + 1, name, type, required);
            ui->propertyNameEdit->clear();
            rebuild_properties_list();
        }
        catch (const InputError& error)
        {
            ui->errorLabel->setText(QStringLiteral("Ошибка %1 (%2): %3.")
                .arg(error.get_code())
                .arg(to_qt(error.get_field()), QString::fromUtf8(error.message())));
        }
    });

    connect(ui->removePropertyButton, &QPushButton::clicked, this, [this]
    {
        const int row = ui->propertiesList->currentRow();
        if (row >= 0 && row < static_cast<int>(this->properties.size()))
        {
            this->properties.erase(this->properties.begin() + row);
            rebuild_properties_list();
        }
    });

    connect(ui->okButton, &QPushButton::clicked, this, [this]
    {
        try
        {
            validation::check_text(to_model(ui->nameEdit->text().trimmed()), String("название категории"),
                                   MAX_CATEGORY_NAME_LENGTH);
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

// Список характеристик категории
void CategoryDialog::rebuild_properties_list()
{
    ui->propertiesList->clear();
    for (const auto& property : this->properties)
    {
        QString type_name;
        switch (property.get_type())
        {
        case PropertyType::Text: type_name = tr("текст"); break;
        case PropertyType::Integer: type_name = tr("целое"); break;
        case PropertyType::Real: type_name = tr("дробное"); break;
        case PropertyType::Boolean: type_name = tr("да/нет"); break;
        }
        ui->propertiesList->addItem(QStringLiteral("%1 (%2%3)")
            .arg(to_qt(property.get_name()), type_name,
                 property.is_required() ? QStringLiteral(", ") + tr("обязательная") : QString()));
    }
}

// Категория из полей формы со списком характеристик
Category CategoryDialog::category() const
{
    Category result(this->category_id, ui->parentCombo->currentData().toInt(),
                    to_model(ui->nameEdit->text().trimmed()));
    for (const auto& property : this->properties)
        result.add_property(property);
    return result;
}

CategoryDialog::~CategoryDialog() { delete ui; }
