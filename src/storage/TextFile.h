#pragma once
#include "File.h"
#include <vector>

// Текстовый файл записей типа T через operator>> и operator<< записи
template<typename T>
class TextFile : public File
{
public:
    explicit TextFile(const String& path) : File(path) {}

    std::vector<T> load() const;                             // Загрузка списка записей
    void save(const std::vector<T>& records) const;          // Сохранение списка записей напрямую в целевой файл
};

#include "TextFile.tpp"
