/********************************************************************************
** Form generated from reading UI file 'CartDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CARTDIALOG_H
#define UI_CARTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CartDialog
{
public:
    QVBoxLayout *dialogLayout;
    QLabel *dialogTitle;
    QScrollArea *cartScroll;
    QWidget *cartItemsArea;
    QVBoxLayout *cartItemsLayout;
    QSpacerItem *cartSpacer;
    QLabel *emptyLabel;
    QHBoxLayout *totalLayout;
    QLabel *totalLabel;
    QLabel *totalPrice;
    QSpacerItem *totalSpacer;
    QHBoxLayout *buttonLayout;
    QPushButton *clearButton;
    QSpacerItem *buttonSpacer;
    QPushButton *checkoutButton;
    QPushButton *closeButton;

    void setupUi(QDialog *CartDialog)
    {
        if (CartDialog->objectName().isEmpty())
            CartDialog->setObjectName("CartDialog");
        CartDialog->resize(520, 480);
        dialogLayout = new QVBoxLayout(CartDialog);
        dialogLayout->setSpacing(12);
        dialogLayout->setObjectName("dialogLayout");
        dialogLayout->setContentsMargins(24, 20, 24, 20);
        dialogTitle = new QLabel(CartDialog);
        dialogTitle->setObjectName("dialogTitle");

        dialogLayout->addWidget(dialogTitle);

        cartScroll = new QScrollArea(CartDialog);
        cartScroll->setObjectName("cartScroll");
        cartScroll->setWidgetResizable(true);
        cartScroll->setFrameShape(QFrame::NoFrame);
        cartItemsArea = new QWidget();
        cartItemsArea->setObjectName("cartItemsArea");
        cartItemsLayout = new QVBoxLayout(cartItemsArea);
        cartItemsLayout->setSpacing(8);
        cartItemsLayout->setObjectName("cartItemsLayout");
        cartItemsLayout->setContentsMargins(0, 0, 0, 0);
        cartSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        cartItemsLayout->addItem(cartSpacer);

        cartScroll->setWidget(cartItemsArea);

        dialogLayout->addWidget(cartScroll);

        emptyLabel = new QLabel(CartDialog);
        emptyLabel->setObjectName("emptyLabel");
        emptyLabel->setAlignment(Qt::AlignCenter);

        dialogLayout->addWidget(emptyLabel);

        totalLayout = new QHBoxLayout();
        totalLayout->setObjectName("totalLayout");
        totalLabel = new QLabel(CartDialog);
        totalLabel->setObjectName("totalLabel");

        totalLayout->addWidget(totalLabel);

        totalPrice = new QLabel(CartDialog);
        totalPrice->setObjectName("totalPrice");

        totalLayout->addWidget(totalPrice);

        totalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        totalLayout->addItem(totalSpacer);


        dialogLayout->addLayout(totalLayout);

        buttonLayout = new QHBoxLayout();
        buttonLayout->setObjectName("buttonLayout");
        clearButton = new QPushButton(CartDialog);
        clearButton->setObjectName("clearButton");

        buttonLayout->addWidget(clearButton);

        buttonSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonLayout->addItem(buttonSpacer);

        checkoutButton = new QPushButton(CartDialog);
        checkoutButton->setObjectName("checkoutButton");

        buttonLayout->addWidget(checkoutButton);

        closeButton = new QPushButton(CartDialog);
        closeButton->setObjectName("closeButton");

        buttonLayout->addWidget(closeButton);


        dialogLayout->addLayout(buttonLayout);


        retranslateUi(CartDialog);

        QMetaObject::connectSlotsByName(CartDialog);
    } // setupUi

    void retranslateUi(QDialog *CartDialog)
    {
        CartDialog->setWindowTitle(QCoreApplication::translate("CartDialog", "\320\232\320\276\321\200\320\267\320\270\320\275\320\260", nullptr));
        dialogTitle->setText(QCoreApplication::translate("CartDialog", "\320\232\320\276\321\200\320\267\320\270\320\275\320\260", nullptr));
        emptyLabel->setText(QCoreApplication::translate("CartDialog", "\320\232\320\276\321\200\320\267\320\270\320\275\320\260 \320\277\321\203\321\201\321\202\320\260", nullptr));
        totalLabel->setText(QCoreApplication::translate("CartDialog", "\320\230\321\202\320\276\320\263\320\276:", nullptr));
        totalPrice->setText(QCoreApplication::translate("CartDialog", "0.00 BYN", nullptr));
        clearButton->setText(QCoreApplication::translate("CartDialog", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        checkoutButton->setText(QCoreApplication::translate("CartDialog", "\320\236\321\204\320\276\321\200\320\274\320\270\321\202\321\214 \320\267\320\260\320\272\320\260\320\267", nullptr));
        closeButton->setText(QCoreApplication::translate("CartDialog", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CartDialog: public Ui_CartDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CARTDIALOG_H
