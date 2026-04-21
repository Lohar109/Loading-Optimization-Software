/********************************************************************************
** Form generated from reading UI file 'saveddata.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SAVEDDATA_H
#define UI_SAVEDDATA_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SavedData
{
public:
    QWidget *centralwidget;
    QWidget *verticalLayoutWidget_2;
    QVBoxLayout *verticalLayout_2;
    QPushButton *SavedVP;
    QPushButton *SavedTruck;
    QPushButton *SavedProduct;
    QPushButton *SavedContainer;
    QPushButton *SavedWarehouse;
    QStackedWidget *stackedWidget;
    QWidget *VPPage;
    QTreeWidget *VPWidget;
    QPushButton *DeleteVP;
    QLineEdit *VPLine;
    QPushButton *pushButton_3;
    QWidget *TruckPage;
    QTreeWidget *TruckWidget;
    QPushButton *DeleteTruck;
    QLineEdit *TruckLine;
    QPushButton *pushButton_4;
    QWidget *ProductPage;
    QPushButton *DeleteProduct;
    QTreeWidget *ProductWidget;
    QLineEdit *ProductLine;
    QPushButton *pushButton_5;
    QWidget *ContainerPage;
    QPushButton *DeleteContainer;
    QTreeWidget *ContainerWidget;
    QLineEdit *ContainerLine;
    QPushButton *pushButton;
    QWidget *WarehousePage;
    QTreeWidget *WarehouseWidget;
    QPushButton *DeleteWarehouse;
    QLineEdit *WarehouseLine;
    QPushButton *pushButton_2;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *SavedData)
    {
        if (SavedData->objectName().isEmpty())
            SavedData->setObjectName("SavedData");
        SavedData->resize(1122, 842);
        centralwidget = new QWidget(SavedData);
        centralwidget->setObjectName("centralwidget");
        verticalLayoutWidget_2 = new QWidget(centralwidget);
        verticalLayoutWidget_2->setObjectName("verticalLayoutWidget_2");
        verticalLayoutWidget_2->setGeometry(QRect(10, 10, 200, 250));
        verticalLayout_2 = new QVBoxLayout(verticalLayoutWidget_2);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        SavedVP = new QPushButton(verticalLayoutWidget_2);
        SavedVP->setObjectName("SavedVP");
        QFont font;
        font.setPointSize(14);
        SavedVP->setFont(font);
        SavedVP->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        SavedVP->setStyleSheet(QString::fromUtf8("background-color:#4ab1c8;\n"
"height:30px;\n"
"color:#ffffff;"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/tank-train-svgrepo-com (1).svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        SavedVP->setIcon(icon);
        SavedVP->setIconSize(QSize(35, 40));

        verticalLayout_2->addWidget(SavedVP);

        SavedTruck = new QPushButton(verticalLayoutWidget_2);
        SavedTruck->setObjectName("SavedTruck");
        SavedTruck->setFont(font);
        SavedTruck->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        SavedTruck->setStyleSheet(QString::fromUtf8("background-color:#4ab1c8;\n"
"height:30px;\n"
"color:#ffffff;\n"
""));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/icons/truck-svgrepo-com (1).svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        SavedTruck->setIcon(icon1);
        SavedTruck->setIconSize(QSize(40, 50));

        verticalLayout_2->addWidget(SavedTruck);

        SavedProduct = new QPushButton(verticalLayoutWidget_2);
        SavedProduct->setObjectName("SavedProduct");
        SavedProduct->setFont(font);
        SavedProduct->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        SavedProduct->setStyleSheet(QString::fromUtf8("background-color:#4ab1c8;\n"
"height:30px;\n"
"color:#ffffff;"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/icons/boxes-package-svgrepo-com.svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        SavedProduct->setIcon(icon2);
        SavedProduct->setIconSize(QSize(33, 40));

        verticalLayout_2->addWidget(SavedProduct);

        SavedContainer = new QPushButton(verticalLayoutWidget_2);
        SavedContainer->setObjectName("SavedContainer");
        SavedContainer->setFont(font);
        SavedContainer->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        SavedContainer->setStyleSheet(QString::fromUtf8("background-color:#4ab1c8;\n"
"height:30px;\n"
"color:#ffffff;"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/icons/container-port-svgrepo-com.svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        SavedContainer->setIcon(icon3);
        SavedContainer->setIconSize(QSize(60, 30));

        verticalLayout_2->addWidget(SavedContainer);

        SavedWarehouse = new QPushButton(verticalLayoutWidget_2);
        SavedWarehouse->setObjectName("SavedWarehouse");
        SavedWarehouse->setFont(font);
        SavedWarehouse->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        SavedWarehouse->setStyleSheet(QString::fromUtf8("background-color:#4ab1c8;\n"
"height:30px;\n"
"color:#ffffff;\n"
""));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/icons/warehouse-storage-unit-storehouse-svgrepo-com.svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        SavedWarehouse->setIcon(icon4);
        SavedWarehouse->setIconSize(QSize(35, 30));

        verticalLayout_2->addWidget(SavedWarehouse);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(225, 10, 780, 770));
        VPPage = new QWidget();
        VPPage->setObjectName("VPPage");
        VPWidget = new QTreeWidget(VPPage);
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setText(0, QString::fromUtf8("1"));
        VPWidget->setHeaderItem(__qtreewidgetitem);
        VPWidget->setObjectName("VPWidget");
        VPWidget->setGeometry(QRect(0, 58, 740, 660));
        DeleteVP = new QPushButton(VPPage);
        DeleteVP->setObjectName("DeleteVP");
        DeleteVP->setGeometry(QRect(610, 7, 93, 40));
        QFont font1;
        font1.setPointSize(13);
        DeleteVP->setFont(font1);
        DeleteVP->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        DeleteVP->setStyleSheet(QString::fromUtf8("\n"
"background-color: rgb(255, 99, 99);\n"
"color:rgba(248,249,250,1);\n"
""));
        VPLine = new QLineEdit(VPPage);
        VPLine->setObjectName("VPLine");
        VPLine->setGeometry(QRect(380, 10, 220, 30));
        QFont font2;
        font2.setPointSize(12);
        VPLine->setFont(font2);
        pushButton_3 = new QPushButton(VPPage);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setGeometry(QRect(340, 7, 50, 40));
        pushButton_3->setStyleSheet(QString::fromUtf8("border:none;\n"
"\n"
""));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/icons/search-svgrepo-com.svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        pushButton_3->setIcon(icon5);
        stackedWidget->addWidget(VPPage);
        TruckPage = new QWidget();
        TruckPage->setObjectName("TruckPage");
        TruckWidget = new QTreeWidget(TruckPage);
        QTreeWidgetItem *__qtreewidgetitem1 = new QTreeWidgetItem();
        __qtreewidgetitem1->setText(0, QString::fromUtf8("1"));
        TruckWidget->setHeaderItem(__qtreewidgetitem1);
        TruckWidget->setObjectName("TruckWidget");
        TruckWidget->setGeometry(QRect(0, 58, 740, 660));
        DeleteTruck = new QPushButton(TruckPage);
        DeleteTruck->setObjectName("DeleteTruck");
        DeleteTruck->setGeometry(QRect(610, 7, 93, 40));
        DeleteTruck->setFont(font1);
        DeleteTruck->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        DeleteTruck->setStyleSheet(QString::fromUtf8("\n"
"background-color: rgb(255, 99, 99);\n"
"color:rgba(248,249,250,1);\n"
""));
        TruckLine = new QLineEdit(TruckPage);
        TruckLine->setObjectName("TruckLine");
        TruckLine->setGeometry(QRect(380, 10, 220, 30));
        TruckLine->setFont(font2);
        pushButton_4 = new QPushButton(TruckPage);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setGeometry(QRect(340, 7, 50, 40));
        pushButton_4->setStyleSheet(QString::fromUtf8("border:none;\n"
"\n"
""));
        pushButton_4->setIcon(icon5);
        stackedWidget->addWidget(TruckPage);
        ProductPage = new QWidget();
        ProductPage->setObjectName("ProductPage");
        DeleteProduct = new QPushButton(ProductPage);
        DeleteProduct->setObjectName("DeleteProduct");
        DeleteProduct->setGeometry(QRect(610, 7, 93, 40));
        DeleteProduct->setFont(font1);
        DeleteProduct->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        DeleteProduct->setStyleSheet(QString::fromUtf8("\n"
"background-color: rgb(255, 99, 99);\n"
"color:rgba(248,249,250,1);\n"
""));
        ProductWidget = new QTreeWidget(ProductPage);
        QTreeWidgetItem *__qtreewidgetitem2 = new QTreeWidgetItem();
        __qtreewidgetitem2->setText(0, QString::fromUtf8("1"));
        ProductWidget->setHeaderItem(__qtreewidgetitem2);
        ProductWidget->setObjectName("ProductWidget");
        ProductWidget->setGeometry(QRect(0, 58, 740, 660));
        ProductLine = new QLineEdit(ProductPage);
        ProductLine->setObjectName("ProductLine");
        ProductLine->setGeometry(QRect(380, 10, 220, 30));
        ProductLine->setFont(font2);
        pushButton_5 = new QPushButton(ProductPage);
        pushButton_5->setObjectName("pushButton_5");
        pushButton_5->setGeometry(QRect(340, 7, 50, 40));
        pushButton_5->setStyleSheet(QString::fromUtf8("border:none;\n"
"\n"
""));
        pushButton_5->setIcon(icon5);
        stackedWidget->addWidget(ProductPage);
        ContainerPage = new QWidget();
        ContainerPage->setObjectName("ContainerPage");
        DeleteContainer = new QPushButton(ContainerPage);
        DeleteContainer->setObjectName("DeleteContainer");
        DeleteContainer->setGeometry(QRect(610, 7, 93, 40));
        DeleteContainer->setFont(font1);
        DeleteContainer->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        DeleteContainer->setStyleSheet(QString::fromUtf8("\n"
"background-color: rgb(255, 99, 99);\n"
"color:rgba(248,249,250,1);\n"
""));
        ContainerWidget = new QTreeWidget(ContainerPage);
        QTreeWidgetItem *__qtreewidgetitem3 = new QTreeWidgetItem();
        __qtreewidgetitem3->setText(0, QString::fromUtf8("1"));
        ContainerWidget->setHeaderItem(__qtreewidgetitem3);
        ContainerWidget->setObjectName("ContainerWidget");
        ContainerWidget->setGeometry(QRect(0, 58, 740, 660));
        ContainerLine = new QLineEdit(ContainerPage);
        ContainerLine->setObjectName("ContainerLine");
        ContainerLine->setGeometry(QRect(380, 10, 220, 30));
        ContainerLine->setFont(font2);
        pushButton = new QPushButton(ContainerPage);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(340, 7, 50, 40));
        pushButton->setStyleSheet(QString::fromUtf8("border:none;\n"
"\n"
""));
        pushButton->setIcon(icon5);
        stackedWidget->addWidget(ContainerPage);
        WarehousePage = new QWidget();
        WarehousePage->setObjectName("WarehousePage");
        WarehouseWidget = new QTreeWidget(WarehousePage);
        QTreeWidgetItem *__qtreewidgetitem4 = new QTreeWidgetItem();
        __qtreewidgetitem4->setText(0, QString::fromUtf8("1"));
        WarehouseWidget->setHeaderItem(__qtreewidgetitem4);
        WarehouseWidget->setObjectName("WarehouseWidget");
        WarehouseWidget->setGeometry(QRect(0, 58, 740, 660));
        DeleteWarehouse = new QPushButton(WarehousePage);
        DeleteWarehouse->setObjectName("DeleteWarehouse");
        DeleteWarehouse->setGeometry(QRect(610, 7, 93, 40));
        DeleteWarehouse->setFont(font1);
        DeleteWarehouse->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        DeleteWarehouse->setStyleSheet(QString::fromUtf8("\n"
"background-color: rgb(255, 99, 99);\n"
"color:rgba(248,249,250,1);\n"
""));
        WarehouseLine = new QLineEdit(WarehousePage);
        WarehouseLine->setObjectName("WarehouseLine");
        WarehouseLine->setGeometry(QRect(380, 10, 220, 30));
        WarehouseLine->setFont(font2);
        pushButton_2 = new QPushButton(WarehousePage);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(340, 7, 50, 40));
        pushButton_2->setStyleSheet(QString::fromUtf8("border:none;\n"
"\n"
""));
        pushButton_2->setIcon(icon5);
        stackedWidget->addWidget(WarehousePage);
        SavedData->setCentralWidget(centralwidget);
        menubar = new QMenuBar(SavedData);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1122, 26));
        SavedData->setMenuBar(menubar);
        statusbar = new QStatusBar(SavedData);
        statusbar->setObjectName("statusbar");
        SavedData->setStatusBar(statusbar);

        retranslateUi(SavedData);
        QObject::connect(VPLine, &QLineEdit::textChanged, VPWidget, qOverload<>(&QTreeWidget::update));

        stackedWidget->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(SavedData);
    } // setupUi

    void retranslateUi(QMainWindow *SavedData)
    {
        SavedData->setWindowTitle(QCoreApplication::translate("SavedData", "MainWindow", nullptr));
        SavedVP->setText(QCoreApplication::translate("SavedData", " V.P ", nullptr));
        SavedTruck->setText(QCoreApplication::translate("SavedData", " Truck", nullptr));
        SavedProduct->setText(QCoreApplication::translate("SavedData", " Product", nullptr));
        SavedContainer->setText(QCoreApplication::translate("SavedData", " Container", nullptr));
        SavedWarehouse->setText(QCoreApplication::translate("SavedData", " Warehouse", nullptr));
        DeleteVP->setText(QCoreApplication::translate("SavedData", "Delete", nullptr));
        VPLine->setPlaceholderText(QCoreApplication::translate("SavedData", "   Search V P", nullptr));
        pushButton_3->setText(QString());
        DeleteTruck->setText(QCoreApplication::translate("SavedData", "Delete", nullptr));
        TruckLine->setPlaceholderText(QCoreApplication::translate("SavedData", "   Search Truck", nullptr));
        pushButton_4->setText(QString());
        DeleteProduct->setText(QCoreApplication::translate("SavedData", "Delete", nullptr));
        ProductLine->setPlaceholderText(QCoreApplication::translate("SavedData", "   Search Product", nullptr));
        pushButton_5->setText(QString());
        DeleteContainer->setText(QCoreApplication::translate("SavedData", "Delete", nullptr));
        ContainerLine->setPlaceholderText(QCoreApplication::translate("SavedData", "   Search Container", nullptr));
        pushButton->setText(QString());
        DeleteWarehouse->setText(QCoreApplication::translate("SavedData", "Delete", nullptr));
        WarehouseLine->setPlaceholderText(QCoreApplication::translate("SavedData", "   Search Warehouse", nullptr));
        pushButton_2->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class SavedData: public Ui_SavedData {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SAVEDDATA_H
