#include "qt_convert.h"

String to_model(const QString& text) { return String(text.toUtf8().constData()); }
QString to_qt(const String& text) { return QString::fromUtf8(text.begin(), text.get_length()); }
String app_data_directory() { return to_model(QCoreApplication::applicationDirPath() + QStringLiteral("/data")); }
QString format_price(int price) { return QLocale(QLocale::Russian, QLocale::Belarus).toString(price / 100.0, 'f', 2) + QStringLiteral(" BYN"); }
