#pragma once
#include "../containers/String.h"

// Первый запуск: создание всех файлов данных, которых ещё нет.
// users.txt -- единственный аккаунт администратора admin/admin; каталог -- демонстрационный; остальные файлы пустые
void initialize_data(const String& directory);
