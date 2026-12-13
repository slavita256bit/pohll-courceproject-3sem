#include "File.h"

File::~File() = default;
#include <filesystem>

// Открытие файла
std::fstream File::open(const String& target, std::ios::openmode access) const
{
    std::fstream stream(target.begin(), access);
    if (stream.fail())
        throw ErrorFile(ErrorCode::FileOpen, "Не удалось открыть файл");
    return stream;
}

// Завершение записи
void File::finish_write(std::fstream& stream)
{
    stream.close();
    if (stream.fail())
        throw ErrorFile(ErrorCode::FileWrite, "Не удалось записать файл");
}

// Замена целевого файла записанным временным
void File::replace(const String& from, const String& to)
{
    std::error_code error;
    std::filesystem::rename(std::filesystem::path(from.begin(), from.end()),
                            std::filesystem::path(to.begin(), to.end()), error);
    if (error)
        throw ErrorFile(ErrorCode::FileWrite, "Не удалось заменить файл");
}

// Создание каталогов по пути
void File::create_directories(const String& path)
{
    std::error_code error;
    std::filesystem::create_directories(std::filesystem::path(path.begin(), path.end()), error);
    if (error)
        throw ErrorFile(ErrorCode::FileWrite, "Не удалось создать каталог данных");
}

// Получение пути к файлу
const String& File::get_path() const { return this->path; }
