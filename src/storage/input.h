#pragma once
#include "../containers/String.h"
#include <istream>
#include <map>
#include <set>
#include <ostream>
#include <type_traits>
#include <vector>

#define MAX_TEXT_BYTES 4096

// Общий ввод/вывод: текстовые/бинарные примитивы и универсальные поля записей.
// Проверки потока -- здесь и в слое File; в кодеках записей их нет.
namespace input
{
    // Текстовый список записей с operator<<
    template<typename T>
    std::ostream& write_text_list(std::ostream& stream, const std::vector<T>& values)
    {
        stream << values.size();
        for (const auto& value : values)
            stream << ' ' << value;
        return stream;
    }

    template<typename T>
    std::istream& read_text_list(std::istream& stream, std::vector<T>& values)
    {
        int count = 0;
        stream >> count;
        if (!stream.fail() && count < 0)
            stream.setstate(std::ios::failbit);
        values.clear();
        for (int i = 0; i < count && stream; i++)
        {
            if (stream.peek() != ' ')                       // разделитель полей -- один пробел
            {
                stream.setstate(std::ios::failbit);
                break;
            }
            T value{};
            stream >> value;
            values.push_back(std::move(value));
        }
        return stream;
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

    template<typename K, typename V, typename C, typename A>
    std::ostream& write_field(std::ostream& stream, const std::map<K, V, C, A>& values)
    {
        write_number(stream, static_cast<int>(values.size()));
        for (const auto& [key, value] : values)
        {
            write_field(stream, key);
            write_field(stream, value);
        }
        return stream;
    }

    template<typename T, typename C, typename A>
    std::ostream& write_field(std::ostream& stream, const std::set<T, C, A>& values)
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

    template<typename K, typename V, typename C, typename A>
    std::istream& read_field(std::istream& stream, std::map<K, V, C, A>& values)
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

    template<typename T, typename C, typename A>
    std::istream& read_field(std::istream& stream, std::set<T, C, A>& values)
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
