#pragma once
#include "../containers/String.h"

// Блокировка lock-файла на время операции чтения/записи данных (flock, Linux):
// несколько экземпляров приложения не портят файлы одновременно
class FileLock
{
private:
    int fd = -1;                                             // Дескриптор lock-файла

public:
    explicit FileLock(const String& lock_path);              // Ждёт освобождения и занимает lock-файл
    ~FileLock();

    FileLock(const FileLock&) = delete;
    FileLock& operator=(const FileLock&) = delete;
};
