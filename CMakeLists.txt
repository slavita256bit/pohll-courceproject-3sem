cmake_minimum_required(VERSION 3.20)
project(Marketplace LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

set(MODEL_SOURCES
    src/model/catalog/Category.cpp
    src/model/catalog/Category.h
    src/model/catalog/Catalog.cpp
    src/model/catalog/Catalog.h
    src/model/catalog/CategoryProducts.cpp
    src/model/catalog/CategoryProducts.h
    src/model/catalog/FilteredProduct.h
    src/model/catalog/FilterSettings.h
    src/model/catalog/Product.cpp
    src/model/catalog/Product.h
    src/model/catalog/ProductFilter.cpp
    src/model/catalog/ProductFilter.h
    src/model/catalog/PropertyDefinition.cpp
    src/model/catalog/PropertyDefinition.h
    src/model/catalog/PropertyValue.cpp
    src/model/catalog/PropertyValue.h
    src/model/History.cpp
    src/model/History.h
    src/model/History.tpp
    src/model/accounts/Account.cpp
    src/model/accounts/Account.h
    src/model/accounts/User.cpp
    src/model/accounts/User.h
    src/model/accounts/Buyer.cpp
    src/model/accounts/Buyer.h
    src/model/accounts/Administrator.cpp
    src/model/accounts/Administrator.h
    src/model/sales/Cart.cpp
    src/model/sales/Cart.h
    src/model/sales/Order.cpp
    src/model/sales/Order.h
    src/model/sales/Review.cpp
    src/model/sales/Review.h
    src/model/validation.cpp
    src/model/validation.h
    src/containers/String.cpp
    src/containers/String.h
    src/containers/BinaryTree.h
    src/containers/BinaryTree.tpp
    src/containers/BinaryTreeIterator.h
    src/containers/BinaryTreeIterator.tpp
    src/errors/Error.cpp
    src/errors/Error.h
    src/errors/InputError.cpp
    src/errors/InputError.h
    src/errors/ContainerError.cpp
    src/errors/ContainerError.h
    src/errors/ErrorFile.h
    src/storage/File.cpp
    src/storage/File.h
    src/storage/input.cpp
    src/storage/input.h
    src/storage/input.tpp
    src/storage/TextFile.h
    src/storage/TextFile.tpp
    src/storage/BinaryFile.h
    src/storage/BinaryFile.tpp
)

set(SAMPLE_CATALOG_SOURCES
    examples/catalog/SampleCatalog.cpp
    examples/catalog/SampleCatalog.h
)

qt_add_executable(marketplace WIN32
    src/model/init_data.cpp
    src/model/init_data.h
    src/main.cpp
    src/ui/MainWindow.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.ui
    src/ui/auth.cpp
    src/ui/auth.h
    src/ui/qt_convert.cpp
    src/ui/qt_convert.h
    src/ui/CatalogBrowser.cpp
    src/ui/CatalogBrowser.h
    src/ui/ProductCard.cpp
    src/ui/ProductCard.h
    src/ui/ProductCard.ui
    src/ui/LoginDialog.cpp
    src/ui/LoginDialog.h
    src/ui/LoginDialog.ui
    src/ui/AdminWindow.cpp
    src/ui/AdminWindow.h
    src/ui/AdminWindow.ui
    src/ui/CartDialog.cpp
    src/ui/CartDialog.h
    src/ui/CartDialog.ui
    src/ui/CategoryDialog.cpp
    src/ui/CategoryDialog.h
    src/ui/CategoryDialog.ui
    src/ui/ProductDialog.cpp
    src/ui/ProductDialog.h
    src/ui/ProductDialog.ui
    src/ui/ProductWindow.cpp
    src/ui/ProductWindow.h
    src/ui/ProductWindow.ui
    src/ui/OrdersDialog.cpp
    src/ui/OrdersDialog.h
    src/ui/OrdersDialog.ui
    src/ui/UserDialog.cpp
    src/ui/UserDialog.h
    src/ui/UserDialog.ui
    ${MODEL_SOURCES}
    ${SAMPLE_CATALOG_SOURCES}
)

target_include_directories(marketplace PRIVATE src examples/catalog)
target_link_libraries(marketplace PRIVATE Qt6::Widgets)

# Консольная утилита: перегенерация демонстрационного каталога -- sample-catalog [каталог данных]
add_executable(sample-catalog examples/catalog/sample_catalog.cpp ${MODEL_SOURCES} ${SAMPLE_CATALOG_SOURCES})
target_include_directories(sample-catalog PRIVATE src)

qt_add_resources(marketplace "catalog_theme"
    PREFIX "/"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/src/ui"
    FILES src/ui/catalog.qss
)

add_custom_target(marketplace_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/products"
        "$<TARGET_FILE_DIR:marketplace>/data/images"
    VERBATIM
)
add_dependencies(marketplace marketplace_assets)

if(MSVC)
    target_compile_options(marketplace PRIVATE /W4 /utf-8)
else()
    target_compile_options(marketplace PRIVATE -Wall -Wextra -Wpedantic)
endif()
