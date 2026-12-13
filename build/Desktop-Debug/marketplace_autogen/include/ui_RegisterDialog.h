/********************************************************************************
** Form generated from reading UI file 'RegisterDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTERDIALOG_H
#define UI_REGISTERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_RegisterDialog
{
public:
    QVBoxLayout *dialogLayout;
    QLabel *dialogTitle;
    QLabel *loginLabel;
    QLineEdit *loginEdit;
    QLabel *nameLabel;
    QLineEdit *nameEdit;
    QLabel *passwordLabel;
    QLineEdit *passwordEdit;
    QLabel *roleLabel;
    QComboBox *roleCombo;
    QLabel *errorLabel;
    QSpacerItem *dialogSpacer;
    QPushButton *registerButton;
    QPushButton *toLoginButton;

    void setupUi(QDialog *RegisterDialog)
    {
        if (RegisterDialog->objectName().isEmpty())
            RegisterDialog->setObjectName("RegisterDialog");
        RegisterDialog->resize(400, 420);
        RegisterDialog->setModal(true);
        dialogLayout = new QVBoxLayout(RegisterDialog);
        dialogLayout->setSpacing(10);
        dialogLayout->setObjectName("dialogLayout");
        dialogLayout->setContentsMargins(28, 24, 28, 24);
        dialogTitle = new QLabel(RegisterDialog);
        dialogTitle->setObjectName("dialogTitle");

        dialogLayout->addWidget(dialogTitle);

        loginLabel = new QLabel(RegisterDialog);
        loginLabel->setObjectName("loginLabel");

        dialogLayout->addWidget(loginLabel);

        loginEdit = new QLineEdit(RegisterDialog);
        loginEdit->setObjectName("loginEdit");

        dialogLayout->addWidget(loginEdit);

        nameLabel = new QLabel(RegisterDialog);
        nameLabel->setObjectName("nameLabel");

        dialogLayout->addWidget(nameLabel);

        nameEdit = new QLineEdit(RegisterDialog);
        nameEdit->setObjectName("nameEdit");

        dialogLayout->addWidget(nameEdit);

        passwordLabel = new QLabel(RegisterDialog);
        passwordLabel->setObjectName("passwordLabel");

        dialogLayout->addWidget(passwordLabel);

        passwordEdit = new QLineEdit(RegisterDialog);
        passwordEdit->setObjectName("passwordEdit");
        passwordEdit->setEchoMode(QLineEdit::Password);

        dialogLayout->addWidget(passwordEdit);

        roleLabel = new QLabel(RegisterDialog);
        roleLabel->setObjectName("roleLabel");

        dialogLayout->addWidget(roleLabel);

        roleCombo = new QComboBox(RegisterDialog);
        roleCombo->setObjectName("roleCombo");

        dialogLayout->addWidget(roleCombo);

        errorLabel = new QLabel(RegisterDialog);
        errorLabel->setObjectName("errorLabel");

        dialogLayout->addWidget(errorLabel);

        dialogSpacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        dialogLayout->addItem(dialogSpacer);

        registerButton = new QPushButton(RegisterDialog);
        registerButton->setObjectName("registerButton");

        dialogLayout->addWidget(registerButton);

        toLoginButton = new QPushButton(RegisterDialog);
        toLoginButton->setObjectName("toLoginButton");

        dialogLayout->addWidget(toLoginButton);

#if QT_CONFIG(shortcut)
        loginLabel->setBuddy(loginEdit);
        nameLabel->setBuddy(nameEdit);
        passwordLabel->setBuddy(passwordEdit);
        roleLabel->setBuddy(roleCombo);
#endif // QT_CONFIG(shortcut)

        retranslateUi(RegisterDialog);

        QMetaObject::connectSlotsByName(RegisterDialog);
    } // setupUi

    void retranslateUi(QDialog *RegisterDialog)
    {
        RegisterDialog->setWindowTitle(QCoreApplication::translate("RegisterDialog", "\320\240\320\265\320\263\320\270\321\201\321\202\321\200\320\260\321\206\320\270\321\217", nullptr));
        dialogTitle->setText(QCoreApplication::translate("RegisterDialog", "\320\240\320\265\320\263\320\270\321\201\321\202\321\200\320\260\321\206\320\270\321\217", nullptr));
        loginLabel->setText(QCoreApplication::translate("RegisterDialog", "\320\233\320\276\320\263\320\270\320\275", nullptr));
        loginEdit->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "\320\237\321\200\320\270\320\264\321\203\320\274\320\260\320\271\321\202\320\265 \320\273\320\276\320\263\320\270\320\275", nullptr));
        nameLabel->setText(QCoreApplication::translate("RegisterDialog", "\320\230\320\274\321\217", nullptr));
        nameEdit->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "\320\222\320\260\321\210\320\265 \320\270\320\274\321\217", nullptr));
        passwordLabel->setText(QCoreApplication::translate("RegisterDialog", "\320\237\320\260\321\200\320\276\320\273\321\214", nullptr));
        passwordEdit->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "\320\237\321\200\320\270\320\264\321\203\320\274\320\260\320\271\321\202\320\265 \320\277\320\260\321\200\320\276\320\273\321\214", nullptr));
        roleLabel->setText(QCoreApplication::translate("RegisterDialog", "\320\240\320\276\320\273\321\214", nullptr));
        errorLabel->setText(QString());
        registerButton->setText(QCoreApplication::translate("RegisterDialog", "\320\227\320\260\321\200\320\265\320\263\320\270\321\201\321\202\321\200\320\270\321\200\320\276\320\262\320\260\321\202\321\214\321\201\321\217", nullptr));
        toLoginButton->setText(QCoreApplication::translate("RegisterDialog", "\320\243\320\266\320\265 \320\265\321\201\321\202\321\214 \320\260\320\272\320\272\320\260\321\203\320\275\321\202? \320\222\320\276\320\271\321\202\320\270", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RegisterDialog: public Ui_RegisterDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTERDIALOG_H
