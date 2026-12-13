#pragma once
#include <QCoreApplication>
#include <QLocale>
#include <QString>
#include "../containers/String.h"

// Преобразование строк Qt в модель и обратно на границе интерфейса
String to_model(const QString& text);
QString to_qt(const String& text);

// Каталог данных рядом с исполняемым файлом
String app_data_directory();

// Цена в копейках для вывода
QString format_price(int price);
