#pragma once
#include <QDialog>
#include "../model/accounts/User.h"

namespace Ui { class UserDialog; }

// Форма добавления и редактирования аккаунта (пароль пустой при редактировании -- не менять)
class UserDialog : public QDialog
{
    Q_OBJECT
public:
    // user == nullptr -- создание нового аккаунта, иначе редактирование
    UserDialog(const User* user, int new_id, QWidget* parent = nullptr);
    ~UserDialog() override;

    User user() const;                                       // Аккаунт из полей формы; вызывать после accept

private:
    Ui::UserDialog* ui = nullptr;
    int user_id = 0;
    Role role = Role::Buyer;
    String old_hash;                                         // Прежний хеш пароля (для пустого поля)
};
