#pragma once
#include "../containers/String.h"
#include <fstream>
#include <istream>
#include <ostream>

#define MAX_TEXT_BYTES 4096
#define ID_SLOT_WIDTH 6
#define CATEGORY_NAME_SLOT_WIDTH 24
#define PROPERTY_NAME_SLOT_WIDTH 24
#define TEXT_SLOT_WIDTH MAX_LENGTH
#define PROPERTY_COUNT_SLOT_WIDTH 2
#define FLAG_SLOT_WIDTH 1
#define QUANTITY_SLOT_WIDTH 10
#define COLUMN_GAP_WIDTH 1

// Общий ввод/вывод: текстовые слоты и бинарные потоковые операторы.
// Потоковые ошибки -- здесь и в слое File; доменные проверки -- в модели.
class Input final
{
public:
    // Поле фиксированной ширины и разделитель колонки в один пробел
    template<typename T>
    class Slot
    {
    public:
        Slot(T& value, int width) : value(value), width(width) {}

        T& value;
        int width;
    };

    // Пометка потока ошибкой; возвращает поток для кратких return fail(stream)
    template<typename Stream>
    static Stream& fail(Stream& stream)
    {
        stream.setstate(std::ios::failbit);
        return stream;
    }

    static std::istream& read_slot(std::istream& stream, int& value, int width);
    static std::istream& read_slot(std::istream& stream, String& value, int width);
    static std::ostream& write_slot(std::ostream& stream, int value, int width);
    static std::ostream& write_slot(std::ostream& stream, const String& value, int width);

    // Бинарная запись строки: длина в байтах и символы
    static std::ostream& write_string(std::ostream& stream, const String& text);
    static std::istream& read_string(std::istream& stream, String& text);

    // Бинарные число и контейнеры -- шаблоны, определения в input.tpp
    template<typename T>
    static std::ostream& write_number(std::ostream& stream, const T& value);

    template<typename T>
    static std::istream& read_number(std::istream& stream, T& value);
};

// Бинарные операторы выбираются для fstream; текстовые остаются для istream/ostream.
std::fstream& operator>>(std::fstream& stream, String& value);
std::fstream& operator<<(std::fstream& stream, const String& value);

#include "input.tpp"
