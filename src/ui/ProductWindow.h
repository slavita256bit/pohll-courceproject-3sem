#pragma once
#include <QDialog>
#include <vector>
#include "../model/catalog/PropertyDefinition.h"

class Product;
class PropertyDefinition;
class Review;

namespace Ui { class ProductWindow; }

// Отдельное окно карточки товара со степпером корзины и отзывами
class ProductWindow : public QDialog
{
    Q_OBJECT
public:
    ProductWindow(const Product& product, const std::vector<PropertyDefinition>& properties,
                  double rating, const std::vector<const Review*>& reviews, QWidget* parent = nullptr);
    ~ProductWindow() override;

    void set_cart_quantity(int quantity);                   // Обновление степпера по корзине
    void set_review_allowed(bool allowed);                  // Отзыв только на заказанный товар
    void refresh_reviews(double rating, const std::vector<const Review*>& reviews);

signals:
    void add_to_cart(const Product& product);
    void remove_from_cart(const Product& product);
    void review_submitted(int product_id, int rating, const QString& text);

private:
    Ui::ProductWindow* ui = nullptr;
    const Product& product;
    std::vector<PropertyDefinition> properties;

    void fill_content(double rating);
    void rebuild_reviews(const std::vector<const Review*>& reviews);
};
