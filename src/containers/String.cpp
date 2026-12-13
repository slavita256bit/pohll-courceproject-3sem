    #include "String.h"
#include <algorithm>
#include <iterator>

// Выделение памяти под строку длины new_length
void String::allocate(int new_length)
{
    this->data = new char[new_length + 1]{};
    this->byte_length = new_length;
}

// Число символов UTF-8 (не байтов)
int String::length() const
{
    int count = 0;
    for (int i = 0; i < this->byte_length; i++)
    {
        if ((static_cast<unsigned char>(this->data[i]) & 0xC0) != 0x80)
            count++;
    }

    return count;
}

// Латинские буквы, цифры и дефис, хотя бы одна буква
bool String::is_english() const
{
    bool has_letter = false;
    for (int i = 0; i < this->byte_length; i++)
    {
        char ch = this->data[i];
        if (std::isdigit(static_cast<unsigned char>(ch)) || ch == '-')
            continue;

        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')))
            return false;

        has_letter = true;
    }

    return has_letter;
}

// Оператор присваивания
String& String::operator=(const String& other)
{
    if (this != &other)
    {
        char* new_data = new char[other.byte_length + 1]{};
        if (other.byte_length > 0)
            std::copy(other.begin(), other.end(), new_data);
        delete[] this->data;
        this->data = new_data;
        this->byte_length = other.byte_length;
    }

    return *this;
}

// Удаление всех вхождений other из строки
String String::operator-(const String& other) const
{
    if (this->byte_length == 0 || other.byte_length == 0)
        return *this;

    const char* text_end = this->end();

    String result(this->byte_length);
    char* result_end = result.begin();

    const char* current = this->begin();
    const char* match;
    do
    {
        match = std::search(current, text_end, other.begin(), other.end());
        result_end = std::copy(current, match, result_end);
        if (match != text_end)
            current = match + other.byte_length;
    }
    while (match != text_end);
    *result_end = '\0';

    result.byte_length = static_cast<int>(result_end - result.begin());
    return result;
}

// Добавление other к строке
String& String::operator+=(const String& other)
{
    int new_length = this->byte_length + other.byte_length;
    char* new_data = new char[new_length + 1]{};

    if (this->byte_length > 0)
        std::copy(this->begin(), this->end(), new_data);
    if (other.byte_length > 0)
        std::copy(other.begin(), other.end(), new_data + this->byte_length);

    delete[] this->data;
    this->data = new_data;
    this->byte_length = new_length;

    return *this;
}

// Увеличение последнего символа
String& String::operator++()
{
    if (this->byte_length == 0)
        return *this;

    std::reverse_iterator rbegin(this->end());
    std::reverse_iterator rend(this->begin());

    auto it = std::find_if_not(rbegin, rend, is_z);
    std::fill(rbegin, it, 'a');

    if (it != rend)
        ++(*it);

    return *this;
}

String String::operator++(int)
{
    String old(*this);
    ++(*this);
    return old;
}

// Уменьшение последнего символа
String& String::operator--()
{
    if (this->byte_length == 0)
        return *this;

    std::reverse_iterator rbegin(this->end());
    std::reverse_iterator rend(this->begin());

    auto it = std::find_if_not(rbegin, rend, is_a);
    std::fill(rbegin, it, 'z');

    if (it != rend)
        --(*it);

    return *this;
}

String String::operator--(int)
{
    String old(*this);
    --(*this);
    return old;
}

// Получение подстроки длины count с индекса from
String String::operator()(int from, int count) const
{
    String result(count);
    if (count > 0)
        std::copy_n(this->begin() + from, count, result.begin());
    return result;
}

// Сложение строк
String operator+(const String& a, const String& b)
{
    String result(a);
    result += b;
    return result;
}

// Сравнение строк
bool operator<(const String& a, const String& b)
{
    if (a.byte_length == 0 || b.byte_length == 0)
        return a.byte_length < b.byte_length;

    return std::ranges::lexicographical_compare(a, b);
}

// Ввод текстовой колонки фиксированной ширины: пропуск одного разделителя-пробела,
// затем ровно MAX_LENGTH байт; пробелы справа отбрасываются (пустое поле -- одни пробелы)
std::istream& operator>>(std::istream& stream, String& s)
{
    stream.ignore(1);                                    // разделитель перед полем
    char buffer[MAX_LENGTH];
    stream.read(buffer, MAX_LENGTH);
    if (stream.gcount() != MAX_LENGTH)
    {
        stream.setstate(std::ios::failbit);
        return stream;
    }

    int length = MAX_LENGTH;
    while (length > 0 && buffer[length - 1] == ' ')
        length--;
    String value(length);
    if (length > 0)
        std::copy_n(buffer, length, value.begin());
    s = std::move(value);
    return stream;
}

// Вывод текстовой колонки фиксированной ширины MAX_LENGTH байт (как в лабе табличка:
// колонка дополняется пробелами, длиннее -- усекается; разделитель полей -- один пробел)
std::ostream& operator<<(std::ostream& stream, const String& s)
{
    const int length = std::min(s.byte_length, MAX_LENGTH);
    if (length > 0)
        stream.write(s.data, length);
    for (int i = length; i < MAX_LENGTH; i++)
        stream << ' ';
    return stream;
}

// Длина строки в байтах
int String::get_length() const { return this->byte_length; }
// То же, что length()
int String::size() const { return length(); }

// Начало строки
char* String::begin() { return this->data; }
// Конец строки
char* String::end() { return this->data + this->byte_length; }

// Начало строки для чтения
const char* String::begin() const { return this->data; }
// Конец строки для чтения
const char* String::end() const { return this->data + this->byte_length; }

// Получение символа по индексу
char& String::operator[](int i) { return this->data[i]; }
// Чтение символа по индексу
const char& String::operator[](int i) const { return this->data[i]; }

// Равенство строк
bool operator==(const String& a, const String& b) { return a.byte_length == b.byte_length && (a.byte_length == 0 || std::equal(a.begin(), a.end(), b.begin())); }
// Неравенство строк
bool operator!=(const String& a, const String& b) { return !(a == b); }

// Форматирование строки
std::format_context::iterator std::formatter<String>::format(const String& value, std::format_context& ctx) const { return std::formatter<std::string_view>::format(std::string_view(value.data ? value.data : ""), ctx); }

bool String::is_a(char c) { return c == 'a'; }
bool String::is_z(char c) { return c == 'z'; }

String operator+(const String& a, const char* b) { return a + String(b); }
String operator+(const char* a, const String& b) { return String(a) + b; }

bool operator>(const String& a, const String& b) { return b < a; }
bool operator<=(const String& a, const String& b) { return !(a > b); }
bool operator>=(const String& a, const String& b) { return !(a < b); }

String::~String() { delete[] this->data; }
