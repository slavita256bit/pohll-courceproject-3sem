#pragma once
#include <QFrame>
#include <QPixmap>
#include <QSize>
#include <functional>

class Product;
class PropertyDefinition;
class String;

namespace Ui { class ProductCard; }

class ProductCard : public QFrame
{
    Q_OBJECT
public:
    ProductCard(const Product& product, const PropertyDefinition& warranty, QWidget* parent = nullptr);
    ~ProductCard() override;

    const Product& get_product() const;                      // Товар карточки
    static QString display_text(const String& text);
    static QPixmap load_photo(const Product& product, const QSize& bounds);

    std::function<int(const Product&)> quantity_of;         // Количество товара в корзине
    std::function<double(int)> rating_of;                   // Средняя оценка товара
    void refresh_stepper();                                  // Обновление степпера по корзине
    void refresh_rating();                                   // Обновление оценки по отзывам

signals:
    void add_to_cart(const Product& product);
    void remove_from_cart(const Product& product);
    void details_requested(const Product& product);

private:
    Ui::ProductCard* ui = nullptr;
    const Product& product;
    const PropertyDefinition& warranty;

    void fill_content();
};
