/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionExit;
    QAction *actionUndo;
    QAction *actionChangePassword;
    QWidget *catalogPage;
    QVBoxLayout *pageLayout;
    QFrame *catalogHeader;
    QHBoxLayout *headerLayout;
    QLabel *brandName;
    QLineEdit *search;
    QSpacerItem *headerSpacer;
    QPushButton *cartButton;
    QLabel *cartBadge;
    QPushButton *ordersButton;
    QPushButton *authButton;
    QPushButton *adminButton;
    QHBoxLayout *bodyLayout;
    QFrame *catalogSidebar;
    QVBoxLayout *sidebarLayout;
    QLabel *categoriesTitle;
    QTreeWidget *categories;
    QSpacerItem *treeBottomSpacer;
    QLabel *filtersTitle;
    QWidget *filtersContainer;
    QVBoxLayout *filtersLayout;
    QPushButton *reset;
    QVBoxLayout *listingLayout;
    QLabel *breadcrumb;
    QHBoxLayout *listingHeaderLayout;
    QLabel *categoryTitle;
    QSpacerItem *listingHeaderSpacer;
    QLabel *sortLabel;
    QComboBox *sort;
    QLabel *catalogStatus;
    QScrollArea *scroll;
    QWidget *cardArea;
    QVBoxLayout *cardAreaLayout;
    QGridLayout *cardGrid;
    QSpacerItem *cardAreaSpacer;
    QMenuBar *menuBar;
    QMenu *fileMenu;
    QMenu *editMenu;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1260, 780);
        MainWindow->setMinimumSize(QSize(870, 540));
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        actionUndo = new QAction(MainWindow);
        actionUndo->setObjectName("actionUndo");
        actionChangePassword = new QAction(MainWindow);
        actionChangePassword->setObjectName("actionChangePassword");
        catalogPage = new QWidget(MainWindow);
        catalogPage->setObjectName("catalogPage");
        pageLayout = new QVBoxLayout(catalogPage);
        pageLayout->setSpacing(0);
        pageLayout->setObjectName("pageLayout");
        pageLayout->setContentsMargins(0, 0, 0, 0);
        catalogHeader = new QFrame(catalogPage);
        catalogHeader->setObjectName("catalogHeader");
        headerLayout = new QHBoxLayout(catalogHeader);
        headerLayout->setSpacing(24);
        headerLayout->setObjectName("headerLayout");
        headerLayout->setContentsMargins(24, 12, 24, 12);
        brandName = new QLabel(catalogHeader);
        brandName->setObjectName("brandName");

        headerLayout->addWidget(brandName);

        search = new QLineEdit(catalogHeader);
        search->setObjectName("search");
        search->setClearButtonEnabled(true);

        headerLayout->addWidget(search);

        headerSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout->addItem(headerSpacer);

        cartButton = new QPushButton(catalogHeader);
        cartButton->setObjectName("cartButton");

        headerLayout->addWidget(cartButton);

        cartBadge = new QLabel(catalogHeader);
        cartBadge->setObjectName("cartBadge");

        headerLayout->addWidget(cartBadge);

        ordersButton = new QPushButton(catalogHeader);
        ordersButton->setObjectName("ordersButton");

        headerLayout->addWidget(ordersButton);

        authButton = new QPushButton(catalogHeader);
        authButton->setObjectName("authButton");

        headerLayout->addWidget(authButton);

        adminButton = new QPushButton(catalogHeader);
        adminButton->setObjectName("adminButton");

        headerLayout->addWidget(adminButton);


        pageLayout->addWidget(catalogHeader);

        bodyLayout = new QHBoxLayout();
        bodyLayout->setSpacing(24);
        bodyLayout->setObjectName("bodyLayout");
        bodyLayout->setContentsMargins(24, 20, 24, 16);
        catalogSidebar = new QFrame(catalogPage);
        catalogSidebar->setObjectName("catalogSidebar");
        catalogSidebar->setMinimumSize(QSize(200, 0));
        catalogSidebar->setMaximumSize(QSize(200, 16777215));
        sidebarLayout = new QVBoxLayout(catalogSidebar);
        sidebarLayout->setSpacing(10);
        sidebarLayout->setObjectName("sidebarLayout");
        sidebarLayout->setContentsMargins(12, 8, 12, 12);
        categoriesTitle = new QLabel(catalogSidebar);
        categoriesTitle->setObjectName("categoriesTitle");

        sidebarLayout->addWidget(categoriesTitle);

        categories = new QTreeWidget(catalogSidebar);
        categories->setObjectName("categories");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(1);
        sizePolicy.setHeightForWidth(categories->sizePolicy().hasHeightForWidth());
        categories->setSizePolicy(sizePolicy);
        categories->setHeaderHidden(true);
        categories->setIndentation(14);

        sidebarLayout->addWidget(categories);

        treeBottomSpacer = new QSpacerItem(20, 14, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        sidebarLayout->addItem(treeBottomSpacer);

        filtersTitle = new QLabel(catalogSidebar);
        filtersTitle->setObjectName("filtersTitle");

        sidebarLayout->addWidget(filtersTitle);

        filtersContainer = new QWidget(catalogSidebar);
        filtersContainer->setObjectName("filtersContainer");
        filtersLayout = new QVBoxLayout(filtersContainer);
        filtersLayout->setSpacing(6);
        filtersLayout->setObjectName("filtersLayout");
        filtersLayout->setContentsMargins(0, 0, 0, 0);

        sidebarLayout->addWidget(filtersContainer);

        reset = new QPushButton(catalogSidebar);
        reset->setObjectName("reset");

        sidebarLayout->addWidget(reset);


        bodyLayout->addWidget(catalogSidebar);

        listingLayout = new QVBoxLayout();
        listingLayout->setSpacing(10);
        listingLayout->setObjectName("listingLayout");
        breadcrumb = new QLabel(catalogPage);
        breadcrumb->setObjectName("breadcrumb");

        listingLayout->addWidget(breadcrumb);

        listingHeaderLayout = new QHBoxLayout();
        listingHeaderLayout->setObjectName("listingHeaderLayout");
        categoryTitle = new QLabel(catalogPage);
        categoryTitle->setObjectName("categoryTitle");

        listingHeaderLayout->addWidget(categoryTitle);

        listingHeaderSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        listingHeaderLayout->addItem(listingHeaderSpacer);

        sortLabel = new QLabel(catalogPage);
        sortLabel->setObjectName("sortLabel");

        listingHeaderLayout->addWidget(sortLabel);

        sort = new QComboBox(catalogPage);
        sort->setObjectName("sort");

        listingHeaderLayout->addWidget(sort);


        listingLayout->addLayout(listingHeaderLayout);

        catalogStatus = new QLabel(catalogPage);
        catalogStatus->setObjectName("catalogStatus");

        listingLayout->addWidget(catalogStatus);

        scroll = new QScrollArea(catalogPage);
        scroll->setObjectName("scroll");
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        cardArea = new QWidget();
        cardArea->setObjectName("cardArea");
        cardAreaLayout = new QVBoxLayout(cardArea);
        cardAreaLayout->setObjectName("cardAreaLayout");
        cardAreaLayout->setContentsMargins(0, 0, 0, 0);
        cardGrid = new QGridLayout();
        cardGrid->setSpacing(16);
        cardGrid->setObjectName("cardGrid");

        cardAreaLayout->addLayout(cardGrid);

        cardAreaSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        cardAreaLayout->addItem(cardAreaSpacer);

        scroll->setWidget(cardArea);

        listingLayout->addWidget(scroll);


        bodyLayout->addLayout(listingLayout);


        pageLayout->addLayout(bodyLayout);

        MainWindow->setCentralWidget(catalogPage);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 1260, 26));
        fileMenu = new QMenu(menuBar);
        fileMenu->setObjectName("fileMenu");
        editMenu = new QMenu(menuBar);
        editMenu->setObjectName("editMenu");
        MainWindow->setMenuBar(menuBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName("statusBar");
        MainWindow->setStatusBar(statusBar);
#if QT_CONFIG(shortcut)
        sortLabel->setBuddy(sort);
#endif // QT_CONFIG(shortcut)

        menuBar->addAction(fileMenu->menuAction());
        menuBar->addAction(editMenu->menuAction());
        fileMenu->addAction(actionExit);
        editMenu->addAction(actionUndo);
        editMenu->addAction(actionChangePassword);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\234\320\260\321\200\320\272\320\265\321\202\320\277\320\273\320\265\320\271\321\201", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\321\205\320\276\320\264", nullptr));
        actionUndo->setText(QCoreApplication::translate("MainWindow", "\320\236\321\202\320\274\320\265\320\275\320\270\321\202\321\214", nullptr));
        actionChangePassword->setText(QCoreApplication::translate("MainWindow", "\320\241\320\274\320\265\320\275\320\270\321\202\321\214 \320\277\320\260\321\200\320\276\320\273\321\214", nullptr));
        brandName->setText(QCoreApplication::translate("MainWindow", "\320\234\320\260\321\200\320\272\320\265\321\202\320\277\320\273\320\265\320\271\321\201", nullptr));
        search->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\277\320\276 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\321\216 \320\270\320\273\320\270 \320\274\320\260\321\200\320\272\320\265", nullptr));
#if QT_CONFIG(accessibility)
        search->setAccessibleName(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272 \320\277\320\276 \320\275\320\260\320\267\320\262\320\260\320\275\320\270\321\216 \320\270\320\273\320\270 \320\274\320\260\321\200\320\272\320\265", nullptr));
#endif // QT_CONFIG(accessibility)
        cartButton->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\321\200\320\267\320\270\320\275\320\260", nullptr));
        cartBadge->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        ordersButton->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\272\320\260\320\267\321\213", nullptr));
        authButton->setText(QCoreApplication::translate("MainWindow", "\320\222\320\276\320\271\321\202\320\270", nullptr));
        adminButton->setText(QCoreApplication::translate("MainWindow", "\320\220\320\264\320\274\320\270\320\275", nullptr));
        categoriesTitle->setObjectName(QCoreApplication::translate("MainWindow", "sectionTitle", nullptr));
        categoriesTitle->setText(QCoreApplication::translate("MainWindow", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\320\270", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = categories->headerItem();
        ___qtreewidgetitem->setText(0, QCoreApplication::translate("MainWindow", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\321\217", nullptr));
#if QT_CONFIG(accessibility)
        categories->setAccessibleName(QCoreApplication::translate("MainWindow", "\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\320\270", nullptr));
#endif // QT_CONFIG(accessibility)
        filtersTitle->setObjectName(QCoreApplication::translate("MainWindow", "sectionTitle", nullptr));
        filtersTitle->setText(QCoreApplication::translate("MainWindow", "\320\244\320\270\320\273\321\214\321\202\321\200\321\213", nullptr));
        reset->setText(QCoreApplication::translate("MainWindow", "\320\241\320\261\321\200\320\276\321\201\320\270\321\202\321\214", nullptr));
        breadcrumb->setText(QString());
        categoryTitle->setText(QString());
        sortLabel->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\200\321\202\320\270\321\200\320\276\320\262\320\272\320\260", nullptr));
        catalogStatus->setText(QString());
        fileMenu->setTitle(QCoreApplication::translate("MainWindow", "\320\244\320\260\320\271\320\273", nullptr));
        editMenu->setTitle(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\260\320\262\320\272\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
