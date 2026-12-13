#pragma once
#include "../containers/String.h"

// Первый запуск: создание всех файлов данных, которых ещё нет (вызывается под блокировкой каталога).
// users.txt -- единственный аккаунт администратора admin/admin; каталог -- демонстрационный; остальные файлы пустые
void initialize_data(const String& directory);
