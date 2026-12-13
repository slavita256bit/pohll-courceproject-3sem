/********************************************************************************
** Form generated from reading UI file 'LoginDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINDIALOG_H
#define UI_LOGINDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_LoginDialog
{
public:
    QVBoxLayout *dialogLayout;
    QLabel *dialogTitle;
    QLabel *loginLabel;
    QLineEdit *loginEdit;
    QLabel *passwordLabel;
    QLineEdit *passwordEdit;
    QLabel *nameLabel;
    QLineEdit *nameEdit;
    QLabel *errorLabel;
    QSpacerItem *dialogSpacer;
    QPushButton *loginButton;
    QPushButton *registerButton;

    void setupUi(QDialog *LoginDialog)
    {
        if (LoginDialog->objectName().isEmpty())
            LoginDialog->setObjectName("LoginDialog");
        LoginDialog->resize(380, 320);
        LoginDialog->setModal(true);
        dialogLayout = new QVBoxLayout(LoginDialog);
        dialogLayout->setSpacing(12);
        dialogLayout->setObjectName("dialogLayout");
        dialogLayout->setContentsMargins(28, 24, 28, 24);
        dialogTitle = new QLabel(LoginDialog);
        dialogTitle->setObjectName("dialogTitle");

        dialogLayout->addWidget(dialogTitle);

        loginLabel = new QLabel(LoginDialog);
        loginLabel->setObjectName("loginLabel");

        dialogLayout->addWidget(loginLabel);

        loginEdit = new QLineEdit(LoginDialog);
        loginEdit->setObjectName("loginEdit");

        dialogLayout->addWidget(loginEdit);

        passwordLabel = new QLabel(LoginDialog);
        passwordLabel->setObjectName("passwordLabel");

        dialogLayout->addWidget(passwordLabel);

        passwordEdit = new QLineEdit(LoginDialog);
        passwordEdit->setObjectName("passwordEdit");
        passwordEdit->setEchoMode(QLineEdit::Password);

        dialogLayout->addWidget(passwordEdit);

        nameLabel = new QLabel(LoginDialog);
        nameLabel->setObjectName("nameLabel");

        dialogLayout->addWidget(nameLabel);

        nameEdit = new QLineEdit(LoginDialog);
        nameEdit->setObjectName("nameEdit");

        dialogLayout->addWidget(nameEdit);

        errorLabel = new QLabel(LoginDialog);
        errorLabel->setObjectName("errorLabel");

        dialogLayout->addWidget(errorLabel);

        dialogSpacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        dialogLayout->addItem(dialogSpacer);

        loginButton = new QPushButton(LoginDialog);
        loginButton->setObjectName("loginButton");

        dialogLayout->addWidget(loginButton);

        registerButton = new QPushButton(LoginDialog);
        registerButton->setObjectName("registerButton");

        dialogLayout->addWidget(registerButton);

#if QT_CONFIG(shortcut)
        loginLabel->setBuddy(loginEdit);
        passwordLabel->setBuddy(passwordEdit);
        nameLabel->setBuddy(nameEdit);
#endif // QT_CONFIG(shortcut)

        retranslateUi(LoginDialog);

        QMetaObject::connectSlotsByName(LoginDialog);
    } // setupUi

    void retranslateUi(QDialog *LoginDialog)
    {
        LoginDialog->setWindowTitle(QCoreApplication::translate("LoginDialog", "\320\222\321\205\320\276\320\264", nullptr));
        dialogTitle->setText(QCoreApplication::translate("LoginDialog", "\320\222\321\205\320\276\320\264", nullptr));
        loginLabel->setText(QCoreApplication::translate("LoginDialog", "\320\233\320\276\320\263\320\270\320\275", nullptr));
        loginEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\273\320\276\320\263\320\270\320\275", nullptr));
        passwordLabel->setText(QCoreApplication::translate("LoginDialog", "\320\237\320\260\321\200\320\276\320\273\321\214", nullptr));
        passwordEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\277\320\260\321\200\320\276\320\273\321\214", nullptr));
        nameLabel->setText(QCoreApplication::translate("LoginDialog", "\320\230\320\274\321\217 (\320\277\321\200\320\270 \321\200\320\265\320\263\320\270\321\201\321\202\321\200\320\260\321\206\320\270\320\270, \320\275\320\265\320\276\320\261\321\217\320\267\320\260\321\202\320\265\320\273\321\214\320\275\320\276)", nullptr));
        nameEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "\320\232\320\260\320\272 \320\272 \320\262\320\260\320\274 \320\276\320\261\321\200\320\260\321\211\320\260\321\202\321\214\321\201\321\217", nullptr));
        errorLabel->setText(QString());
        loginButton->setText(QCoreApplication::translate("LoginDialog", "\320\222\320\276\320\271\321\202\320\270", nullptr));
        registerButton->setText(QCoreApplication::translate("LoginDialog", "\320\240\320\265\320\263\320\270\321\201\321\202\321\200\320\260\321\206\320\270\321\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginDialog: public Ui_LoginDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINDIALOG_H
