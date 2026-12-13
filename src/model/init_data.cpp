#include "init_data.h"
#include "accounts/User.h"
#include "catalog/Catalog.h"
#include "catalog/SampleCatalog.h"
#include "sales/Cart.h"
#include "sales/Review.h"
#include "../storage/File.h"
#include "../storage/TextFile.h"
#include <filesystem>
#include <vector>

namespace
{
    bool file_exists(const String& path)
    {
        return std::filesystem::exists(std::filesystem::path(path.begin(), path.end()));
    }
}

// Создание файлов данных при первом запуске: существующие файлы не перезаписываются
void initialize_data(const String& directory)
{
    File::create_directories(directory);

    if (!file_exists(directory + "/users.txt"))
    {
        std::vector<User> users;
        users.push_back(User(next_user_id(users), String("admin"), String("admin"),
                            Role::Administrator, String("Администратор")));
        save_users(directory, users);
    }

    if (!file_exists(directory + "/categories.txt"))
    {
        Catalog catalog;
        build_sample_catalog(catalog);
        catalog.save(directory);
    }

    if (!file_exists(directory + "/replies.bin"))
        save_reviews(directory, std::vector<Review>{});

    const String orders_dir = directory + "/orders";
    std::error_code error;
    if (!std::filesystem::is_directory(std::filesystem::path(orders_dir.begin(), orders_dir.end()), error))
        File::create_directories(orders_dir);

    if (!file_exists(directory + "/carts.txt"))
        TextFile<CartItem>(directory + "/carts.txt").save(std::vector<CartItem>{});
}
