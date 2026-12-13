#pragma once
#include <QDialog>

namespace Ui { class LoginDialog; }

class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(QWidget* parent = nullptr);
    ~LoginDialog() override;

    QString name() const;                                    // Имя для регистрации (пустое -- взять логин)
    bool is_registration() const;                            // Нажата ли «Регистрация»
    QString login() const;
    QString password() const;
    void show_error(const QString& message);

private:
    Ui::LoginDialog* ui = nullptr;
    bool registration = false;                               // Режим регистрации
};
