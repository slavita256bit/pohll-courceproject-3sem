#include "CartDialog.h"
#include "ui_CartDialog.h"
#include "ProductCard.h"
#include "qt_convert.h"
#include "../model/catalog/Product.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

CartDialog::CartDialog(QWidget* parent)
    : QDialog(parent)
{
    ui = new Ui::CartDialog;
    ui->setupUi(this);
    ui->dialogTitle->setObjectName("dialogTitle");
    ui->emptyLabel->setObjectName("mutedLabel");
    ui->totalPrice->setObjectName("productPrice");
    ui->checkoutButton->setObjectName("primaryButton");
    ui->clearButton->setObjectName("secondaryButton");
    ui->closeButton->setObjectName("secondaryButton");
    connect(ui->closeButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->clearButton, &QPushButton::clicked, this, [this]
    {
        emit cart_cleared();
        rebuild_list();
    });
    connect(ui->checkoutButton, &QPushButton::clicked, this, [this]
    {
        if (this->items.empty())
            return;

        emit checkout_requested();
        rebuild_list();
    });
}

// Обновление содержимого корзины извне
void CartDialog::set_cart(const std::vector<CartEntry>& items)
{
    this->items = items;
    rebuild_list();
}

// Перестроение списка позиций и итога
void CartDialog::rebuild_list()
{
    auto* layout = ui->cartItemsLayout;
    while (layout->count() > 1)
    {
        auto* item = layout->takeAt(0);
        if (item->widget())
            delete item->widget();
        delete item;
    }

    ui->emptyLabel->setVisible(this->items.empty());

    int total = 0;
    for (const auto& entry : this->items)
    {
        total += entry.product->get_price() * entry.quantity;
        auto* row = new QFrame;
        row->setObjectName("cartItem");
        auto* row_layout = new QHBoxLayout(row);
        row_layout->setContentsMargins(12, 8, 12, 8);
        auto* name = new QLabel(ProductCard::display_text(entry.product->get_name()));
        auto* qty = new QLabel(tr("%1 шт.").arg(entry.quantity));
        qty->setObjectName("mutedLabel");
        auto* price = new QLabel(format_price(entry.product->get_price() * entry.quantity));
        price->setObjectName("productPrice");
        row_layout->addWidget(name, 1);
        row_layout->addWidget(qty);
        row_layout->addWidget(price);
        layout->insertWidget(layout->count() - 1, row);
    }

    ui->totalPrice->setText(format_price(total));
}

CartDialog::~CartDialog() { delete ui; }
