#pragma once
#include "../containers/String.h"
#include <istream>
#include <map>
#include <set>
#include <ostream>
#include <type_traits>
#include <vector>

#define MAX_TEXT_BYTES 4096
#define ID_SLOT_WIDTH 6
#define CATEGORY_NAME_SLOT_WIDTH 24
#define TEXT_SLOT_WIDTH MAX_LENGTH
#define PROPERTY_COUNT_SLOT_WIDTH 2
#define FLAG_SLOT_WIDTH 1
#define QUANTITY_SLOT_WIDTH 10

// Общий ввод/вывод: текстовые/бинарные примитивы и универсальные поля записей.
// Потоковые ошибки -- здесь и в слое File; доменные проверки -- в модели.
namespace input
{
    // Поле фиксированной ширины для потокового ввода и вывода
    template<typename T>
    struct Slot
    {
        T& value;
        int width;
    };

    std::istream& read_slot(std::istream& stream, int& value, int width);
    std::istream& read_slot(std::istream& stream, String& value, int width);
    std::ostream& write_slot(std::ostream& stream, int value, int width);
    std::ostream& write_slot(std::ostream& stream, const String& value, int width);

    template<typename T>
    std::istream& operator>>(std::istream& stream, Slot<T> slot)
    {
        static_assert(!std::is_const_v<T>);
        return read_slot(stream, slot.value, slot.width);
    }

    template<typename T>
    std::ostream& operator<<(std::ostream& stream, Slot<T> slot)
    {
        return write_slot(stream, slot.value, slot.width);
    }

    // Бинарная запись числа
    template<typename T>
    std::ostream& write_number(std::ostream& stream, T value)
    {
        return stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
    }

    template<typename T>
    std::istream& read_number(std::istream& stream, T& value)
    {
        return stream.read(reinterpret_cast<char*>(&value), sizeof(value));
    }

    // Бинарная запись строки: длина и символы
    std::ostream& write_binary(std::ostream& stream, const String& text);
    std::istream& read_binary(std::istream& stream, String& text);

    // Бинарное чтение и запись полей
    void write_field(std::ostream& stream, const String& value);
    void read_field(std::istream& stream, String& value);

    template<typename T> requires std::is_enum_v<T>
    std::ostream& write_field(std::ostream& stream, T value)
    {
        return write_number(stream, static_cast<int>(value));
    }

    template<typename T> requires std::is_arithmetic_v<T>
    std::ostream& write_field(std::ostream& stream, T value)
    {
        return write_number(stream, value);
    }

    template<typename T>
        requires (!std::is_arithmetic_v<T> && !std::is_enum_v<T>)
    std::ostream& write_field(std::ostream& stream, const T& value)
    {
        value.write_binary(stream);
        return stream;
    }

    template<typename T>
    std::ostream& write_field(std::ostream& stream, const std::vector<T>& values)
    {
        write_number(stream, static_cast<int>(values.size()));
        for (const auto& value : values)
            write_field(stream, value);
        return stream;
    }

    template<typename K, typename V>
    std::ostream& write_field(std::ostream& stream, const std::map<K, V>& values)
    {
        write_number(stream, static_cast<int>(values.size()));
        for (const auto& [key, value] : values)
        {
            write_field(stream, key);
            write_field(stream, value);
        }
        return stream;
    }

    template<typename T>
    std::ostream& write_field(std::ostream& stream, const std::set<T>& values)
    {
        write_number(stream, static_cast<int>(values.size()));
        for (const auto& value : values)
            write_field(stream, value);
        return stream;
    }

    template<typename... Fields>
    void write_fields(std::ostream& stream, const Fields&... fields)
    {
        (write_field(stream, fields), ...);
    }

    // Чтение поля из бинарной записи
    template<typename T> requires std::is_enum_v<T>
    std::istream& read_field(std::istream& stream, T& value)
    {
        int raw = 0;
        read_number(stream, raw);
        value = static_cast<T>(raw);
        return stream;
    }

    template<typename T> requires std::is_arithmetic_v<T>
    std::istream& read_field(std::istream& stream, T& value)
    {
        return read_number(stream, value);
    }

    template<typename T>
        requires (!std::is_arithmetic_v<T> && !std::is_enum_v<T>)
    std::istream& read_field(std::istream& stream, T& value)
    {
        value.read_binary(stream);
        return stream;
    }

    template<typename T>
    std::istream& read_field(std::istream& stream, std::vector<T>& values)
    {
        int count = 0;
        read_number(stream, count);
        if (!stream.fail() && count < 0)
            stream.setstate(std::ios::failbit);
        values.clear();
        for (int i = 0; i < count && stream; i++)
        {
            T value{};
            read_field(stream, value);
            values.push_back(std::move(value));
        }
        return stream;
    }

    template<typename K, typename V>
    std::istream& read_field(std::istream& stream, std::map<K, V>& values)
    {
        int count = 0;
        read_number(stream, count);
        if (!stream.fail() && count < 0)
            stream.setstate(std::ios::failbit);
        values.clear();
        for (int i = 0; i < count && stream; i++)
        {
            K key{};
            V value{};
            read_field(stream, key);
            read_field(stream, value);
            values.emplace(std::move(key), std::move(value));
        }
        return stream;
    }

    template<typename T>
    std::istream& read_field(std::istream& stream, std::set<T>& values)
    {
        int count = 0;
        read_number(stream, count);
        if (!stream.fail() && count < 0)
            stream.setstate(std::ios::failbit);
        values.clear();
        for (int i = 0; i < count && stream; i++)
        {
            T value{};
            read_field(stream, value);
            values.insert(std::move(value));
        }
        return stream;
    }

    template<typename... Fields>
    void read_fields(std::istream& stream, Fields&... fields)
    {
        (read_field(stream, fields), ...);
    }
}
