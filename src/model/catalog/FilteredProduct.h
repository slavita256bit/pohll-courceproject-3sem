#pragma once
#include "Product.h"

class FilteredProduct
{
private:
    const Product* product = nullptr;
    double rating = 0;                                       // Средняя оценка, вычисленная один раз при отборе

public:
    explicit FilteredProduct(const Product& product, double rating = 0) : product(&product), rating(rating) {}
    const Product& get_product() const;
    double get_rating() const;
    bool operator<(const FilteredProduct& other) const;
    bool operator==(const FilteredProduct& other) const;
};
