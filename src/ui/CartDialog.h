#pragma once
#include <QDialog>
#include <vector>

class Product;

namespace Ui { class CartDialog; }

struct CartEntry
{
    const Product* product;
    int quantity;
};

// Окно корзины
class CartDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CartDialog(QWidget* parent = nullptr);
    ~CartDialog() override;

    void set_cart(const std::vector<CartEntry>& items);      // Обновление содержимого корзины

signals:
    void cart_cleared();
    void checkout_requested();

private:
    Ui::CartDialog* ui = nullptr;
    std::vector<CartEntry> items;

    void rebuild_list();
};
