#include "auth.h"
#include "../errors/Error.h"
#include "../storage/FileLock.h"

// Модальный вход или регистрация: приложение не используется без успешного входа.
// false -- пользователь закрыл диалог. Новый аккаунт регистрируется покупателем,
// роли назначает администратор; после регистрации аккаунт сразу сохраняется в users.txt.
bool authenticate(std::vector<User>& users, User& current, QWidget* parent)
{
    LoginDialog dialog(parent);
    while (true)
    {
        if (dialog.exec() != QDialog::Accepted)
            return false;

        if (dialog.is_registration())
        {
            String name = to_model(dialog.name());
            if (name.get_length() == 0)
                name = to_model(dialog.login());
            try
            {
                // Регистрация одной операцией под блокировкой: свежее чтение users.txt,
                // добавление аккаунта и сохранение -- чужие регистрации не затираются
                const String directory = app_data_directory();
                FileLock lock(directory + "/.lock");
                std::vector<User> fresh;
                load_users(directory, fresh);
                users = fresh;
                current = register_user(users, to_model(dialog.login()), to_model(dialog.password()), name);
                save_users(directory, users);
                return true;
            }
            catch (const Error& error)
            {
                dialog.show_error(QString::fromUtf8(error.message()));
                continue;
            }
        }

        const User* found = find_user_by_login(users, to_model(dialog.login()));
        if (found && found->check_password(to_model(dialog.password())))
        {
            current = *found;
            return true;
        }
        dialog.show_error(QObject::tr("Неверный логин или пароль"));
    }
}
