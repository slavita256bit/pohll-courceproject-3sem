#pragma once
#include <iostream>
#include <algorithm>
#include <utility>
#include <format>
#include <string_view>

/*
Лабораторная работа 2 | Перегрузка операций

Реализовать класс String для работы со строками символов

конструктор без параметров
конструктор с параметрами
конструктор копирования

Перегрузить операции:
оператор присваивания
+ конкатенация строк (3 перегрузки: String+String, String + const char*, const char* + String)
- вычитание строк
+= добавление к строке строки
++ увеличение последнего символа
-- уменьшение последнего символа
<
>
>=
<=
[] взятие индекса class method
()(int, int) выделение подстроки из строки
<< >> перегрузка ввода/вывода

Пример: d = "БГУИР" + a + b + c + "ФКСИС", где a, b, c - объекты String
=> отдельно const + объект, объект + const и объект + const char*
*/

#define MAX_LENGTH 80

class String
{
private:
    int byte_length = 0;                         // Длина строки
    char* data = nullptr;                        // Массив символов

    void allocate(int new_length);               // Выделение памяти под строку длины new_length

    static bool is_a(char c);                    // Проверка символа на 'a' (для переноса в operator--)
    static bool is_z(char c);                    // Проверка символа на 'z' (для переноса в operator++)

public:
    String() : String("") {}
    String(const char* str)
    {
        auto new_length = static_cast<int>(std::char_traits<char>::length(str ? str : ""));

        allocate(new_length);
        if (new_length > 0)
            std::copy_n(str, new_length, this->data);
    }

    explicit String(int new_length)                                                                 // Конструктор пустой строки заданной длины
    {
        allocate(new_length);
    }

    String(const String& copy) : String(copy.byte_length)                                                 // Конструктор копирования
    {
        if (copy.byte_length > 0)
            std::copy(copy.begin(), copy.end(), this->begin());
    }

    String(String&& other) noexcept                                                                 // Конструктор перемещения
        : byte_length(std::exchange(other.byte_length, 0)), data(std::exchange(other.data, nullptr)) {}

    String& operator=(const String& other);                                                         // Оператор присваивания
    String& operator=(String&& other) noexcept;                                                     // Перемещающее присваивание

    int get_length() const;                                                                         // Длина строки в байтах
    int length() const;                                                                             // Число символов UTF-8 (не байтов)
    int size() const;                                                                               // То же, что length()
    bool is_english() const;                                                                        // Латинские буквы, цифры и дефис, есть буква
    char* begin();                                                                                  // Начало строки
    char* end();                                                                                    // Конец строки
    const char* begin() const;                                                                      // Начало строки для чтения
    const char* end() const;                                                                        // Конец строки для чтения

    String operator-(const String& other) const;                                                    // Удаление всех вхождений other из строки
    String& operator+=(const String& other);                                                        // Добавление other к строке

    String& operator++();                                                                           // Увеличение последнего символа
    String operator++(int);                                                                         // Увеличение последнего символа
    String& operator--();                                                                           // Уменьшение последнего символа
    String operator--(int);                                                                         // Уменьшение последнего символа

    char& operator[](int i);                                                                        // Получение символа по индексу
    const char& operator[](int i) const;                                                            // Чтение символа по индексу
    String operator()(int from, int count) const;                                                   // Получение подстроки длины count с индекса from

    ~String();                                                                                      // Освобождение массива символов

    friend String operator+(const String& a, const String& b);                                      // Сложение строк
    friend String operator+(const String& a, const char* b);                                        // Сложение строк
    friend String operator+(const char* a, const String& b);                                        // Сложение строк

    friend bool operator==(const String& a, const String& b);                                       // Равенство строк
    friend bool operator!=(const String& a, const String& b);                                       // Неравенство строк
    friend bool operator<(const String& a, const String& b);                                        // Сравнение строк
    friend bool operator>(const String& a, const String& b);                                        // Сравнение строк
    friend bool operator<=(const String& a, const String& b);                                       // Сравнение строк
    friend bool operator>=(const String& a, const String& b);                                       // Сравнение строк

    friend std::istream& operator>>(std::istream& stream, String& s);                               // Ввод строки
    friend std::ostream& operator<<(std::ostream& stream, const String& s);                         // Вывод строки

    friend struct std::formatter<String>;                                                           // Доступ форматтера к строке
};

template<>
struct std::formatter<String> : std::formatter<std::string_view>
{
    std::format_context::iterator format(const String& value, std::format_context& ctx) const;      // Форматирование строки
};
