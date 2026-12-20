#include "input.h"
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
            {
                stream.setstate(std::ios::failbit);
                return stream;
            }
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

namespace input
{
    // Чтение числа из слота фиксированной ширины и разделителя колонки
    std::istream& read_slot(std::istream& stream, int& value, int width)
    {
        if (width <= 0 || width > 10)
        {
            stream.setstate(std::ios::failbit);
            return stream;
        }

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
            {
                stream.setstate(std::ios::failbit);
                return stream;
            }

            started = true;
            result = result * 10 + (ch - '0');
        }

        if (!started || result > std::numeric_limits<int>::max())
        {
            stream.setstate(std::ios::failbit);
            return stream;
        }

        value = static_cast<int>(result);
        return input_helpers::read_gap(stream);
    }

    // Запись числа по левому краю слота и разделитель колонки
    std::ostream& write_slot(std::ostream& stream, int value, int width)
    {
        if (width <= 0 || width > 10)
        {
            stream.setstate(std::ios::failbit);
            return stream;
        }

        long long limit = 1;
        for (int i = 0; i < width; i++)
            limit *= 10;
        if (value < 0 || static_cast<long long>(value) >= limit)
        {
            stream.setstate(std::ios::failbit);
            return stream;
        }

        stream << std::format("{:<{}}", value, width);
        return input_helpers::write_gap(stream);
    }

    // Чтение строки из UTF-8-слота и разделителя колонки
    std::istream& read_slot(std::istream& stream, String& value, int width)
    {
        if (width <= 0 || width > MAX_LENGTH)
        {
            stream.setstate(std::ios::failbit);
            return stream;
        }

        char buffer[MAX_LENGTH * 4 + 1]{};
        int bytes = 0;
        int characters = 0;
        int continuation = 0;
        while (characters < width || continuation > 0)
        {
            if (bytes >= MAX_LENGTH * 4)
            {
                stream.setstate(std::ios::failbit);
                return stream;
            }

            char ch = 0;
            stream.get(ch);
            if (!stream)
                return stream;
            buffer[bytes++] = ch;
            const auto byte = static_cast<unsigned char>(ch);
            if (continuation > 0)
            {
                if ((byte & 0xC0) != 0x80)
                {
                    stream.setstate(std::ios::failbit);
                    return stream;
                }
                continuation--;
                continue;
            }

            if ((byte & 0xC0) == 0x80)
            {
                stream.setstate(std::ios::failbit);
                return stream;
            }
            characters++;
            if ((byte & 0x80) == 0)
                continuation = 0;
            else if ((byte & 0xE0) == 0xC0)
                continuation = 1;
            else if ((byte & 0xF0) == 0xE0)
                continuation = 2;
            else if ((byte & 0xF8) == 0xF0)
                continuation = 3;
            else
            {
                stream.setstate(std::ios::failbit);
                return stream;
            }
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
    std::ostream& write_slot(std::ostream& stream, const String& value, int width)
    {
        const int length = value.length();
        if (width <= 0 || width > MAX_LENGTH || length > width)
        {
            stream.setstate(std::ios::failbit);
            return stream;
        }

        stream << std::format("{}", value);
        for (int i = length; i < width; i++)
            stream.put(' ');
        return input_helpers::write_gap(stream);
    }

    // Бинарная запись строки: длина и символы
    std::ostream& write_string(std::ostream& stream, const String& text)
    {
        if (text.get_length() < 0 || text.get_length() > MAX_TEXT_BYTES)
        {
            stream.setstate(std::ios::failbit);
            return stream;
        }

        write_number(stream, text.get_length());
        if (text.get_length() > 0)
            stream.write(text.begin(), text.get_length());
        return stream;
    }

    std::istream& read_string(std::istream& stream, String& text)
    {
        int length = 0;
        read_number(stream, length);
        if (!stream.fail() && (length < 0 || length > MAX_TEXT_BYTES))
            stream.setstate(std::ios::failbit);
        if (stream.fail())
            return stream;

        String value(length);
        if (length > 0)
            stream.read(value.begin(), length);
        if (stream)
            text = std::move(value);
        return stream;
    }

}

std::fstream& operator<<(std::fstream& stream, const String& value)
{
    input::write_string(stream, value);
    return stream;
}

std::fstream& operator>>(std::fstream& stream, String& value)
{
    input::read_string(stream, value);
    return stream;
}
