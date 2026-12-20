#include "ProductCard.h"

#include "ui_ProductCard.h"
#include "qt_convert.h"
#include "../model/catalog/Product.h"
#include <QCoreApplication>
#include <QDir>
#include <QImageReader>
#include <QLabel>
#include <QPushButton>
#include <QStringList>

// Путь к изображению считается от каталога программы
QPixmap ProductCard::load_photo(const Product& product, const QSize& bounds)
{
    QString path = to_qt(product.get_image_path());
    if (path.isEmpty())
        return {};

    QImageReader reader(QDir(QCoreApplication::applicationDirPath()).filePath(path));
    reader.setAutoTransform(true);
    QSize size = reader.size();
    if (size.isValid())
        reader.setScaledSize(size.scaled(bounds, Qt::KeepAspectRatio));

    const auto image = reader.read();
    if (image.isNull())
        return {};

    return QPixmap::fromImage(image).scaled(bounds, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

ProductCard::ProductCard(const Product& product, const std::vector<PropertyDefinition>& properties, QWidget* parent)
    : QFrame(parent), product(product)
{
    ui = new Ui::ProductCard;
    ui->setupUi(this);
    setObjectName("productCard");
    ui->minusButton->setObjectName("stepperButton");
    ui->plusButton->setObjectName("stepperButton");
    ui->qtyLabel->setObjectName("qtyLabel");
    fill_content(properties);
    connect(ui->addToCartButton, &QPushButton::clicked, this, [this] { emit add_to_cart(this->product); });
    connect(ui->plusButton, &QPushButton::clicked, this, [this] { emit add_to_cart(this->product); });
    connect(ui->minusButton, &QPushButton::clicked, this, [this] { emit remove_from_cart(this->product); });
    connect(ui->detailsButton, &QPushButton::clicked, this, [this] { emit details_requested(this->product); });
    refresh_stepper();
    refresh_rating();
}

// Средняя оценка товара из отзывов
void ProductCard::refresh_rating()
{
    const double rating = this->rating_of ? this->rating_of(this->product.get_id()) : 0.0;
    ui->ratingLabel->setText(rating > 0
        ? tr("Оценка: %1 / 5").arg(rating, 0, 'f', 1)
        : tr("Нет оценок"));
}

// Кнопка «В корзину» превращается в степпер с количеством, когда товар в корзине
void ProductCard::refresh_stepper()
{
    const int quantity = this->quantity_of ? this->quantity_of(this->product) : 0;
    const bool in_cart = quantity > 0;
    ui->addToCartButton->setVisible(!in_cart);
    ui->stepper->setVisible(in_cart);
    ui->qtyLabel->setText(QString::number(quantity));
    ui->plusButton->setEnabled(quantity < this->product.get_quantity());
    ui->minusButton->setEnabled(quantity > 0);
}

// Заполнение карточки данными товара
void ProductCard::fill_content(const std::vector<PropertyDefinition>& properties)
{
    ui->productPhoto->setFixedHeight(172 + 16);
    const auto photo = load_photo(this->product, QSize(218, 172));
    if (photo.isNull())
        ui->productPhoto->setText(tr("Нет фотографии"));
    else
    {
        ui->productPhoto->setPixmap(photo);
        ui->productPhoto->setAccessibleName(tr("Фото товара %1")
                                            .arg(display_text(this->product.get_name())));
    }

    ui->brandLabel->setObjectName("mutedLabel");
    ui->brandLabel->setText(display_text(this->product.get_brand()));
    ui->nameLabel->setObjectName("productName");
    ui->nameLabel->setText(display_text(this->product.get_name()));
    ui->priceLabel->setObjectName("productPrice");
    ui->priceLabel->setText(format_price(this->product.get_price()));

    const QString stock = this->product.get_quantity() > 0
        ? tr("В наличии · %1 шт.").arg(this->product.get_quantity())
        : tr("Нет в наличии");
    ui->stockLabel->setObjectName(this->product.get_quantity() > 0 ? "stockLabel" : "mutedLabel");
    ui->stockLabel->setText(stock);

    ui->descriptionLabel->setText(display_text(this->product.get_description()));
    ui->propertiesLabel->setText(format_properties(this->product, properties));

    ui->detailsButton->setObjectName("detailsButton");
    ui->detailsButton->setAccessibleName(tr("Подробнее о товаре %1").arg(display_text(this->product.get_name())));
}

// Характеристики товара с учётом определений его категории
QString ProductCard::format_properties(const Product& product, const std::vector<PropertyDefinition>& properties)
{
    QStringList lines;
    for (const auto& property : properties)
    {
        const auto* value = product.get_property_value(property.get_id());
        QString text = tr("не указано");
        if (value)
        {
            switch (value->get_type())
            {
            case PropertyType::Text:
                text = to_qt(static_cast<const TextPropertyValue&>(*value).get_value());
                break;
            case PropertyType::Integer:
                text = QString::number(static_cast<const IntegerPropertyValue&>(*value).get_value());
                break;
            case PropertyType::Real:
                text = QString::number(static_cast<const RealPropertyValue&>(*value).get_value());
                break;
            case PropertyType::Boolean:
                text = static_cast<const BooleanPropertyValue&>(*value).get_value() ? tr("Да") : tr("Нет");
                break;
            }
        }
        lines.append(to_qt(property.get_name()) + QStringLiteral(": ") + text);
    }
    return lines.join(QLatin1Char('\n'));
}

// Преобразование строки модели для вывода в Qt
QString ProductCard::display_text(const String& text) { return to_qt(text); }

const Product& ProductCard::get_product() const { return product; }
ProductCard::~ProductCard() { delete ui; }
