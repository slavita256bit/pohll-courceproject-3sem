/********************************************************************************
** Form generated from reading UI file 'UserDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_USERDIALOG_H
#define UI_USERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_UserDialog
{
public:
    QVBoxLayout *dialogLayout;
    QLabel *dialogTitle;
    QFormLayout *formLayout;
    QLabel *loginLabel;
    QLineEdit *loginEdit;
    QLabel *passwordLabel;
    QLineEdit *passwordEdit;
    QLabel *roleLabel;
    QComboBox *roleCombo;
    QLabel *nameLabel;
    QLineEdit *nameEdit;
    QLabel *phoneLabel;
    QLineEdit *phoneEdit;
    QLabel *addressLabel;
    QLineEdit *addressEdit;
    QLabel *errorLabel;
    QHBoxLayout *buttonsLayout;
    QSpacerItem *buttonsSpacer;
    QPushButton *okButton;
    QPushButton *cancelButton;

    void setupUi(QDialog *UserDialog)
    {
        if (UserDialog->objectName().isEmpty())
            UserDialog->setObjectName("UserDialog");
        UserDialog->resize(420, 380);
        dialogLayout = new QVBoxLayout(UserDialog);
        dialogLayout->setSpacing(12);
        dialogLayout->setObjectName("dialogLayout");
        dialogLayout->setContentsMargins(24, 20, 24, 20);
        dialogTitle = new QLabel(UserDialog);
        dialogTitle->setObjectName("dialogTitle");

        dialogLayout->addWidget(dialogTitle);

        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        loginLabel = new QLabel(UserDialog);
        loginLabel->setObjectName("loginLabel");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, loginLabel);

        loginEdit = new QLineEdit(UserDialog);
        loginEdit->setObjectName("loginEdit");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, loginEdit);

        passwordLabel = new QLabel(UserDialog);
        passwordLabel->setObjectName("passwordLabel");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, passwordLabel);

        passwordEdit = new QLineEdit(UserDialog);
        passwordEdit->setObjectName("passwordEdit");
        passwordEdit->setEchoMode(QLineEdit::Password);

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, passwordEdit);

        roleLabel = new QLabel(UserDialog);
        roleLabel->setObjectName("roleLabel");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, roleLabel);

        roleCombo = new QComboBox(UserDialog);
        roleCombo->setObjectName("roleCombo");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, roleCombo);

        nameLabel = new QLabel(UserDialog);
        nameLabel->setObjectName("nameLabel");

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, nameLabel);

        nameEdit = new QLineEdit(UserDialog);
        nameEdit->setObjectName("nameEdit");

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, nameEdit);

        phoneLabel = new QLabel(UserDialog);
        phoneLabel->setObjectName("phoneLabel");

        formLayout->setWidget(4, QFormLayout::ItemRole::LabelRole, phoneLabel);

        phoneEdit = new QLineEdit(UserDialog);
        phoneEdit->setObjectName("phoneEdit");

        formLayout->setWidget(4, QFormLayout::ItemRole::FieldRole, phoneEdit);

        addressLabel = new QLabel(UserDialog);
        addressLabel->setObjectName("addressLabel");

        formLayout->setWidget(5, QFormLayout::ItemRole::LabelRole, addressLabel);

        addressEdit = new QLineEdit(UserDialog);
        addressEdit->setObjectName("addressEdit");

        formLayout->setWidget(5, QFormLayout::ItemRole::FieldRole, addressEdit);


        dialogLayout->addLayout(formLayout);

        errorLabel = new QLabel(UserDialog);
        errorLabel->setObjectName("errorLabel");
        errorLabel->setWordWrap(true);

        dialogLayout->addWidget(errorLabel);

        buttonsLayout = new QHBoxLayout();
        buttonsLayout->setObjectName("buttonsLayout");
        buttonsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonsLayout->addItem(buttonsSpacer);

        okButton = new QPushButton(UserDialog);
        okButton->setObjectName("okButton");

        buttonsLayout->addWidget(okButton);

        cancelButton = new QPushButton(UserDialog);
        cancelButton->setObjectName("cancelButton");

        buttonsLayout->addWidget(cancelButton);


        dialogLayout->addLayout(buttonsLayout);

#if QT_CONFIG(shortcut)
        loginLabel->setBuddy(loginEdit);
        passwordLabel->setBuddy(passwordEdit);
        roleLabel->setBuddy(roleCombo);
        nameLabel->setBuddy(nameEdit);
        phoneLabel->setBuddy(phoneEdit);
        addressLabel->setBuddy(addressEdit);
#endif // QT_CONFIG(shortcut)

        retranslateUi(UserDialog);

        QMetaObject::connectSlotsByName(UserDialog);
    } // setupUi

    void retranslateUi(QDialog *UserDialog)
    {
        UserDialog->setWindowTitle(QCoreApplication::translate("UserDialog", "\320\220\320\272\320\272\320\260\321\203\320\275\321\202", nullptr));
        dialogTitle->setText(QCoreApplication::translate("UserDialog", "\320\220\320\272\320\272\320\260\321\203\320\275\321\202", nullptr));
        loginLabel->setText(QCoreApplication::translate("UserDialog", "\320\233\320\276\320\263\320\270\320\275", nullptr));
        passwordLabel->setText(QCoreApplication::translate("UserDialog", "\320\237\320\260\321\200\320\276\320\273\321\214", nullptr));
        roleLabel->setText(QCoreApplication::translate("UserDialog", "\320\240\320\276\320\273\321\214", nullptr));
        nameLabel->setText(QCoreApplication::translate("UserDialog", "\320\230\320\274\321\217", nullptr));
        phoneLabel->setText(QCoreApplication::translate("UserDialog", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        addressLabel->setText(QCoreApplication::translate("UserDialog", "\320\220\320\264\321\200\320\265\321\201", nullptr));
        errorLabel->setText(QString());
        okButton->setText(QCoreApplication::translate("UserDialog", "OK", nullptr));
        cancelButton->setText(QCoreApplication::translate("UserDialog", "\320\236\321\202\320\274\320\265\320\275\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class UserDialog: public Ui_UserDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_USERDIALOG_H
