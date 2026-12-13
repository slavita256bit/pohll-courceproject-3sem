// Перегенерация демонстрационного каталога отдельно от приложения:
//   sample-catalog [каталог данных]   (по умолчанию data)
// В CLion — run configuration для цели sample-catalog; вручную:
//   c++ -std=c++23 -Isrc examples/sample_catalog.cpp <модельные исходники как у algorithms.cpp> -o sample-catalog
#include "model/catalog/Catalog.h"
#include "model/catalog/SampleCatalog.h"
#include "storage/File.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    const String directory = argc > 1 ? String(argv[1]) : String("data");
    File::create_directories(directory);

    Catalog catalog;
    build_sample_catalog(catalog);
    catalog.save(directory);

    std::cout << "Демонстрационный каталог сохранён в " << std::string(directory.begin(), directory.end())
              << ": категорий " << catalog.get_categories().size() << std::endl;
    return 0;
}
