/********************************************************************************
** Form generated from reading UI file 'CategoryDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CATEGORYDIALOG_H
#define UI_CATEGORYDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_CategoryDialog
{
public:
    QVBoxLayout *dialogLayout;
    QLabel *dialogTitle;
    QFormLayout *formLayout;
    QLabel *nameLabel;
    QLineEdit *nameEdit;
    QLabel *parentLabel;
    QComboBox *parentCombo;
    QLabel *propertiesTitle;
    QListWidget *propertiesList;
    QGridLayout *propertyFormLayout;
    QLabel *propertyNameLabel;
    QLineEdit *propertyNameEdit;
    QLabel *propertyTypeLabel;
    QComboBox *propertyTypeCombo;
    QCheckBox *propertyRequiredCheck;
    QPushButton *addPropertyButton;
    QPushButton *removePropertyButton;
    QLabel *errorLabel;
    QHBoxLayout *buttonsLayout;
    QSpacerItem *buttonsSpacer;
    QPushButton *cancelButton;
    QPushButton *okButton;

    void setupUi(QDialog *CategoryDialog)
    {
        if (CategoryDialog->objectName().isEmpty())
            CategoryDialog->setObjectName("CategoryDialog");
        CategoryDialog->resize(420, 240);
        CategoryDialog->setMinimumSize(QSize(460, 420));
        dialogLayout = new QVBoxLayout(CategoryDialog);
        dialogLayout->setSpacing(10);
        dialogLayout->setObjectName("dialogLayout");
        dialogLayout->setContentsMargins(20, 16, 20, 16);
        dialogTitle = new QLabel(CategoryDialog);
        dialogTitle->setObjectName("dialogTitle");

        dialogLayout->addWidget(dialogTitle);

        formLayout = new QFormLayout();
        formLayout->setSpacing(8);
        formLayout->setObjectName("formLayout");
        nameLabel = new QLabel(CategoryDialog);
        nameLabel->setObjectName("nameLabel");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, nameLabel);

        nameEdit = new QLineEdit(CategoryDialog);
        nameEdit->setObjectName("nameEdit");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, nameEdit);

        parentLabel = new QLabel(CategoryDialog);
        parentLabel->setObjectName("parentLabel");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, parentLabel);

        parentCombo = new QComboBox(CategoryDialog);
        parentCombo->setObjectName("parentCombo");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, parentCombo);


        dialogLayout->addLayout(formLayout);

        propertiesTitle = new QLabel(CategoryDialog);
        propertiesTitle->setObjectName("propertiesTitle");

        dialogLayout->addWidget(propertiesTitle);

        propertiesList = new QListWidget(CategoryDialog);
        propertiesList->setObjectName("propertiesList");

        dialogLayout->addWidget(propertiesList);

        propertyFormLayout = new QGridLayout();
        propertyFormLayout->setObjectName("propertyFormLayout");
        propertyNameLabel = new QLabel(CategoryDialog);
        propertyNameLabel->setObjectName("propertyNameLabel");

        propertyFormLayout->addWidget(propertyNameLabel, 0, 0, 1, 1);

        propertyNameEdit = new QLineEdit(CategoryDialog);
        propertyNameEdit->setObjectName("propertyNameEdit");

        propertyFormLayout->addWidget(propertyNameEdit, 0, 1, 1, 1);

        propertyTypeLabel = new QLabel(CategoryDialog);
        propertyTypeLabel->setObjectName("propertyTypeLabel");

        propertyFormLayout->addWidget(propertyTypeLabel, 1, 0, 1, 1);

        propertyTypeCombo = new QComboBox(CategoryDialog);
        propertyTypeCombo->setObjectName("propertyTypeCombo");

        propertyFormLayout->addWidget(propertyTypeCombo, 1, 1, 1, 1);

        propertyRequiredCheck = new QCheckBox(CategoryDialog);
        propertyRequiredCheck->setObjectName("propertyRequiredCheck");

        propertyFormLayout->addWidget(propertyRequiredCheck, 2, 0, 1, 2);

        addPropertyButton = new QPushButton(CategoryDialog);
        addPropertyButton->setObjectName("addPropertyButton");

        propertyFormLayout->addWidget(addPropertyButton, 3, 0, 1, 1);

        removePropertyButton = new QPushButton(CategoryDialog);
        removePropertyButton->setObjectName("removePropertyButton");

        propertyFormLayout->addWidget(removePropertyButton, 3, 1, 1, 1);


        dialogLayout->addLayout(propertyFormLayout);

        errorLabel = new QLabel(CategoryDialog);
        errorLabel->setObjectName("errorLabel");
        errorLabel->setWordWrap(true);

        dialogLayout->addWidget(errorLabel);

        buttonsLayout = new QHBoxLayout();
        buttonsLayout->setObjectName("buttonsLayout");
        buttonsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonsLayout->addItem(buttonsSpacer);

        cancelButton = new QPushButton(CategoryDialog);
        cancelButton->setObjectName("cancelButton");

        buttonsLayout->addWidget(cancelButton);

        okButton = new QPushButton(CategoryDialog);
        okButton->setObjectName("okButton");

        buttonsLayout->addWidget(okButton);


        dialogLayout->addLayout(buttonsLayout);

#if QT_CONFIG(shortcut)
        nameLabel->setBuddy(nameEdit);
        parentLabel->setBuddy(parentCombo);
        propertyNameLabel->setBuddy(propertyNameEdit);
        propertyTypeLabel->setBuddy(propertyTypeCombo);
#endif // QT_CONFIG(shortcut)

        retranslateUi(CategoryDialog);

        QMetaObject::connectSlotsByName(CategoryDialog);
    } // setupUi

    void retranslateUi(QDialog *CategoryDialog)
    {
        CategoryDialog->setWindowTitle(QCoreApplication::translate("CategoryDialog", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\321\217", nullptr));
        dialogTitle->setText(QCoreApplication::translate("CategoryDialog", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\321\217", nullptr));
        nameLabel->setText(QCoreApplication::translate("CategoryDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        parentLabel->setText(QCoreApplication::translate("CategoryDialog", "\320\240\320\276\320\264\320\270\321\202\320\265\320\273\321\214\321\201\320\272\320\260\321\217 \320\272\320\260\321\202\320\265\320\263\320\276\321\200\320\270\321\217", nullptr));
        propertiesTitle->setText(QCoreApplication::translate("CategoryDialog", "\320\245\320\260\321\200\320\260\320\272\321\202\320\265\321\200\320\270\321\201\321\202\320\270\320\272\320\270", nullptr));
        propertyNameLabel->setText(QCoreApplication::translate("CategoryDialog", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        propertyTypeLabel->setText(QCoreApplication::translate("CategoryDialog", "\320\242\320\270\320\277", nullptr));
        propertyRequiredCheck->setText(QCoreApplication::translate("CategoryDialog", "\320\236\320\261\321\217\320\267\320\260\321\202\320\265\320\273\321\214\320\275\320\260\321\217", nullptr));
        addPropertyButton->setText(QCoreApplication::translate("CategoryDialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \321\205\320\260\321\200\320\260\320\272\321\202\320\265\321\200\320\270\321\201\321\202\320\270\320\272\321\203", nullptr));
        removePropertyButton->setText(QCoreApplication::translate("CategoryDialog", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\262\321\213\320\261\321\200\320\260\320\275\320\275\321\203\321\216", nullptr));
        errorLabel->setText(QString());
        cancelButton->setText(QCoreApplication::translate("CategoryDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
        okButton->setText(QCoreApplication::translate("CategoryDialog", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CategoryDialog: public Ui_CategoryDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CATEGORYDIALOG_H
