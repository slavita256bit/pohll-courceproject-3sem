#pragma once
#include "../containers/String.h"

#define MIN_LOGIN_LENGTH 3
#define MIN_PASSWORD_LENGTH 4
#define MIN_RATING 1
#define MAX_RATING 5
#define MAX_TEXT_ID 999999
#define MAX_CATEGORY_NAME_LENGTH 24
#define MAX_CATEGORY_PROPERTIES 99

// Централизованная проверка полей модели. Ошибки -- InputError для верхнего обработчика Qt.
namespace validation
{
    void check_text(const String& value, const String& field, int max_length = MAX_LENGTH);  // Непустой текст до max_length символов
    void check_login(const String& login);                             // Логин: латиница, цифры, '_' и '-'
    void check_password(const String& password);                       // Пароль от 4 символов
    void check_brand(const String& brand);                             // Марка: латинские буквы, цифры и дефис
    void check_int(int value, int min, int max, const String& field);  // Целое в диапазоне
    void check_price(int price);                                       // Цена в копейках больше нуля
    void check_quantity(int quantity);                                 // Остаток не отрицательный
    void check_rating(int rating);                                     // Оценка от 1 до 5
}
