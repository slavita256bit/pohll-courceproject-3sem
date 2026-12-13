/********************************************************************************
** Form generated from reading UI file 'AdminWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADMINWINDOW_H
#define UI_ADMINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AdminWindow
{
public:
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QHBoxLayout *headerLayout;
    QLabel *dialogTitle;
    QSpacerItem *headerSpacer;
    QPushButton *closeButton;
    QTabWidget *tabs;
    QWidget *productsTab;
    QVBoxLayout *productsTabLayout;
    QHBoxLayout *toolbarLayout;
    QPushButton *addButton;
    QPushButton *editButton;
    QPushButton *deleteButton;
    QPushButton *undoButton;
    QSpacerItem *toolbarSpacer;
    QLineEdit *adminSearch;
    QTableWidget *productsTable;
    QWidget *categoriesTab;
    QVBoxLayout *categoriesTabLayout;
    QHBoxLayout *categoriesToolbarLayout;
    QPushButton *addCategoryButton;
    QPushButton *editCategoryButton;
    QSpacerItem *categoriesToolbarSpacer;
    QTableWidget *categoriesTable;
    QWidget *ordersTab;
    QVBoxLayout *ordersTabLayout;
    QHBoxLayout *ordersToolbarLayout;
    QPushButton *confirmOrderButton;
    QSpacerItem *ordersToolbarSpacer;
    QTableWidget *ordersTable;
    QWidget *usersTab;
    QVBoxLayout *usersTabLayout;
    QHBoxLayout *usersToolbarLayout;
    QPushButton *addUserButton;
    QPushButton *editUserButton;
    QPushButton *deleteUserButton;
    QSpacerItem *usersToolbarSpacer;
    QTableWidget *usersTable;
    QWidget *reviewsTab;
    QVBoxLayout *reviewsTabLayout;
    QHBoxLayout *reviewsToolbarLayout;
    QPushButton *replyButton;
    QSpacerItem *reviewsToolbarSpacer;
    QTableWidget *reviewsTable;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *AdminWindow)
    {
        if (AdminWindow->objectName().isEmpty())
            AdminWindow->setObjectName("AdminWindow");
        AdminWindow->resize(900, 600);
        centralWidget = new QWidget(AdminWindow);
        centralWidget->setObjectName("centralWidget");
        mainLayout = new QVBoxLayout(centralWidget);
        mainLayout->setSpacing(12);
        mainLayout->setObjectName("mainLayout");
        mainLayout->setContentsMargins(20, 16, 20, 16);
        headerLayout = new QHBoxLayout();
        headerLayout->setObjectName("headerLayout");
        dialogTitle = new QLabel(centralWidget);
        dialogTitle->setObjectName("dialogTitle");

        headerLayout->addWidget(dialogTitle);

        headerSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout->addItem(headerSpacer);

        closeButton = new QPushButton(centralWidget);
        closeButton->setObjectName("closeButton");

        headerLayout->addWidget(closeButton);


        mainLayout->addLayout(headerLayout);

        tabs = new QTabWidget(centralWidget);
        tabs->setObjectName("tabs");
        productsTab = new QWidget();
        productsTab->setObjectName("productsTab");
        productsTabLayout = new QVBoxLayout(productsTab);
        productsTabLayout->setSpacing(8);
        productsTabLayout->setObjectName("productsTabLayout");
        toolbarLayout = new QHBoxLayout();
        toolbarLayout->setSpacing(8);
        toolbarLayout->setObjectName("toolbarLayout");
        addButton = new QPushButton(productsTab);
        addButton->setObjectName("addButton");

        toolbarLayout->addWidget(addButton);

        editButton = new QPushButton(productsTab);
        editButton->setObjectName("editButton");

        toolbarLayout->addWidget(editButton);

        deleteButton = new QPushButton(productsTab);
        deleteButton->setObjectName("deleteButton");

        toolbarLayout->addWidget(deleteButton);

        undoButton = new QPushButton(productsTab);
        undoButton->setObjectName("undoButton");

        toolbarLayout->addWidget(undoButton);

        toolbarSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        toolbarLayout->addItem(toolbarSpacer);

        adminSearch = new QLineEdit(productsTab);
        adminSearch->setObjectName("adminSearch");
        adminSearch->setClearButtonEnabled(true);

        toolbarLayout->addWidget(adminSearch);


        productsTabLayout->addLayout(toolbarLayout);

        productsTable = new QTableWidget(productsTab);
        if (productsTable->columnCount() < 6)
            productsTable->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        productsTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        productsTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        productsTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        productsTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        productsTable->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        productsTable->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        productsTable->setObjectName("productsTable");

        productsTabLayout->addWidget(productsTable);

        tabs->addTab(productsTab, QString());
        categoriesTab = new QWidget();
        categoriesTab->setObjectName("categoriesTab");
        categoriesTabLayout = new QVBoxLayout(categoriesTab);
        categoriesTabLayout->setSpacing(8);
        categoriesTabLayout->setObjectName("categoriesTabLayout");
        categoriesToolbarLayout = new QHBoxLayout();
        categoriesToolbarLayout->setSpacing(8);
        categoriesToolbarLayout->setObjectName("categoriesToolbarLayout");
        addCategoryButton = new QPushButton(categoriesTab);
        addCategoryButton->setObjectName("addCategoryButton");

        categoriesToolbarLayout->addWidget(addCategoryButton);

        editCategoryButton = new QPushButton(categoriesTab);
        editCategoryButton->setObjectName("editCategoryButton");

        categoriesToolbarLayout->addWidget(editCategoryButton);

        categoriesToolbarSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        categoriesToolbarLayout->addItem(categoriesToolbarSpacer);


        categoriesTabLayout->addLayout(categoriesToolbarLayout);

        categoriesTable = new QTableWidget(categoriesTab);
        if (categoriesTable->columnCount() < 3)
            categoriesTable->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        categoriesTable->setHorizontalHeaderItem(0, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        categoriesTable->setHorizontalHeaderItem(1, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        categoriesTable->setHorizontalHeaderItem(2, __qtablewidgetitem8);
        categoriesTable->setObjectName("categoriesTable");

        categoriesTabLayout->addWidget(categoriesTable);

        tabs->addTab(categoriesTab, QString());
        ordersTab = new QWidget();
        ordersTab->setObjectName("ordersTab");
        ordersTabLayout = new QVBoxLayout(ordersTab);
        ordersTabLayout->setSpacing(8);
        ordersTabLayout->setObjectName("ordersTabLayout");
        ordersToolbarLayout = new QHBoxLayout();
        ordersToolbarLayout->setSpacing(8);
        ordersToolbarLayout->setObjectName("ordersToolbarLayout");
        confirmOrderButton = new QPushButton(ordersTab);
        confirmOrderButton->setObjectName("confirmOrderButton");

        ordersToolbarLayout->addWidget(confirmOrderButton);

        ordersToolbarSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        ordersToolbarLayout->addItem(ordersToolbarSpacer);


        ordersTabLayout->addLayout(ordersToolbarLayout);

        ordersTable = new QTableWidget(ordersTab);
        if (ordersTable->columnCount() < 6)
            ordersTable->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(0, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(1, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(2, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(3, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(4, __qtablewidgetitem13);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        ordersTable->setHorizontalHeaderItem(5, __qtablewidgetitem14);
        ordersTable->setObjectName("ordersTable");

        ordersTabLayout->addWidget(ordersTable);

        tabs->addTab(ordersTab, QString());
        usersTab = new QWidget();
        usersTab->setObjectName("usersTab");
        usersTabLayout = new QVBoxLayout(usersTab);
        usersTabLayout->setSpacing(8);
        usersTabLayout->setObjectName("usersTabLayout");
        usersToolbarLayout = new QHBoxLayout();
        usersToolbarLayout->setSpacing(8);
        usersToolbarLayout->setObjectName("usersToolbarLayout");
        addUserButton = new QPushButton(usersTab);
        addUserButton->setObjectName("addUserButton");

        usersToolbarLayout->addWidget(addUserButton);

        editUserButton = new QPushButton(usersTab);
        editUserButton->setObjectName("editUserButton");

        usersToolbarLayout->addWidget(editUserButton);

        deleteUserButton = new QPushButton(usersTab);
        deleteUserButton->setObjectName("deleteUserButton");

        usersToolbarLayout->addWidget(deleteUserButton);

        usersToolbarSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        usersToolbarLayout->addItem(usersToolbarSpacer);


        usersTabLayout->addLayout(usersToolbarLayout);

        usersTable = new QTableWidget(usersTab);
        if (usersTable->columnCount() < 5)
            usersTable->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        usersTable->setHorizontalHeaderItem(0, __qtablewidgetitem15);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        usersTable->setHorizontalHeaderItem(1, __qtablewidgetitem16);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        usersTable->setHorizontalHeaderItem(2, __qtablewidgetitem17);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        usersTable->setHorizontalHeaderItem(3, __qtablewidgetitem18);
        QTableWidgetItem *__qtablewidgetitem19 = new QTableWidgetItem();
        usersTable->setHorizontalHeaderItem(4, __qtablewidgetitem19);
        usersTable->setObjectName("usersTable");

        usersTabLayout->addWidget(usersTable);

        tabs->addTab(usersTab, QString());
        reviewsTab = new QWidget();
        reviewsTab->setObjectName("reviewsTab");
        reviewsTabLayout = new QVBoxLayout(reviewsTab);
        reviewsTabLayout->setSpacing(8);
        reviewsTabLayout->setObjectName("reviewsTabLayout");
        reviewsToolbarLayout = new QHBoxLayout();
        reviewsToolbarLayout->setSpacing(8);
        reviewsToolbarLayout->setObjectName("reviewsToolbarLayout");
        replyButton = new QPushButton(reviewsTab);
        replyButton->setObjectName("replyButton");

        reviewsToolbarLayout->addWidget(replyButton);

        reviewsToolbarSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        reviewsToolbarLayout->addItem(reviewsToolbarSpacer);


        reviewsTabLayout->addLayout(reviewsToolbarLayout);

        reviewsTable = new QTableWidget(reviewsTab);
        if (reviewsTable->columnCount() < 5)
            reviewsTable->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem20 = new QTableWidgetItem();
        reviewsTable->setHorizontalHeaderItem(0, __qtablewidgetitem20);
        QTableWidgetItem *__qtablewidgetitem21 = new QTableWidgetItem();
        reviewsTable->setHorizontalHeaderItem(1, __qtablewidgetitem21);
        QTableWidgetItem *__qtablewidgetitem22 = new QTableWidgetItem();
        reviewsTable->setHorizontalHeaderItem(2, __qtablewidgetitem22);
        QTableWidgetItem *__qtablewidgetitem23 = new QTableWidgetItem();
        reviewsTable->setHorizontalHeaderItem(3, __qtablewidgetitem23);
        QTableWidgetItem *__qtablewidgetitem24 = new QTableWidgetItem();
        reviewsTable->setHorizontalHeaderItem(4, __qtablewidgetitem24);
        reviewsTable->setObjectName("reviewsTable");

        reviewsTabLayout->addWidget(reviewsTable);

        tabs->addTab(reviewsTab, QString());

        mainLayout->addWidget(tabs);

        AdminWindow->setCentralWidget(centralWidget);
        statusBar = new QStatusBar(AdminWindow);
        statusBar->setObjectName("statusBar");
        AdminWindow->setStatusBar(statusBar);

        retranslateUi(AdminWindow);

        QMetaObject::connectSlotsByName(AdminWindow);
    } // setupUi

    void retranslateUi(QMainWindow *AdminWindow)
    {
        AdminWindow->setWindowTitle(QCoreApplication::translate("AdminWindow", "\320\237\320\260\320\275\320\265\320\273\321\214 \320\260\320\264\320\274\320\270\320\275\320\270\321\201\321\202\321\200\320\260\321\202\320\276\321\200\320\260", nullptr));
        dialogTitle->setText(QCoreApplication::translate("AdminWindow", "\320\237\320\260\320\275\320\265\320\273\321\214 \320\260\320\264\320\274\320\270\320\275\320\270\321\201\321\202\321\200\320\260\321\202\320\276\321\200\320\260", nullptr));
        closeButton->setText(QCoreApplication::translate("AdminWindow", "\320\227\320\260\320\272\321\200\321\213\321\202\321\214", nullptr));
        addButton->setText(QCoreApplication::translate("AdminWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        editButton->setText(QCoreApplication::translate("AdminWindow", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        deleteButton->setText(QCoreApplication::translate("AdminWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        undoButton->setText(QCoreApplication::translate("AdminWindow", "\320\236\321\202\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        adminSearch->setPlaceholderText(QCoreApplication::translate("AdminWindow", "\320\237\320\276\320\270\321\201\320\272...", nullptr));
        QTableWidgetItem *___qtablewidgetitem = productsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("AdminWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = productsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("AdminWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = productsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("AdminWindow", "\320\234\320\260\321\200\320\272\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = productsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("AdminWindow", "\320\246\320\265\320\275\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = productsTable->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("AdminWindow", "\320\236\321\201\321\202\320\260\321\202\320\276\320\272", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = productsTable->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("AdminWindow", "\320\223\320\260\321\200\320\260\320\275\321\202\320\270\321\217", nullptr));
        tabs->setTabText(tabs->indexOf(productsTab), QCoreApplication::translate("AdminWindow", "\320\242\320\276\320\262\320\260\321\200\321\213", nullptr));
        addCategoryButton->setText(QCoreApplication::translate("AdminWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        editCategoryButton->setText(QCoreApplication::translate("AdminWindow", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = categoriesTable->horizontalHeaderItem(0);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("AdminWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = categoriesTable->horizontalHeaderItem(1);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("AdminWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = categoriesTable->horizontalHeaderItem(2);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("AdminWindow", "\320\240\320\276\320\264\320\270\321\202\320\265\320\273\321\214", nullptr));
        tabs->setTabText(tabs->indexOf(categoriesTab), QCoreApplication::translate("AdminWindow", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\320\270", nullptr));
        confirmOrderButton->setText(QCoreApplication::translate("AdminWindow", "\320\237\320\276\320\264\321\202\320\262\320\265\321\200\320\264\320\270\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = ordersTable->horizontalHeaderItem(0);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("AdminWindow", "\342\204\226", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = ordersTable->horizontalHeaderItem(1);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("AdminWindow", "\320\237\320\276\320\272\321\203\320\277\320\260\321\202\320\265\320\273\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = ordersTable->horizontalHeaderItem(2);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("AdminWindow", "\320\241\320\276\321\201\321\202\320\260\320\262", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = ordersTable->horizontalHeaderItem(3);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("AdminWindow", "\320\220\320\264\321\200\320\265\321\201 \320\264\320\276\321\201\321\202\320\260\320\262\320\272\320\270", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = ordersTable->horizontalHeaderItem(4);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("AdminWindow", "\320\241\321\203\320\274\320\274\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = ordersTable->horizontalHeaderItem(5);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("AdminWindow", "\320\241\321\202\320\260\321\202\321\203\321\201", nullptr));
        tabs->setTabText(tabs->indexOf(ordersTab), QCoreApplication::translate("AdminWindow", "\320\227\320\260\320\272\320\260\320\267\321\213", nullptr));
        addUserButton->setText(QCoreApplication::translate("AdminWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        editUserButton->setText(QCoreApplication::translate("AdminWindow", "\320\240\320\265\320\264\320\260\320\272\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
        deleteUserButton->setText(QCoreApplication::translate("AdminWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = usersTable->horizontalHeaderItem(0);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("AdminWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem16 = usersTable->horizontalHeaderItem(1);
        ___qtablewidgetitem16->setText(QCoreApplication::translate("AdminWindow", "\320\233\320\276\320\263\320\270\320\275", nullptr));
        QTableWidgetItem *___qtablewidgetitem17 = usersTable->horizontalHeaderItem(2);
        ___qtablewidgetitem17->setText(QCoreApplication::translate("AdminWindow", "\320\240\320\276\320\273\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem18 = usersTable->horizontalHeaderItem(3);
        ___qtablewidgetitem18->setText(QCoreApplication::translate("AdminWindow", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        QTableWidgetItem *___qtablewidgetitem19 = usersTable->horizontalHeaderItem(4);
        ___qtablewidgetitem19->setText(QCoreApplication::translate("AdminWindow", "\320\220\320\264\321\200\320\265\321\201", nullptr));
        tabs->setTabText(tabs->indexOf(usersTab), QCoreApplication::translate("AdminWindow", "\320\237\320\276\320\273\321\214\320\267\320\276\320\262\320\260\321\202\320\265\320\273\320\270", nullptr));
        replyButton->setText(QCoreApplication::translate("AdminWindow", "\320\236\321\202\320\262\320\265\321\202\320\270\321\202\321\214", nullptr));
        QTableWidgetItem *___qtablewidgetitem20 = reviewsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem20->setText(QCoreApplication::translate("AdminWindow", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem21 = reviewsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem21->setText(QCoreApplication::translate("AdminWindow", "\320\242\320\276\320\262\320\260\321\200", nullptr));
        QTableWidgetItem *___qtablewidgetitem22 = reviewsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem22->setText(QCoreApplication::translate("AdminWindow", "\320\236\321\206\320\265\320\275\320\272\320\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem23 = reviewsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem23->setText(QCoreApplication::translate("AdminWindow", "\320\236\321\202\320\267\321\213\320\262", nullptr));
        QTableWidgetItem *___qtablewidgetitem24 = reviewsTable->horizontalHeaderItem(4);
        ___qtablewidgetitem24->setText(QCoreApplication::translate("AdminWindow", "\320\236\321\202\320\262\320\265\321\202 \320\277\321\200\320\276\320\264\320\260\320\262\321\206\320\260", nullptr));
        tabs->setTabText(tabs->indexOf(reviewsTab), QCoreApplication::translate("AdminWindow", "\320\236\321\202\320\267\321\213\320\262\321\213", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AdminWindow: public Ui_AdminWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADMINWINDOW_H
