#pragma once
#include <QDialog>
#include <vector>

class Catalog;
class Order;

namespace Ui { class OrdersDialog; }

// Окно заказов текущего пользователя (только чтение)
class OrdersDialog : public QDialog
{
    Q_OBJECT
public:
    explicit OrdersDialog(QWidget* parent = nullptr);
    ~OrdersDialog() override;

    void set_orders(const std::vector<const Order*>& orders, const Catalog& catalog);  // Обновление таблицы

private:
    Ui::OrdersDialog* ui = nullptr;
};
