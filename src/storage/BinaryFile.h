#pragma once
#include "File.h"
#include <vector>

// Бинарный файл записей типа T через operator>> и operator<< записи
template<typename T>
class BinaryFile : public File
{
public:
    explicit BinaryFile(const String& path) : File(path) {}

    std::vector<T> load() const;                             // Загрузка списка бинарных записей
    void save(const std::vector<T>& records) const;          // Сохранение списка записей напрямую в целевой файл
};

#include "BinaryFile.tpp"
