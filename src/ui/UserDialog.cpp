#include "UserDialog.h"
#include "ui_UserDialog.h"
#include "qt_convert.h"
#include "../model/validation.h"
#include "../errors/InputError.h"
#include <QPushButton>

UserDialog::UserDialog(const User* user, int new_id, QWidget* parent)
    : QDialog(parent), user_id(user ? user->get_id() : new_id)
{
    ui = new Ui::UserDialog;
    ui->setupUi(this);
    ui->dialogTitle->setObjectName("dialogTitle");
    ui->okButton->setObjectName("primaryButton");
    ui->cancelButton->setObjectName("secondaryButton");
    ui->errorLabel->setStyleSheet("color: #c62828;");

    ui->roleCombo->addItem(tr("Покупатель"), static_cast<int>(Role::Buyer));
    ui->roleCombo->addItem(tr("Администратор"), static_cast<int>(Role::Administrator));

    if (user)
    {
        this->role = user->get_role();
        this->old_hash = user->get_password_hash();
        ui->dialogTitle->setText(tr("Редактирование аккаунта"));
        ui->loginEdit->setText(to_qt(user->get_login()));
        ui->passwordEdit->setPlaceholderText(tr("Оставьте пустым, чтобы не менять пароль"));
        ui->roleCombo->setCurrentIndex(ui->roleCombo->findData(static_cast<int>(user->get_role())));
        ui->nameEdit->setText(to_qt(user->get_name()));
        ui->phoneEdit->setText(to_qt(user->get_phone()));
        ui->addressEdit->setText(to_qt(user->get_address()));
    }
    else
        ui->dialogTitle->setText(tr("Новый аккаунт"));

    connect(ui->okButton, &QPushButton::clicked, this, [this]
    {
        try
        {
            validation::check_login(to_model(ui->loginEdit->text().trimmed()));
            if (!ui->passwordEdit->text().isEmpty() || !this->old_hash.get_length())
                validation::check_password(to_model(ui->passwordEdit->text()));
            accept();
        }
        catch (const InputError& error)
        {
            ui->errorLabel->setText(QStringLiteral("Ошибка %1 (%2): %3.")
                .arg(error.get_code())
                .arg(to_qt(error.get_field()), QString::fromUtf8(error.message())));
        }
    });
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

// Аккаунт из полей формы; при пустом поле пароля сохраняется прежний хеш
User UserDialog::user() const
{
    const Role role_value = static_cast<Role>(ui->roleCombo->currentData().toInt());
    const QString password_text = ui->passwordEdit->text();
    User result(this->user_id, to_model(ui->loginEdit->text().trimmed()),
                password_text.isEmpty() ? String("____") : to_model(password_text),
                role_value,
                to_model(ui->nameEdit->text().trimmed()),
                to_model(ui->phoneEdit->text().trimmed()),
                to_model(ui->addressEdit->text().trimmed()));
    if (password_text.isEmpty() && this->old_hash.get_length() > 0)
        result.set_password_hash(this->old_hash);
    return result;
}

UserDialog::~UserDialog() { delete ui; }
