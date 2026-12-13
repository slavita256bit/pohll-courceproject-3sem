#include "ui/MainWindow.h"
#include "ui/auth.h"
#include "ui/qt_convert.h"
#include "model/accounts/User.h"
#include "model/init_data.h"
#include "storage/File.h"
#include "storage/FileLock.h"
#include "errors/Error.h"
#include "errors/ErrorFile.h"
#include <QApplication>
#include <QMessageBox>
#include <exception>
#include <vector>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Маркетплейс"));

    try
    {
        const String directory = app_data_directory();
        File::create_directories(directory);
        std::vector<User> users;
        {
            // Создание файлов данных при первом запуске и чтение users.txt -- под блокировкой (несколько экземпляров)
            FileLock lock(directory + "/.lock");
            initialize_data(directory);
            load_users(directory, users);
            if (users.empty())
            {
                // Файл есть, но пуст: без аккаунтов вход невозможен
                throw ErrorFile(ErrorCode::FileRead, "В users.txt нет ни одного пользователя");
            }
        }

        // Без входа приложение не открывается
        User current;
        if (!authenticate(users, current, nullptr))
            return 0;

        MainWindow window(current, users);
        window.show();
        return app.exec();
    }
    catch (const Error& error)
    {
        QMessageBox::critical(nullptr, QStringLiteral("Ошибка %1").arg(error.get_code()),
                              QString::fromUtf8(error.message()));
    }
    catch (const std::exception& error)
    {
        QMessageBox::critical(nullptr, QStringLiteral("Ошибка запуска"), QString::fromUtf8(error.what()));
    }

    return 1;
}
