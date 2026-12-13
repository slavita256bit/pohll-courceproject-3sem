#pragma once
#include "../../containers/String.h"
#include <istream>
#include <ostream>

enum class Role
{
    Buyer = 1,                                               // Покупатель
    Administrator = 3                                        // Администратор (значение 3 сохранено для совместимости с файлами)
};

class Account
{
private:
    int id = 0;                                              // Идентификатор аккаунта
    String login;                                            // Логин
    String password_hash;                                    // Сохранённое значение пароля
    Role role = Role::Buyer;                                 // Роль аккаунта

public:
    Account() = default;
    Account(int id, const String& login, const String& password, Role role);
    virtual ~Account();

    bool is_password_hashed() const;                         // true, если сохранён хеш (16 hex-символов)
    void rehash_plaintext_password();                        // Старый plaintext-пароль заменяется хешем
    void set_password(const String& password);               // Смена пароля (сохраняется хеш)
    void set_password_hash(const String& hash);              // Установка готового хеша (редактирование без смены пароля)
    int get_id() const;
    const String& get_login() const;
    Role get_role() const;
    const String& get_password_hash() const;
    bool check_password(const String& password) const;

    friend std::istream& operator>>(std::istream& stream, Account& account);        // Чтение текстовой записи
    friend std::ostream& operator<<(std::ostream& stream, const Account& account);  // Запись текстовой записи
};
