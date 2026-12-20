#include "Account.h"
#include "../validation.h"
#include "../../storage/input.h"
#include <algorithm>
#include <cctype>
#include <format>
#include <functional>
#include <string_view>

Account::~Account() = default;

namespace account_helpers
{
    // Хеширование пароля: std::hash от содержимого, 16 hex-символов
    String hash_password(const String& password)
    {
        const std::size_t hash = std::hash<std::string_view>{}(
            std::string_view(password.begin(), password.get_length()));
        return {std::format("{:016x}", hash).c_str()};
    }
}

// Конструктор с проверкой полей; пароль хранится только как хеш
Account::Account(int id, const String& login, const String& password, Role role)
    : id(id), login(login), role(role)
{
    validation::check_int(id, 1, MAX_TEXT_ID, String("идентификатор аккаунта"));
    validation::check_login(login);
    validation::check_password(password);
    this->password_hash = account_helpers::hash_password(password);
}

// Сравнение хешей
bool Account::check_password(const String& password) const
{
    validation::check_password(password);
    return account_helpers::hash_password(password) == password_hash;
}

// Миграция старого файла: plaintext (не 16 hex-символов) заменяется хешем
void Account::rehash_plaintext_password()
{
    if (!is_password_hashed())
        password_hash = account_helpers::hash_password(password_hash);
}

// Смена пароля с валидацией; сохраняется хеш
void Account::set_password(const String& password)
{
    validation::check_password(password);
    password_hash = account_helpers::hash_password(password);
}

// Чтение текстовой записи: id логин хеш_пароля роль (диапазон роли проверяет load_users)
std::istream& operator>>(std::istream& stream, Account& account)
{
    int role = 0;
    stream >> Input::Slot{account.id, ID_SLOT_WIDTH}
           >> Input::Slot{account.login, TEXT_SLOT_WIDTH}
           >> Input::Slot{account.password_hash, TEXT_SLOT_WIDTH}
           >> Input::Slot{role, FLAG_SLOT_WIDTH};
    if (stream)
        account.role = static_cast<Role>(role);
    return stream;
}

// Запись текстовой записи
std::ostream& operator<<(std::ostream& stream, const Account& account)
{
    int role = static_cast<int>(account.role);
    return stream << Input::Slot{account.id, ID_SLOT_WIDTH}
                  << Input::Slot{account.login, TEXT_SLOT_WIDTH}
                  << Input::Slot{account.password_hash, TEXT_SLOT_WIDTH}
                  << Input::Slot{role, FLAG_SLOT_WIDTH};
}

// true для сохранённого хеша (ровно 16 hex-символов)
bool Account::is_password_hashed() const
{
    return password_hash.get_length() == 16
        && std::ranges::all_of(password_hash, [](char ch)
        {
            return std::isxdigit(static_cast<unsigned char>(ch)) != 0;
        });
}
// Установка готового хеша без валидации (редактирование аккаунта без смены пароля)
void Account::set_password_hash(const String& hash_value) { password_hash = hash_value; }
int Account::get_id() const { return id; }
const String& Account::get_login() const { return login; }
Role Account::get_role() const { return role; }
const String& Account::get_password_hash() const { return password_hash; }
