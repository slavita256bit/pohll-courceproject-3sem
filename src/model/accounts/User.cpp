#include "User.h"
#include "../../errors/ContainerError.h"
#include "../../errors/ErrorFile.h"
#include "../../storage/TextFile.h"
#include "../../storage/input.h"
#include <algorithm>

// Полный конструктор профиля
User::User(int id, const String& login, const String& password, Role role,
           const String& name, const String& phone, const String& address)
    : Account(id, login, password, role), name(name), phone(phone), address(address) {}

// Чтение текстовой записи: базовые поля аккаунта, затем профиль
std::istream& operator>>(std::istream& stream, User& user)
{
    stream >> static_cast<Account&>(user);
    stream >> user.name;
    stream >> user.phone;
    stream >> user.address;
    return stream;
}

// Запись текстовой записи
std::ostream& operator<<(std::ostream& stream, const User& user)
{
    stream << static_cast<const Account&>(user) << ' ';
    stream << user.name;
    stream << ' ';
    stream << user.phone;
    stream << ' ';
    stream << user.address;
    return stream;
}

// Загрузка аккаунтов из users.txt в список (отсутствующий файл -- пустой список)
void load_users(const String& directory, std::vector<User>& users)
{
    users.clear();
    try
    {
        users = TextFile<User>(directory + "/users.txt").load();
    }
    catch (const ErrorFile& error)
    {
        if (error.get_code() != static_cast<int>(ErrorCode::FileOpen))
            throw;
        users.clear();
    }

    // Проверка ролей и миграция plaintext-паролей старого файла на хеши
    bool migrated = false;
    for (auto& user : users)
    {
        const int role = static_cast<int>(user.get_role());
        if (role < static_cast<int>(Role::Buyer) || role > static_cast<int>(Role::Administrator))
            throw ErrorFile(ErrorCode::FileRead, "Недопустимая роль аккаунта");
        if (!user.is_password_hashed())
        {
            user.rehash_plaintext_password();
            migrated = true;
        }
    }
    if (migrated)
        save_users(directory, users);
}

// Поиск по логину
User* find_user_by_login(std::vector<User>& users, const String& login)
{
    for (auto& user : users)
    {
        if (user.get_login() == login)
            return &user;
    }

    return nullptr;
}

const User* find_user_by_login(const std::vector<User>& users, const String& login)
{
    for (const auto& user : users)
    {
        if (user.get_login() == login)
            return &user;
    }

    return nullptr;
}

// Поиск по ID
User* find_user_by_id(std::vector<User>& users, int id)
{
    for (auto& user : users)
    {
        if (user.get_id() == id)
            return &user;
    }

    return nullptr;
}

const User* find_user_by_id(const std::vector<User>& users, int id)
{
    for (const auto& user : users)
    {
        if (user.get_id() == id)
            return &user;
    }

    return nullptr;
}

// Регистрация нового покупателя; логин должен быть свободен
User register_user(std::vector<User>& users, const String& login, const String& password, const String& name)
{
    if (find_user_by_login(users, login))
        throw ContainerError(ErrorCode::ValueOutOfRange, "Логин уже занят", next_user_id(users));

    User user(next_user_id(users), login, password, Role::Buyer, name);
    users.push_back(user);
    return user;
}

// Свободный идентификатор аккаунта
int next_user_id(const std::vector<User>& users)
{
    int max_id = 0;
    for (const auto& user : users)
        max_id = std::max(max_id, user.get_id());
    return max_id + 1;
}

// Сохранение аккаунтов в users.txt
void save_users(const String& directory, const std::vector<User>& users) { TextFile<User>(directory + "/users.txt").save(users); }
const String& User::get_name() const { return name; }
const String& User::get_phone() const { return phone; }
const String& User::get_address() const { return address; }
