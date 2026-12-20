#pragma once

// Минимальный декодер UTF-8: классификация байтов и подсчёт code points.
// Общий для String::length() и чтения слотов фиксированной ширины (storage/input).
namespace utf8
{
    // Байт-продолжение code point (10xxxxxx)
    inline bool is_continuation(unsigned char byte)
    {
        return (byte & 0xC0) == 0x80;
    }

    // Число байтов в code point по ведущему байту; 0 -- недопустимый ведущий байт
    inline int code_point_bytes(unsigned char lead)
    {
        if ((lead & 0x80) == 0)
            return 1;
        if ((lead & 0xE0) == 0xC0)
            return 2;
        if ((lead & 0xF0) == 0xE0)
            return 3;
        if ((lead & 0xF8) == 0xF0)
            return 4;
        return 0;
    }

    // Число code points в строке; одиночные байты-продолжения не считаются символами
    inline int count_code_points(const char* data, int byte_length)
    {
        int count = 0;
        for (int i = 0; i < byte_length; i++)
            if (!is_continuation(static_cast<unsigned char>(data[i])))
                count++;
        return count;
    }
}
