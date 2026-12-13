#pragma once
#include "Account.h"
#include <vector>

class User : public Account
{
private:
    String name;                                             // Отображаемое имя
    String phone;                                            // Телефон
    String address;                                          // Адрес

public:
    User() = default;
    User(int id, const String& login, const String& password, Role role,
         const String& name, const String& phone = String(), const String& address = String());

    const String& get_name() const;
    const String& get_phone() const;
    const String& get_address() const;

    friend std::istream& operator>>(std::istream& stream, User& user);        // Чтение текстовой записи с полями профиля
    friend std::ostream& operator<<(std::ostream& stream, const User& user);  // Запись текстовой записи с полями профиля

    // Файл users.txt и операции со списком аккаунтов (определения -- в User.cpp)
    friend void load_users(const String& directory, std::vector<User>& users);  // Загрузка (проверка ролей, миграция паролей)
    friend void save_users(const String& directory, const std::vector<User>& users);  // Сохранение в users.txt
    friend User* find_user_by_login(std::vector<User>& users, const String& login);  // Поиск по логину
    friend User* find_user_by_id(std::vector<User>& users, int id);            // Поиск по ID
    friend int next_user_id(const std::vector<User>& users);                   // Свободный идентификатор аккаунта
    friend User register_user(std::vector<User>& users, const String& login, const String& password,
                              const String& name);                             // Регистрация покупателя (роль назначает администратор)
    friend const User* find_user_by_login(const std::vector<User>& users, const String& login);
    friend const User* find_user_by_id(const std::vector<User>& users, int id);
};
