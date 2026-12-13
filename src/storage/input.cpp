#include "input.h"

namespace input
{
    // Бинарная запись строки: длина и символы
    std::ostream& write_binary(std::ostream& stream, const String& text)
    {
        write_number(stream, text.get_length());
        if (text.get_length() > 0)
            stream.write(text.begin(), text.get_length());
        return stream;
    }

    std::istream& read_binary(std::istream& stream, String& text)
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
        text = std::move(value);
        return stream;
    }

    void write_field(std::ostream& stream, const String& value) { write_binary(stream, value); }

    void read_field(std::istream& stream, String& value) { read_binary(stream, value); }
}
