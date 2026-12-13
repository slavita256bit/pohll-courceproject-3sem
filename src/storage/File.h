#pragma once
#include "../containers/String.h"
#include "../errors/ErrorFile.h"
#include <fstream>

class File
{
private:
    String path;                                             // Путь к файлу

protected:
    std::fstream open(const String& target, std::ios::openmode access) const;  // Открытие файла; ошибка -- ErrorFile

public:
    explicit File(const String& path) : path(path) {}
    virtual ~File();

    const String& get_path() const;                          // Получение пути к файлу

    static void finish_write(std::fstream& stream);          // Закрытие и проверка после записи
    static void replace(const String& from, const String& to);  // Замена целевого файла записанным временным
    static void create_directories(const String& path);      // Создание каталогов по пути
};
