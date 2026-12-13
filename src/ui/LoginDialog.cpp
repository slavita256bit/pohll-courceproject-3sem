#include "LoginDialog.h"
#include "ui_LoginDialog.h"
#include "qt_convert.h"
#include "../model/validation.h"
#include "../errors/InputError.h"

LoginDialog::LoginDialog(QWidget* parent)
    : QDialog(parent)
{
    ui = new Ui::LoginDialog;
    ui->setupUi(this);
    ui->loginButton->setObjectName("primaryButton");
    ui->errorLabel->setStyleSheet("color: #c62828;");
    auto validate_and_accept = [this](bool registration_mode)
    {
        try
        {
            validation::check_login(to_model(login()));
            validation::check_password(to_model(password()));
            this->registration = registration_mode;
            accept();
        }
        catch (const InputError& error)
        {
            show_error(QStringLiteral("Ошибка %1 (%2): %3.")
                .arg(error.get_code())
                .arg(to_qt(error.get_field()), QString::fromUtf8(error.message())));
        }
    };
    connect(ui->loginButton, &QPushButton::clicked, this, [validate_and_accept] { validate_and_accept(false); });
    connect(ui->registerButton, &QPushButton::clicked, this, [validate_and_accept] { validate_and_accept(true); });
    ui->registerButton->setObjectName("secondaryButton");
}

LoginDialog::~LoginDialog() { delete ui; }
QString LoginDialog::login() const { return ui->loginEdit->text().trimmed(); }
QString LoginDialog::password() const { return ui->passwordEdit->text(); }
QString LoginDialog::name() const { return ui->nameEdit->text().trimmed(); }
bool LoginDialog::is_registration() const { return registration; }
void LoginDialog::show_error(const QString& message) { ui->errorLabel->setText(message); }
