#include "validation.h"
#include "../errors/InputError.h"
#include <algorithm>
#include <cctype>
#include <cmath>

namespace validation
{
    // Непустой текст до max_length символов
    void check_text(const String& value, const String& field, int max_length)
    {
        if (value.length() == 0)
            throw InputError(ErrorCode::EmptyValue, "Поле не должно быть пустым", field);
        if (value.length() > max_length)
            throw InputError(ErrorCode::TextTooLong, "Превышена допустимая длина текста", field);
    }

    // Логин из латинских букв, цифр, '_' и '-'
    void check_login(const String& login)
    {
        if (login.length() < MIN_LOGIN_LENGTH || login.length() > MAX_LENGTH)
            throw InputError(ErrorCode::ValueOutOfRange, "Логин от 3 до 80 символов", "логин");

        const auto is_letter = [](char ch)
        {
            return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        };
        const auto is_allowed = [&is_letter](char ch)
        {
            return is_letter(ch) || std::isdigit(static_cast<unsigned char>(ch))
                || ch == '-' || ch == '_';
        };
        if (!std::ranges::all_of(login, is_allowed) || !std::ranges::any_of(login, is_letter) || login[0] == '-')
            throw InputError(ErrorCode::InvalidField, "Нужен логин из латинских букв, цифр, '_' и '-'", "логин");
    }

    // Пароль от 4 символов
    void check_password(const String& password)
    {
        if (password.length() < MIN_PASSWORD_LENGTH || password.length() > MAX_LENGTH)
            throw InputError(ErrorCode::ValueOutOfRange, "Пароль от 4 до 80 символов", "пароль");
    }

    // Марка с латинскими буквами
    void check_brand(const String& brand)
    {
        if (brand.length() > MAX_LENGTH)
            throw InputError(ErrorCode::TextTooLong, "Марка длиннее 80 символов", "марка");

        if (!brand.is_english())
            throw InputError(ErrorCode::InvalidBrand, "Нужна марка с латинскими буквами", "марка");
    }

    // Целое в диапазоне
    void check_int(int value, int min, int max, const String& field)
    {
        if (value < min || value > max)
            throw InputError(ErrorCode::ValueOutOfRange, "Значение вне диапазона", field);
    }


    // Цена в копейках больше нуля
    void check_price(int price)
    {
        check_int(price, 1, 1000000000, "цена");
    }

    // Остаток не отрицательный
    void check_quantity(int quantity)
    {
        check_int(quantity, 0, 1000000000, "остаток");
    }

    // Оценка от 1 до 5
    void check_rating(int rating)
    {
        check_int(rating, MIN_RATING, MAX_RATING, "оценка");
    }
}
