#pragma once
#include "../containers/String.h"
#include "../errors/ErrorFile.h"
#include <fstream>
#include <utility>

class File
{
private:
    String path;                                             // Путь к файлу

protected:
    std::fstream open(const String& target, std::ios::openmode access) const;  // Открытие файла; ошибка -- ErrorFile

public:
    explicit File(String path) : path(std::move(path)) {}
    virtual ~File();

    const String& get_path() const;                          // Получение пути к файлу

    static void finish_write(std::fstream& stream);          // Закрытие и проверка после записи
    static void create_directories(const String& path);      // Создание каталогов по пути
};
