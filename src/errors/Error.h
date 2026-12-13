#pragma once
#include <algorithm>
#include <cstring>
#include <exception>

#define ERROR_MESSAGE_LENGTH 80

enum class ErrorCode
{
    ValueOutOfRange = 1, InvalidBrand, TextTooLong, InvalidField, EmptyValue,
    InvalidIndex = 201, NullObject, ObjectNotFound,
    FileOpen = 301, FileRead, FileWrite
};

class Error : public std::exception
{
private:
    int code = 0;                                            // Числовой код ошибки
    char text[ERROR_MESSAGE_LENGTH]{};                       // Текст сообщения

public:
    Error(ErrorCode code, const char* text) : code(static_cast<int>(code))
    {
        auto length = std::strlen(text);
        if (length >= sizeof(this->text))
        {
            std::copy_n("Сообщение слишком длинное", sizeof("Сообщение слишком длинное"), this->text);
            return;
        }

        std::copy_n(text, length + 1, this->text);
    }

    int get_code() const;                                    // Получение кода ошибки
    const char* message() const noexcept;                    // Текст сообщения
};
