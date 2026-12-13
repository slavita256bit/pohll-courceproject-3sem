#include "Account.h"
#include "../validation.h"
#include "../../storage/input.h"
#include <format>
#include <functional>
#include <string_view>

Account::~Account() = default;

namespace
{
    // Демонстрационное хеширование пароля: std::hash от содержимого, 16 hex-символов
    String hash_password(const String& password)
    {
        const std::size_t hash = std::hash<std::string_view>{}(
            std::string_view(password.begin(), password.get_length()));
        return String(std::format("{:016x}", hash).c_str());
    }
}

// Конструктор с проверкой полей; пароль хранится только как хеш
Account::Account(int id, const String& login, const String& password, Role role)
    : id(id), login(login), role(role)
{
    validation::check_login(login);
    validation::check_password(password);
    this->password_hash = hash_password(password);
}

// Сравнение хешей
bool Account::check_password(const String& password) const
{
    validation::check_password(password);
    return hash_password(password) == password_hash;
}

// Миграция старого файла: plaintext (не 16 hex-символов) заменяется хешем
void Account::rehash_plaintext_password()
{
    if (!is_password_hashed())
        password_hash = hash_password(password_hash);
}

// Смена пароля с валидацией; сохраняется хеш
void Account::set_password(const String& password)
{
    validation::check_password(password);
    password_hash = hash_password(password);
}

// Чтение текстовой записи: id логин хеш_пароля роль (диапазон роли проверяет load_users)
std::istream& operator>>(std::istream& stream, Account& account)
{
    int role = 0;
    stream >> account.id;
    stream >> account.login;
    stream >> account.password_hash;
    stream >> role;
    account.role = static_cast<Role>(role);
    return stream;
}

// Запись текстовой записи
std::ostream& operator<<(std::ostream& stream, const Account& account)
{
    stream << account.id << ' ';
    stream << account.login;
    stream << ' ';
    stream << account.password_hash;
    stream << ' ' << static_cast<int>(account.role);
    return stream;
}

// true для сохранённого хеша (ровно 16 hex-символов)
bool Account::is_password_hashed() const { return password_hash.get_length() == 16; }
// Установка готового хеша без валидации (редактирование аккаунта без смены пароля)
void Account::set_password_hash(const String& hash_value) { password_hash = hash_value; }
int Account::get_id() const { return id; }
const String& Account::get_login() const { return login; }
Role Account::get_role() const { return role; }
const String& Account::get_password_hash() const { return password_hash; }
