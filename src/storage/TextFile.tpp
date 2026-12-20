#pragma once
#include "TextFile.h"

// Загрузка списка текстовых записей
template<typename T>
std::vector<T> TextFile<T>::load() const
{
    auto stream = open(this->get_path(), std::ios::in);
    std::vector<T> records;
    while (stream.peek() != std::char_traits<char>::eof())
    {
        T record{};
        static_cast<std::istream&>(stream) >> record;
        if (stream.fail())
            throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения текстовой записи");
        records.push_back(std::move(record));

        if (stream.peek() == '\n')
            stream.get();
        else if (stream.peek() != std::char_traits<char>::eof())
            throw ErrorFile(ErrorCode::FileRead, "Лишние данные после текстовой записи");
    }
    if (stream.bad())
        throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения файла");

    return records;
}

// Сохранение списка записей напрямую в целевой файл
template<typename T>
void TextFile<T>::save(const std::vector<T>& records) const
{
    auto stream = open(this->get_path(), std::ios::out | std::ios::trunc);
    for (const auto& record : records)
    {
        static_cast<std::ostream&>(stream) << record << '\n';
        if (stream.fail())
            throw ErrorFile(ErrorCode::FileWrite, "Ошибка записи текстовой строки");
    }
    finish_write(stream);
}
