/********************************************************************************
** Form generated from reading UI file 'ProductDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PRODUCTDIALOG_H
#define UI_PRODUCTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ProductDialog
{
public:
    QVBoxLayout *dialogLayout;
    QLabel *dialogTitle;
    QFormLayout *formLayout;
    QLabel *categoryLabel;
    QComboBox *categoryCombo;
    QLabel *nameLabel;
    QLineEdit *nameEdit;
    QLabel *brandLabel;
    QLineEdit *brandEdit;
    QLabel *priceLabel;
    QDoubleSpinBox *priceSpin;
    QLabel *quantityLabel;
    QSpinBox *quantitySpin;
    QLabel *warrantyLabel;
    QSpinBox *warrantySpin;
    QLabel *descriptionLabel;
    QPlainTextEdit *descriptionEdit;
    QLabel *errorLabel;
    QHBoxLayout *buttonsLayout;
    QSpacerItem *buttonsSpacer;
    QPushButton *cancelButton;
    QPushButton *okButton;

    void setupUi(QDialog *ProductDialog)
    {
        if (ProductDialog->objectName().isEmpty())
            ProductDialog->setObjectName("ProductDialog");
        ProductDialog->resize(480, 520);
        dialogLayout = new QVBoxLayout(ProductDialog);
        dialogLayout->setSpacing(10);
        dialogLayout->setObjectName("dialogLayout");
        dialogLayout->setContentsMargins(20, 16, 20, 16);
        dialogTitle = new QLabel(ProductDialog);
        dialogTitle->setObjectName("dialogTitle");

        dialogLayout->addWidget(dialogTitle);

        formLayout = new QFormLayout();
        formLayout->setSpacing(8);
        formLayout->setObjectName("formLayout");
        categoryLabel = new QLabel(ProductDialog);
        categoryLabel->setObjectName("categoryLabel");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, categoryLabel);

        categoryCombo = new QComboBox(ProductDialog);
        categoryCombo->setObjectName("categoryCombo");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, categoryCombo);

        nameLabel = new QLabel(ProductDialog);
        nameLabel->setObjectName("nameLabel");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, nameLabel);

        nameEdit = new QLineEdit(ProductDialog);
        nameEdit->setObjectName("nameEdit");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, nameEdit);

        brandLabel = new QLabel(ProductDialog);
        brandLabel->setObjectName("brandLabel");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, brandLabel);

        brandEdit = new QLineEdit(ProductDialog);
        brandEdit->setObjectName("brandEdit");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, brandEdit);

        priceLabel = new QLabel(ProductDialog);
        priceLabel->setObjectName("priceLabel");

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, priceLabel);

        priceSpin = new QDoubleSpinBox(ProductDialog);
        priceSpin->setObjectName("priceSpin");
        priceSpin->setDecimals(2);
        priceSpin->setMinimum(0.010000000000000);
        priceSpin->setMaximum(10000000.000000000000000);

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, priceSpin);

        quantityLabel = new QLabel(ProductDialog);
        quantityLabel->setObjectName("quantityLabel");

        formLayout->setWidget(4, QFormLayout::ItemRole::LabelRole, quantityLabel);

        quantitySpin = new QSpinBox(ProductDialog);
        quantitySpin->setObjectName("quantitySpin");
        quantitySpin->setMaximum(1000000);

        formLayout->setWidget(4, QFormLayout::ItemRole::FieldRole, quantitySpin);

        warrantyLabel = new QLabel(ProductDialog);
        warrantyLabel->setObjectName("warrantyLabel");

        formLayout->setWidget(5, QFormLayout::ItemRole::LabelRole, warrantyLabel);

        warrantySpin = new QSpinBox(ProductDialog);
        warrantySpin->setObjectName("warrantySpin");
        warrantySpin->setMaximum(120);

        formLayout->setWidget(5, QFormLayout::ItemRole::FieldRole, warrantySpin);

        descriptionLabel = new QLabel(ProductDialog);
        descriptionLabel->setObjectName("descriptionLabel");

        formLayout->setWidget(6, QFormLayout::ItemRole::LabelRole, descriptionLabel);

        descriptionEdit = new QPlainTextEdit(ProductDialog);
        descriptionEdit->setObjectName("descriptionEdit");

        formLayout->setWidget(6, QFormLayout::ItemRole::FieldRole, descriptionEdit);


        dialogLayout->addLayout(formLayout);

        errorLabel = new QLabel(ProductDialog);
        errorLabel->setObjectName("errorLabel");
        errorLabel->setWordWrap(true);

        dialogLayout->addWidget(errorLabel);

        buttonsLayout = new QHBoxLayout();
        buttonsLayout->setObjectName("buttonsLayout");
        buttonsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonsLayout->addItem(buttonsSpacer);

        cancelButton = new QPushButton(ProductDialog);
        cancelButton->setObjectName("cancelButton");

        buttonsLayout->addWidget(cancelButton);

        okButton = new QPushButton(ProductDialog);
        okButton->setObjectName("okButton");

        buttonsLayout->addWidget(okButton);


        dialogLayout->addLayout(buttonsLayout);

#if QT_CONFIG(shortcut)
        categoryLabel->setBuddy(categoryCombo);
        nameLabel->setBuddy(nameEdit);
        brandLabel->setBuddy(brandEdit);
        priceLabel->setBuddy(priceSpin);
        quantityLabel->setBuddy(quantitySpin);
        warrantyLabel->setBuddy(warrantySpin);
        descriptionLabel->setBuddy(descriptionEdit);
#endif // QT_CONFIG(shortcut)

        retranslateUi(ProductDialog);

        QMetaObject::connectSlotsByName(ProductDialog);
    } // setupUi

    void retranslateUi(QDialog *ProductDialog)
    {
        ProductDialog->setWindowTitle(QCoreApplication::translate("ProductDialog", "\320\242\320\276\320\262\320\260\321\200", nullptr));
        dialogTitle->setText(QCoreApplication::translate("ProductDialog", "\320\242\320\276\320\262\320\260\321\200", nullptr));
        categoryLabel->setText(QCoreApplication::translate("ProductDialog", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\321\217", nullptr));
        nameLabel->setText(QCoreApplication::translate("ProductDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        brandLabel->setText(QCoreApplication::translate("ProductDialog", "\320\234\320\260\321\200\320\272\320\260", nullptr));
        priceLabel->setText(QCoreApplication::translate("ProductDialog", "\320\246\320\265\320\275\320\260", nullptr));
        priceSpin->setSuffix(QCoreApplication::translate("ProductDialog", " BYN", nullptr));
        quantityLabel->setText(QCoreApplication::translate("ProductDialog", "\320\236\321\201\321\202\320\260\321\202\320\276\320\272", nullptr));
        warrantyLabel->setText(QCoreApplication::translate("ProductDialog", "\320\223\320\260\321\200\320\260\320\275\321\202\320\270\321\217, \320\274\320\265\321\201.", nullptr));
        descriptionLabel->setText(QCoreApplication::translate("ProductDialog", "\320\236\320\277\320\270\321\201\320\260\320\275\320\270\320\265", nullptr));
        errorLabel->setText(QString());
        cancelButton->setText(QCoreApplication::translate("ProductDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
        okButton->setText(QCoreApplication::translate("ProductDialog", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ProductDialog: public Ui_ProductDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PRODUCTDIALOG_H
