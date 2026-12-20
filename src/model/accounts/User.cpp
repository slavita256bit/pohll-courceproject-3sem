#include "User.h"
#include "../validation.h"
#include "../../errors/ContainerError.h"
#include "../../errors/ErrorFile.h"
#include "../../storage/TextFile.h"
#include "../../storage/input.h"
#include <algorithm>
#include <set>
#include <utility>

// Полный конструктор профиля
User::User(int id, const String& login, const String& password, Role role,
           String phone, String address)
    : Account(id, login, password, role), phone(std::move(phone)), address(std::move(address)) {}

// Чтение текстовой записи: базовые поля аккаунта, затем профиль
std::istream& operator>>(std::istream& stream, User& user)
{
    return stream >> static_cast<Account&>(user)
                  >> input::Slot{user.phone, TEXT_SLOT_WIDTH}
                  >> input::Slot{user.address, TEXT_SLOT_WIDTH};
}

// Запись текстовой записи
std::ostream& operator<<(std::ostream& stream, const User& user)
{
    return stream << static_cast<const Account&>(user)
                  << input::Slot{user.phone, TEXT_SLOT_WIDTH}
                  << input::Slot{user.address, TEXT_SLOT_WIDTH};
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

    // Проверка ID, логинов, ролей и миграция plaintext-паролей старого файла на хеши
    bool migrated = false;
    std::set<int> user_ids;
    std::set<String> user_logins;
    for (auto& user : users)
    {
        validation::check_int(user.get_id(), 1, MAX_TEXT_ID, String("идентификатор аккаунта"));
        if (!user_ids.insert(user.get_id()).second)
            throw ErrorFile(ErrorCode::FileRead, "Повторяющийся идентификатор аккаунта");
        if (!user_logins.insert(user.get_login()).second)
            throw ErrorFile(ErrorCode::FileRead, "Повторяющийся логин аккаунта");

        const int role = static_cast<int>(user.get_role());
        if (role != static_cast<int>(Role::Buyer) && role != static_cast<int>(Role::Administrator))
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
User register_user(std::vector<User>& users, const String& login, const String& password)
{
    if (find_user_by_login(users, login))
        throw ContainerError(ErrorCode::ValueOutOfRange, "Логин уже занят", next_user_id(users));

    User user(next_user_id(users), login, password, Role::Buyer);
    users.push_back(user);
    return user;
}

// Свободный идентификатор аккаунта
int next_user_id(const std::vector<User>& users)
{
    int max_id = 0;
    for (const auto& user : users)
        max_id = std::max(max_id, user.get_id());
    validation::check_int(max_id, 0, MAX_TEXT_ID - 1, String("идентификатор аккаунта"));
    return max_id + 1;
}

// Сохранение аккаунтов в users.txt
void save_users(const String& directory, const std::vector<User>& users) { TextFile<User>(directory + "/users.txt").save(users); }
const String& User::get_phone() const { return phone; }
const String& User::get_address() const { return address; }
