/********************************************************************************
** Form generated from reading UI file 'ProductWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PRODUCTWINDOW_H
#define UI_PRODUCTWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ProductWindow
{
public:
    QVBoxLayout *windowLayout;
    QHBoxLayout *headerLayout;
    QLabel *dialogTitle;
    QSpacerItem *headerSpacer;
    QPushButton *closeButton;
    QLabel *productPhoto;
    QLabel *brandLabel;
    QLabel *nameLabel;
    QLabel *ratingLabel;
    QLabel *priceLabel;
    QLabel *stockLabel;
    QLabel *propertiesLabel;
    QLabel *metadataLabel;
    QLabel *descriptionLabel;
    QHBoxLayout *cartLayout;
    QPushButton *addToCartButton;
    QWidget *stepper;
    QHBoxLayout *stepperLayout;
    QPushButton *minusButton;
    QLabel *qtyLabel;
    QPushButton *plusButton;
    QSpacerItem *cartSpacer;
    QLabel *reviewsTitle;
    QScrollArea *reviewsScroll;
    QWidget *reviewsArea;
    QVBoxLayout *reviewsLayout;
    QLabel *noReviewsLabel;
    QSpacerItem *reviewsSpacer;
    QLabel *reviewFormTitle;
    QHBoxLayout *reviewFormLayout;
    QLabel *reviewRatingLabel;
    QSpinBox *ratingSpin;
    QPlainTextEdit *reviewTextEdit;
    QPushButton *submitReviewButton;
    QLabel *errorLabel;

    void setupUi(QDialog *ProductWindow)
    {
        if (ProductWindow->objectName().isEmpty())
            ProductWindow->setObjectName("ProductWindow");
        ProductWindow->resize(560, 680);
        windowLayout = new QVBoxLayout(ProductWindow);
        windowLayout->setSpacing(10);
        windowLayout->setObjectName("windowLayout");
        windowLayout->setContentsMargins(20, 16, 20, 16);
        headerLayout = new QHBoxLayout();
        headerLayout->setObjectName("headerLayout");
        dialogTitle = new QLabel(ProductWindow);
        dialogTitle->setObjectName("dialogTitle");

        headerLayout->addWidget(dialogTitle);

        headerSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout->addItem(headerSpacer);

        closeButton = new QPushButton(ProductWindow);
        closeButton->setObjectName("closeButton");

        headerLayout->addWidget(closeButton);


        windowLayout->addLayout(headerLayout);

        productPhoto = new QLabel(ProductWindow);
        productPhoto->setObjectName("productPhoto");
        productPhoto->setMinimumSize(QSize(0, 220));
        productPhoto->setAlignment(Qt::AlignCenter);

        windowLayout->addWidget(productPhoto);

        brandLabel = new QLabel(ProductWindow);
        brandLabel->setObjectName("brandLabel");

        windowLayout->addWidget(brandLabel);

        nameLabel = new QLabel(ProductWindow);
        nameLabel->setObjectName("nameLabel");
        nameLabel->setWordWrap(true);

        windowLayout->addWidget(nameLabel);

        ratingLabel = new QLabel(ProductWindow);
        ratingLabel->setObjectName("ratingLabel");

        windowLayout->addWidget(ratingLabel);

        priceLabel = new QLabel(ProductWindow);
        priceLabel->setObjectName("priceLabel");

        windowLayout->addWidget(priceLabel);

        stockLabel = new QLabel(ProductWindow);
        stockLabel->setObjectName("stockLabel");

        windowLayout->addWidget(stockLabel);

        propertiesLabel = new QLabel(ProductWindow);
        propertiesLabel->setObjectName("propertiesLabel");

        windowLayout->addWidget(propertiesLabel);

        metadataLabel = new QLabel(ProductWindow);
        metadataLabel->setObjectName("metadataLabel");
        metadataLabel->setWordWrap(true);

        windowLayout->addWidget(metadataLabel);

        descriptionLabel = new QLabel(ProductWindow);
        descriptionLabel->setObjectName("descriptionLabel");
        descriptionLabel->setWordWrap(true);

        windowLayout->addWidget(descriptionLabel);

        cartLayout = new QHBoxLayout();
        cartLayout->setObjectName("cartLayout");
        addToCartButton = new QPushButton(ProductWindow);
        addToCartButton->setObjectName("addToCartButton");

        cartLayout->addWidget(addToCartButton);

        stepper = new QWidget(ProductWindow);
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


        cartLayout->addWidget(stepper);

        cartSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        cartLayout->addItem(cartSpacer);


        windowLayout->addLayout(cartLayout);

        reviewsTitle = new QLabel(ProductWindow);
        reviewsTitle->setObjectName("reviewsTitle");

        windowLayout->addWidget(reviewsTitle);

        reviewsScroll = new QScrollArea(ProductWindow);
        reviewsScroll->setObjectName("reviewsScroll");
        reviewsScroll->setWidgetResizable(true);
        reviewsScroll->setFrameShape(QFrame::NoFrame);
        reviewsScroll->setMinimumSize(QSize(0, 120));
        reviewsArea = new QWidget();
        reviewsArea->setObjectName("reviewsArea");
        reviewsLayout = new QVBoxLayout(reviewsArea);
        reviewsLayout->setSpacing(8);
        reviewsLayout->setObjectName("reviewsLayout");
        reviewsLayout->setContentsMargins(0, 0, 0, 0);
        noReviewsLabel = new QLabel(reviewsArea);
        noReviewsLabel->setObjectName("noReviewsLabel");

        reviewsLayout->addWidget(noReviewsLabel);

        reviewsSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        reviewsLayout->addItem(reviewsSpacer);

        reviewsScroll->setWidget(reviewsArea);

        windowLayout->addWidget(reviewsScroll);

        reviewFormTitle = new QLabel(ProductWindow);
        reviewFormTitle->setObjectName("reviewFormTitle");

        windowLayout->addWidget(reviewFormTitle);

        reviewFormLayout = new QHBoxLayout();
        reviewFormLayout->setObjectName("reviewFormLayout");
        reviewRatingLabel = new QLabel(ProductWindow);
        reviewRatingLabel->setObjectName("reviewRatingLabel");

        reviewFormLayout->addWidget(reviewRatingLabel);

        ratingSpin = new QSpinBox(ProductWindow);
        ratingSpin->setObjectName("ratingSpin");
        ratingSpin->setMinimum(1);
        ratingSpin->setMaximum(5);
        ratingSpin->setValue(5);

        reviewFormLayout->addWidget(ratingSpin);

        reviewTextEdit = new QPlainTextEdit(ProductWindow);
        reviewTextEdit->setObjectName("reviewTextEdit");
        reviewTextEdit->setMaximumSize(QSize(16777215, 60));

        reviewFormLayout->addWidget(reviewTextEdit);

        submitReviewButton = new QPushButton(ProductWindow);
        submitReviewButton->setObjectName("submitReviewButton");

        reviewFormLayout->addWidget(submitReviewButton);


        windowLayout->addLayout(reviewFormLayout);

        errorLabel = new QLabel(ProductWindow);
        errorLabel->setObjectName("errorLabel");
        errorLabel->setWordWrap(true);

        windowLayout->addWidget(errorLabel);

#if QT_CONFIG(shortcut)
        reviewRatingLabel->setBuddy(ratingSpin);
#endif // QT_CONFIG(shortcut)

        retranslateUi(ProductWindow);

        QMetaObject::connectSlotsByName(ProductWindow);
    } // setupUi

    void retranslateUi(QDialog *ProductWindow)
    {
        ProductWindow->setWindowTitle(QCoreApplication::translate("ProductWindow", "\320\242\320\276\320\262\320\260\321\200", nullptr));
        dialogTitle->setText(QCoreApplication::translate("ProductWindow", "\320\242\320\276\320\262\320\260\321\200", nullptr));
        closeButton->setText(QCoreApplication::translate("ProductWindow", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
        productPhoto->setText(QCoreApplication::translate("ProductWindow", "\320\235\320\265\321\202 \321\204\320\276\321\202\320\276\320\263\321\200\320\260\321\204\320\270\320\270", nullptr));
        brandLabel->setText(QString());
        nameLabel->setText(QString());
        ratingLabel->setText(QString());
        priceLabel->setText(QString());
        stockLabel->setText(QString());
        propertiesLabel->setText(QString());
        metadataLabel->setText(QString());
        descriptionLabel->setText(QString());
        addToCartButton->setText(QCoreApplication::translate("ProductWindow", "\320\222 \320\272\320\276\321\200\320\267\320\270\320\275\321\203", nullptr));
        minusButton->setText(QCoreApplication::translate("ProductWindow", "-", nullptr));
        qtyLabel->setText(QCoreApplication::translate("ProductWindow", "0", nullptr));
        plusButton->setText(QCoreApplication::translate("ProductWindow", "+", nullptr));
        reviewsTitle->setText(QCoreApplication::translate("ProductWindow", "\320\236\321\202\320\267\321\213\320\262\321\213", nullptr));
        noReviewsLabel->setText(QCoreApplication::translate("ProductWindow", "\320\236\321\202\320\267\321\213\320\262\320\276\320\262 \320\277\320\276\320\272\320\260 \320\275\320\265\321\202", nullptr));
        reviewFormTitle->setText(QCoreApplication::translate("ProductWindow", "\320\222\320\260\321\210 \320\276\321\202\320\267\321\213\320\262", nullptr));
        reviewRatingLabel->setText(QCoreApplication::translate("ProductWindow", "\320\236\321\206\320\265\320\275\320\272\320\260", nullptr));
        reviewTextEdit->setPlaceholderText(QCoreApplication::translate("ProductWindow", "\320\242\320\265\320\272\321\201\321\202 \320\276\321\202\320\267\321\213\320\262\320\260 (\320\275\320\265\320\276\320\261\321\217\320\267\320\260\321\202\320\265\320\273\321\214\320\275\320\276)", nullptr));
        submitReviewButton->setText(QCoreApplication::translate("ProductWindow", "\320\236\321\201\321\202\320\260\320\262\320\270\321\202\321\214 \320\276\321\202\320\267\321\213\320\262", nullptr));
        errorLabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class ProductWindow: public Ui_ProductWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PRODUCTWINDOW_H
