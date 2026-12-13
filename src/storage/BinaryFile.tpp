#pragma once

// Загрузка списка бинарных записей
template<typename T>
std::vector<T> BinaryFile<T>::load() const
{
    auto stream = open(this->get_path(), std::ios::in | std::ios::binary);
    std::vector<T> records;
    while (stream.peek() != std::char_traits<char>::eof())
    {
        T record{};
        record.read_binary(stream);
        if (stream.fail())
            throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения бинарной записи");
        records.push_back(std::move(record));
    }
    if (stream.bad())
        throw ErrorFile(ErrorCode::FileRead, "Ошибка чтения файла");

    return records;
}

// Сохранение списка записей: запись во временный файл и замена целевого
template<typename T>
void BinaryFile<T>::save(const std::vector<T>& records) const
{
    const String temp = this->get_path() + ".tmp";
    {
        auto stream = open(temp, std::ios::out | std::ios::trunc | std::ios::binary);
        for (const auto& record : records)
        {
            record.write_binary(stream);
            if (stream.fail())
                throw ErrorFile(ErrorCode::FileWrite, "Ошибка записи бинарной записи");
        }
        finish_write(stream);
    }
    replace(temp, this->get_path());
}
