#pragma once

// Загрузка списка текстовых записей
template<typename T>
std::vector<T> TextFile<T>::load() const
{
    auto stream = open(this->get_path(), std::ios::in);
    std::vector<T> records;
    while (true)
    {
        stream >> std::ws;
        if (stream.peek() == std::char_traits<char>::eof())
            break;

        T record{};
        stream >> record;
        if (stream.fail())
            throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения текстовой записи");
        records.push_back(std::move(record));
    }
    if (stream.bad())
        throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения файла");

    return records;
}

// Сохранение списка записей: запись во временный файл и замена целевого
template<typename T>
void TextFile<T>::save(const std::vector<T>& records) const
{
    const String temp = this->get_path() + ".tmp";
    {
        auto stream = open(temp, std::ios::out | std::ios::trunc);
        for (const auto& record : records)
        {
            stream << record << '\n';
            if (stream.fail())
                throw ErrorFile(ErrorCode::FileWrite, "Ошибка записи текстовой строки");
        }
        finish_write(stream);
    }
    replace(temp, this->get_path());
}
