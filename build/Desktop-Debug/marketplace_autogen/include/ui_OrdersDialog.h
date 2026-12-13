/********************************************************************************
** Form generated from reading UI file 'OrdersDialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ORDERSDIALOG_H
#define UI_ORDERSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_OrdersDialog
{
public:
    QVBoxLayout *dialogLayout;
    QLabel *dialogTitle;
    QLabel *emptyLabel;
    QTableWidget *ordersTable;
    QHBoxLayout *buttonsLayout;
    QSpacerItem *buttonsSpacer;
    QPushButton *closeButton;

    void setupUi(QDialog *OrdersDialog)
    {
        if (OrdersDialog->objectName().isEmpty())
            OrdersDialog->setObjectName("OrdersDialog");
        OrdersDialog->resize(640, 420);
        dialogLayout = new QVBoxLayout(OrdersDialog);
        dialogLayout->setSpacing(12);
        dialogLayout->setObjectName("dialogLayout");
        dialogLayout->setContentsMargins(24, 20, 24, 20);
        dialogTitle = new QLabel(OrdersDialog);
        dialogTitle->setObjectName("dialogTitle");

        dialogLayout->addWidget(dialogTitle);

        emptyLabel = new QLabel(OrdersDialog);
        emptyLabel->setObjectName("emptyLabel");

        dialogLayout->addWidget(emptyLabel);

        ordersTable = new QTableWidget(OrdersDialog);
        if (ordersTable->columnCount() < 5)
            ordersTable->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        ordersTable->setObjectName("ordersTable");

        dialogLayout->addWidget(ordersTable);

        buttonsLayout = new QHBoxLayout();
        buttonsLayout->setObjectName("buttonsLayout");
        buttonsSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        buttonsLayout->addItem(buttonsSpacer);

        closeButton = new QPushButton(OrdersDialog);
        closeButton->setObjectName("closeButton");

        buttonsLayout->addWidget(closeButton);


        dialogLayout->addLayout(buttonsLayout);


        retranslateUi(OrdersDialog);

        QMetaObject::connectSlotsByName(OrdersDialog);
    } // setupUi

    void retranslateUi(QDialog *OrdersDialog)
    {
        OrdersDialog->setWindowTitle(QCoreApplication::translate("OrdersDialog", "\320\234\320\276\320\270 \320\267\320\260\320\272\320\260\320\267\321\213", nullptr));
        dialogTitle->setText(QCoreApplication::translate("OrdersDialog", "\320\234\320\276\320\270 \320\267\320\260\320\272\320\260\320\267\321\213", nullptr));
        emptyLabel->setText(QCoreApplication::translate("OrdersDialog", "\320\227\320\260\320\272\320\260\320\267\320\276\320\262 \320\277\320\276\320\272\320\260 \320\275\320\265\321\202.", nullptr));
        QTableWidgetItem *___qtablewidgetitem = ordersTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("OrdersDialog", "\342\204\226", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = ordersTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("OrdersDialog", "\320\241\320\276\321\201\321\202\320\260\320\262", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = ordersTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("OrdersDialog", "\320\220\320\264\321\200\320\265\321\201 \320\264\320\276\321\201\321\202\320\260\320\262\320\272\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = ordersTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("OrdersDialog", "\320\241\321\203\320\274\320\274\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = ordersTable->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("OrdersDialog", "\320\241\321\202\320\260\321\202\321\203\321\201", nullptr));
        closeButton->setText(QCoreApplication::translate("OrdersDialog", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class OrdersDialog: public Ui_OrdersDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ORDERSDIALOG_H
