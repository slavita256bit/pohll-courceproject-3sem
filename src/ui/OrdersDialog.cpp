#include "OrdersDialog.h"
#include "ui_OrdersDialog.h"
#include "ProductCard.h"
#include "qt_convert.h"
#include "../model/catalog/Catalog.h"
#include "../model/catalog/Product.h"
#include "../model/sales/Order.h"
#include <QHeaderView>
#include <QPushButton>
#include <QTableWidgetItem>

OrdersDialog::OrdersDialog(QWidget* parent)
    : QDialog(parent)
{
    ui = new Ui::OrdersDialog;
    ui->setupUi(this);
    ui->dialogTitle->setObjectName("dialogTitle");
    ui->emptyLabel->setObjectName("mutedLabel");
    ui->closeButton->setObjectName("secondaryButton");
    ui->ordersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->ordersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->ordersTable->horizontalHeader()->setStretchLastSection(false);
    ui->ordersTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    connect(ui->closeButton, &QPushButton::clicked, this, &QDialog::accept);
}

// Таблица заказов покупателя
void OrdersDialog::set_orders(const std::vector<const Order*>& orders, const Catalog& catalog)
{
    ui->ordersTable->setRowCount(0);
    ui->emptyLabel->setVisible(orders.empty());

    int row = 0;
    for (const auto* order : orders)
    {
        QString items_text;
        int total = 0;
        for (const auto& item : order->get_items())
        {
            QString name = QStringLiteral("#%1").arg(item.get_product_id());
            if (const Product* product = catalog.find_product(item.get_product_id()))
                name = ProductCard::display_text(product->get_name());
            if (!items_text.isEmpty())
                items_text += QStringLiteral(", ");
            items_text += QStringLiteral("%1 × %2").arg(name).arg(item.get_quantity());
            total += item.get_unit_price() * item.get_quantity();
        }

        ui->ordersTable->insertRow(row);
        ui->ordersTable->setItem(row, 0, new QTableWidgetItem(QString::number(order->get_id())));
        ui->ordersTable->setItem(row, 1, new QTableWidgetItem(items_text));
        ui->ordersTable->setItem(row, 2, new QTableWidgetItem(to_qt(order->get_delivery_address())));
        ui->ordersTable->setItem(row, 3, new QTableWidgetItem(format_price(total)));
        ui->ordersTable->setItem(row, 4, new QTableWidgetItem(
            order->get_status() == OrderStatus::Sent ? tr("Отправлен") : tr("В обработке")));
        row++;
    }
}

OrdersDialog::~OrdersDialog() { delete ui; }
