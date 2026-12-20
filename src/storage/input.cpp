#include "input.h"
#include "../containers/Utf8.h"
#include <algorithm>
#include <format>
#include <limits>

namespace input_helpers
{
    std::istream& read_gap(std::istream& stream)
    {
        for (int i = 0; i < COLUMN_GAP_WIDTH; i++)
        {
            char ch = 0;
            stream.get(ch);
            if (!stream)
                return stream;
            if (ch != ' ')
                return Input::fail(stream);
        }
        return stream;
    }

    std::ostream& write_gap(std::ostream& stream)
    {
        for (int i = 0; i < COLUMN_GAP_WIDTH; i++)
            stream.put(' ');
        return stream;
    }
}

// Чтение числа из слота фиксированной ширины и разделителя колонки
std::istream& Input::read_slot(std::istream& stream, int& value, int width)
{
    if (width <= 0 || width > 10)
        return fail(stream);

    long long result = 0;
    bool started = false;
    bool finished = false;
    for (int i = 0; i < width; i++)
    {
        char ch = 0;
        stream.get(ch);
        if (!stream)
            return stream;
        if (ch == ' ')
        {
            if (started)
                finished = true;
            continue;
        }
        if (finished || ch < '0' || ch > '9')
            return fail(stream);

        started = true;
        result = result * 10 + (ch - '0');
    }

    if (!started || result > std::numeric_limits<int>::max())
        return fail(stream);

    value = static_cast<int>(result);
    return input_helpers::read_gap(stream);
}

// Запись числа по левому краю слота и разделитель колонки
std::ostream& Input::write_slot(std::ostream& stream, int value, int width)
{
    if (width <= 0 || width > 10)
        return fail(stream);

    long long limit = 1;
    for (int i = 0; i < width; i++)
        limit *= 10;
    if (value < 0 || static_cast<long long>(value) >= limit)
        return fail(stream);

    stream << std::format("{:<{}}", value, width);
    return input_helpers::write_gap(stream);
}

// Чтение строки из UTF-8-слота и разделителя колонки
std::istream& Input::read_slot(std::istream& stream, String& value, int width)
{
    if (width <= 0 || width > MAX_LENGTH)
        return fail(stream);

    char buffer[MAX_LENGTH * 4 + 1]{};
    int bytes = 0;
    int characters = 0;
    int continuation = 0;
    while (characters < width || continuation > 0)
    {
        if (bytes >= MAX_LENGTH * 4)
            return fail(stream);

        char ch = 0;
        stream.get(ch);
        if (!stream)
            return stream;
        buffer[bytes++] = ch;
        const auto byte = static_cast<unsigned char>(ch);
        if (continuation > 0)
        {
            if (!utf8::is_continuation(byte))
                return fail(stream);
            continuation--;
            continue;
        }

        if (utf8::is_continuation(byte))
            return fail(stream);
        characters++;
        continuation = utf8::code_point_bytes(byte) - 1;
        if (continuation < 0)
            return fail(stream);
    }

    int length = bytes;
    while (length > 0 && buffer[length - 1] == ' ')
        length--;
    String result(length);
    if (length > 0)
        std::copy_n(buffer, length, result.begin());
    input_helpers::read_gap(stream);
    if (stream)
        value = std::move(result);
    return stream;
}

// Запись строки с дополнением слота пробелами и разделителем колонки
std::ostream& Input::write_slot(std::ostream& stream, const String& value, int width)
{
    const int length = value.length();
    if (width <= 0 || width > MAX_LENGTH || length > width)
        return fail(stream);

    stream << std::format("{}", value);
    for (int i = length; i < width; i++)
        stream.put(' ');
    return input_helpers::write_gap(stream);
}

// Бинарная запись строки: длина и символы
std::ostream& Input::write_string(std::ostream& stream, const String& text)
{
    if (text.get_length() < 0 || text.get_length() > MAX_TEXT_BYTES)
        return fail(stream);

    write_number(stream, text.get_length());
    if (text.get_length() > 0)
        stream.write(text.begin(), text.get_length());
    return stream;
}

std::istream& Input::read_string(std::istream& stream, String& text)
{
    int length = 0;
    read_number(stream, length);
    if (length < 0 || length > MAX_TEXT_BYTES)
        return fail(stream);
    if (!stream)
        return stream;

    String value(length);
    if (length > 0)
        stream.read(value.begin(), length);
    if (stream)
        text = std::move(value);
    return stream;
}

std::fstream& operator<<(std::fstream& stream, const String& value)
{
    Input::write_string(stream, value);
    return stream;
}

std::fstream& operator>>(std::fstream& stream, String& value)
{
    Input::read_string(stream, value);
    return stream;
}
