#include "ProductWindow.h"
#include "ui_ProductWindow.h"
#include "ProductCard.h"
#include "qt_convert.h"
#include "../model/catalog/Product.h"
#include "../model/sales/Review.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

ProductWindow::ProductWindow(const Product& product, const std::vector<PropertyDefinition>& properties,
                             double rating, const std::vector<const Review*>& reviews, QWidget* parent)
    : QDialog(parent), product(product), properties(properties)
{
    ui = new Ui::ProductWindow;
    ui->setupUi(this);
    ui->dialogTitle->setObjectName("dialogTitle");
    ui->productPhoto->setObjectName("productPhoto");
    ui->brandLabel->setObjectName("mutedLabel");
    ui->nameLabel->setObjectName("productName");
    ui->ratingLabel->setObjectName("mutedLabel");
    ui->priceLabel->setObjectName("productPrice");
    ui->descriptionLabel->setObjectName("description");
    ui->reviewsTitle->setObjectName("sectionTitle");
    ui->reviewFormTitle->setObjectName("sectionTitle");
    ui->noReviewsLabel->setObjectName("mutedLabel");
    ui->closeButton->setObjectName("secondaryButton");
    ui->addToCartButton->setObjectName("primaryButton");
    ui->minusButton->setObjectName("stepperButton");
    ui->plusButton->setObjectName("stepperButton");
    ui->qtyLabel->setObjectName("qtyLabel");
    ui->submitReviewButton->setObjectName("secondaryButton");
    ui->errorLabel->setStyleSheet("color: #c62828;");

    fill_content(rating);
    rebuild_reviews(reviews);

    connect(ui->closeButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->addToCartButton, &QPushButton::clicked, this, [this] { emit add_to_cart(this->product); });
    connect(ui->plusButton, &QPushButton::clicked, this, [this] { emit add_to_cart(this->product); });
    connect(ui->minusButton, &QPushButton::clicked, this, [this] { emit remove_from_cart(this->product); });
    connect(ui->submitReviewButton, &QPushButton::clicked, this, [this]
    {
        emit review_submitted(this->product.get_id(), ui->ratingSpin->value(),
                              ui->reviewTextEdit->toPlainText().trimmed());
        ui->errorLabel->clear();
    });
}

// Заполнение полей карточки
void ProductWindow::fill_content(double rating)
{
    setWindowTitle(ProductCard::display_text(this->product.get_name()));

    const auto photo = ProductCard::load_photo(this->product, QSize(480, 220));
    if (photo.isNull())
    {
        ui->productPhoto->clear();
        ui->productPhoto->setText(tr("Нет фотографии"));
    }
    else
        ui->productPhoto->setPixmap(photo);

    ui->brandLabel->setText(ProductCard::display_text(this->product.get_brand()));
    ui->nameLabel->setText(ProductCard::display_text(this->product.get_name()));
    ui->priceLabel->setText(format_price(this->product.get_price()));

    const QString stock = this->product.get_quantity() > 0
        ? tr("В наличии · %1 шт.").arg(this->product.get_quantity())
        : tr("Нет в наличии");
    ui->stockLabel->setObjectName(this->product.get_quantity() > 0 ? "stockLabel" : "mutedLabel");
    ui->stockLabel->setText(stock);

    ui->propertiesLabel->setText(ProductCard::format_properties(this->product, this->properties));
    ui->propertiesLabel->setWordWrap(true);
    ui->metadataLabel->setText(tr("Код товара: %1\nКод категории: %2\nСтатус: %3\nПуть к изображению: %4")
        .arg(this->product.get_id())
        .arg(this->product.get_category_id())
        .arg(this->product.is_active() ? tr("активен") : tr("неактивен"))
        .arg(ProductCard::display_text(this->product.get_image_path())));

    ui->descriptionLabel->setText(ProductCard::display_text(this->product.get_description()));

    ui->ratingLabel->setText(rating > 0
        ? tr("Средняя оценка: %1 / 5").arg(rating, 0, 'f', 1)
        : tr("Нет оценок"));
    ui->reviewsTitle->setText(rating > 0
        ? tr("Отзывы (средняя оценка %1 / 5)").arg(rating, 0, 'f', 1)
        : tr("Отзывы"));
}

// Обновление степпера по количеству в корзине
void ProductWindow::set_cart_quantity(int quantity)
{
    const bool in_cart = quantity > 0;
    ui->addToCartButton->setVisible(!in_cart);
    ui->stepper->setVisible(in_cart);
    ui->qtyLabel->setText(QString::number(quantity));
    ui->plusButton->setEnabled(quantity < this->product.get_quantity());
    ui->minusButton->setEnabled(quantity > 0);
}

// Отзыв разрешён только на заказанный товар: форма скрывается с поясняющей надписью
void ProductWindow::set_review_allowed(bool allowed)
{
    ui->reviewFormTitle->setVisible(allowed);
    ui->reviewRatingLabel->setVisible(allowed);
    ui->ratingSpin->setVisible(allowed);
    ui->reviewTextEdit->setVisible(allowed);
    ui->submitReviewButton->setVisible(allowed);
    ui->errorLabel->setText(allowed ? QString() : tr("Отзыв можно оставить после заказа этого товара."));
}

// Обновление списка отзывов и средней оценки
void ProductWindow::refresh_reviews(double rating, const std::vector<const Review*>& reviews)
{
    fill_content(rating);
    rebuild_reviews(reviews);
}

// Перестроение списка отзывов
void ProductWindow::rebuild_reviews(const std::vector<const Review*>& reviews)
{
    auto* layout = ui->reviewsLayout;
    while (layout->count() > 2) // noReviewsLabel и спейсер
    {
        auto* item = layout->takeAt(1);
        if (item->widget())
            delete item->widget();
        delete item;
    }

    ui->noReviewsLabel->setVisible(reviews.empty());
    for (const auto* review : reviews)
    {
        auto* card = new QFrame;
        card->setObjectName("cartItem");
        auto* card_layout = new QVBoxLayout(card);
        card_layout->setContentsMargins(12, 8, 12, 8);
        card_layout->setSpacing(4);
        auto* head = new QLabel(tr("Оценка: %1 / 5").arg(review->get_rating()));
        head->setObjectName("productName");
        card_layout->addWidget(head);
        if (review->get_text().get_length() > 0)
            card_layout->addWidget(new QLabel(to_qt(review->get_text())));
        if (review->has_reply())
        {
            auto* reply = new QLabel(tr("Ответ продавца: %1").arg(to_qt(review->get_reply())));
            reply->setObjectName("mutedLabel");
            reply->setWordWrap(true);
            card_layout->addWidget(reply);
        }
        layout->insertWidget(layout->count() - 1, card);
    }
}

ProductWindow::~ProductWindow() { delete ui; }
