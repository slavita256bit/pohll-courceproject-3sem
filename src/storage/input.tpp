#pragma once
#include "input.h"
#include <map>
#include <set>
#include <type_traits>
#include <utility>
#include <vector>

namespace input
{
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
    std::ostream& write_number(std::ostream& stream, const T& value)
    {
        return stream.write(reinterpret_cast<const char*>(&value), sizeof(value));
    }

    template<typename T>
    std::istream& read_number(std::istream& stream, T& value)
    {
        return stream.read(reinterpret_cast<char*>(&value), sizeof(value));
    }
}

template<typename T> requires std::is_arithmetic_v<T>
std::fstream& operator>>(std::fstream& stream, T& value)
{
    input::read_number(stream, value);
    return stream;
}

template<typename T> requires std::is_arithmetic_v<T>
std::fstream& operator<<(std::fstream& stream, const T& value)
{
    input::write_number(stream, value);
    return stream;
}

template<typename T> requires std::is_enum_v<T>
std::fstream& operator>>(std::fstream& stream, T& value)
{
    int raw = 0;
    input::read_number(stream, raw);
    value = static_cast<T>(raw);
    return stream;
}

template<typename T> requires std::is_enum_v<T>
std::fstream& operator<<(std::fstream& stream, const T& value)
{
    input::write_number(stream, static_cast<int>(value));
    return stream;
}

template<typename T>
std::fstream& operator>>(std::fstream& stream, std::vector<T>& values)
{
    int count = 0;
    stream >> count;
    if (stream.fail())
        return stream;
    if (count < 0)
    {
        stream.setstate(std::ios::failbit);
        return stream;
    }

    std::vector<T> loaded;
    for (int i = 0; i < count && stream; i++)
    {
        T value{};
        stream >> value;
        if (stream)
            loaded.push_back(std::move(value));
    }
    if (stream)
        values.swap(loaded);
    return stream;
}

template<typename T>
std::fstream& operator<<(std::fstream& stream, const std::vector<T>& values)
{
    stream << static_cast<int>(values.size());
    for (const auto& value : values)
        stream << value;
    return stream;
}

template<typename K, typename V>
std::fstream& operator>>(std::fstream& stream, std::map<K, V>& values)
{
    int count = 0;
    stream >> count;
    if (stream.fail())
        return stream;
    if (count < 0)
    {
        stream.setstate(std::ios::failbit);
        return stream;
    }

    std::map<K, V> loaded;
    for (int i = 0; i < count && stream; i++)
    {
        K key{};
        V value{};
        stream >> key >> value;
        if (stream)
            loaded.emplace(std::move(key), std::move(value));
    }
    if (stream)
        values.swap(loaded);
    return stream;
}

template<typename K, typename V>
std::fstream& operator<<(std::fstream& stream, const std::map<K, V>& values)
{
    stream << static_cast<int>(values.size());
    for (const auto& [key, value] : values)
        stream << key << value;
    return stream;
}

template<typename T>
std::fstream& operator>>(std::fstream& stream, std::set<T>& values)
{
    int count = 0;
    stream >> count;
    if (stream.fail())
        return stream;
    if (count < 0)
    {
        stream.setstate(std::ios::failbit);
        return stream;
    }

    std::set<T> loaded;
    for (int i = 0; i < count && stream; i++)
    {
        T value{};
        stream >> value;
        if (stream)
            loaded.insert(std::move(value));
    }
    if (stream)
        values.swap(loaded);
    return stream;
}

template<typename T>
std::fstream& operator<<(std::fstream& stream, const std::set<T>& values)
{
    stream << static_cast<int>(values.size());
    for (const auto& value : values)
        stream << value;
    return stream;
}
