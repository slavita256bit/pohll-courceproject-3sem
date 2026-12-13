/********************************************************************************
** Form generated from reading UI file 'ProductCard.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PRODUCTCARD_H
#define UI_PRODUCTCARD_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ProductCard
{
public:
    QVBoxLayout *cardLayout;
    QLabel *productPhoto;
    QLabel *brandLabel;
    QLabel *nameLabel;
    QLabel *priceLabel;
    QLabel *ratingLabel;
    QLabel *stockLabel;
    QLabel *descriptionLabel;
    QLabel *propertiesLabel;
    QSpacerItem *cardSpacer;
    QHBoxLayout *cardButtons;
    QPushButton *addToCartButton;
    QWidget *stepper;
    QHBoxLayout *stepperLayout;
    QPushButton *minusButton;
    QLabel *qtyLabel;
    QPushButton *plusButton;
    QPushButton *detailsButton;

    void setupUi(QFrame *ProductCard)
    {
        if (ProductCard->objectName().isEmpty())
            ProductCard->setObjectName("ProductCard");
        cardLayout = new QVBoxLayout(ProductCard);
        cardLayout->setSpacing(6);
        cardLayout->setObjectName("cardLayout");
        cardLayout->setContentsMargins(12, 12, 12, 12);
        productPhoto = new QLabel(ProductCard);
        productPhoto->setObjectName("productPhoto");
        productPhoto->setAlignment(Qt::AlignCenter);

        cardLayout->addWidget(productPhoto);

        brandLabel = new QLabel(ProductCard);
        brandLabel->setObjectName("brandLabel");
        brandLabel->setWordWrap(true);

        cardLayout->addWidget(brandLabel);

        nameLabel = new QLabel(ProductCard);
        nameLabel->setObjectName("nameLabel");
        nameLabel->setWordWrap(true);

        cardLayout->addWidget(nameLabel);

        priceLabel = new QLabel(ProductCard);
        priceLabel->setObjectName("priceLabel");
        priceLabel->setWordWrap(true);

        cardLayout->addWidget(priceLabel);

        ratingLabel = new QLabel(ProductCard);
        ratingLabel->setObjectName("ratingLabel");
        ratingLabel->setWordWrap(true);

        cardLayout->addWidget(ratingLabel);

        stockLabel = new QLabel(ProductCard);
        stockLabel->setObjectName("stockLabel");
        stockLabel->setWordWrap(true);

        cardLayout->addWidget(stockLabel);

        descriptionLabel = new QLabel(ProductCard);
        descriptionLabel->setObjectName("descriptionLabel");
        descriptionLabel->setWordWrap(true);

        cardLayout->addWidget(descriptionLabel);

        propertiesLabel = new QLabel(ProductCard);
        propertiesLabel->setObjectName("propertiesLabel");
        propertiesLabel->setWordWrap(true);

        cardLayout->addWidget(propertiesLabel);

        cardSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        cardLayout->addItem(cardSpacer);

        cardButtons = new QHBoxLayout();
        cardButtons->setSpacing(8);
        cardButtons->setObjectName("cardButtons");
        addToCartButton = new QPushButton(ProductCard);
        addToCartButton->setObjectName("addToCartButton");

        cardButtons->addWidget(addToCartButton);

        stepper = new QWidget(ProductCard);
        stepper->setObjectName("stepper");
        stepper->setVisible(false);
        stepperLayout = new QHBoxLayout(stepper);
        stepperLayout->setSpacing(4);
        stepperLayout->setObjectName("stepperLayout");
        stepperLayout->setContentsMargins(0, 0, 0, 0);
        minusButton = new QPushButton(stepper);
        minusButton->setObjectName("minusButton");

        stepperLayout->addWidget(minusButton);

        qtyLabel = new QLabel(stepper);
        qtyLabel->setObjectName("qtyLabel");
        qtyLabel->setAlignment(Qt::AlignCenter);

        stepperLayout->addWidget(qtyLabel);

        plusButton = new QPushButton(stepper);
        plusButton->setObjectName("plusButton");

        stepperLayout->addWidget(plusButton);


        cardButtons->addWidget(stepper);

        detailsButton = new QPushButton(ProductCard);
        detailsButton->setObjectName("detailsButton");

        cardButtons->addWidget(detailsButton);


        cardLayout->addLayout(cardButtons);


        retranslateUi(ProductCard);

        QMetaObject::connectSlotsByName(ProductCard);
    } // setupUi

    void retranslateUi(QFrame *ProductCard)
    {
        productPhoto->setText(QCoreApplication::translate("ProductCard", "\320\235\320\265\321\202 \321\204\320\276\321\202\320\276\320\263\321\200\320\260\321\204\320\270\320\270", nullptr));
        brandLabel->setText(QString());
        nameLabel->setText(QString());
        priceLabel->setText(QString());
        ratingLabel->setText(QString());
        stockLabel->setText(QString());
        descriptionLabel->setText(QString());
        propertiesLabel->setText(QString());
        addToCartButton->setText(QCoreApplication::translate("ProductCard", "\320\222 \320\272\320\276\321\200\320\267\320\270\320\275\321\203", nullptr));
        minusButton->setText(QCoreApplication::translate("ProductCard", "-", nullptr));
        qtyLabel->setText(QCoreApplication::translate("ProductCard", "0", nullptr));
        plusButton->setText(QCoreApplication::translate("ProductCard", "+", nullptr));
        detailsButton->setText(QCoreApplication::translate("ProductCard", "\320\237\320\276\320\264\321\200\320\276\320\261\320\275\320\265\320\265", nullptr));
        (void)ProductCard;
    } // retranslateUi

};

namespace Ui {
    class ProductCard: public Ui_ProductCard {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PRODUCTCARD_H
