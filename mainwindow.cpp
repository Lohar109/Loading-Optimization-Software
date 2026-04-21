#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "saveddata.h"

#include <QColorDialog>
#include <QMessageBox>

#include <QIntValidator>
#include <QDoubleValidator>

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QIODevice>

#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DCore/QEntity>
#include <Qt3DExtras/QOrbitCameraController>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DCore/QTransform>
#include <QPropertyAnimation>
#include <Qt3DRender/QCamera>
#include <Qt3DExtras/QCylinderMesh>
#include <QFileDialog>

#include <Qt3DRender/QRenderSettings>
#include <Qt3DRender/QRenderSurfaceSelector>

#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <Qt3DCore/QEntity>

#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>

#include <QPixmap>
#include <QPainter>
#include <QBuffer>
#include <QTextDocument>
#include <QFileDialog>
#include <QPrinter>
#include <QMessageBox>
#include <QDateTime>

QString registeredUserName = "";
QString registeredCompanyName = "";
QString registeredEmail = "";
QString registeredMobile = "";

QColor selectedColor1;
QColor selectedColor2;
QColor selectedColor3;
QColor selectedColor4;
QColor selectedColor5;
QColor selectedColor6;
QColor selectedColor7;
QColor selectedColor8;
QColor selectedColor9;
QColor selectedColor10;
QColor selectedColor11;
QColor selectedColor12;
QSet<QString> selectedColorsSet;

QString str[10][8];

QVector<ContainerProductInfo> ContainerProducts;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QStringList headers = {"Type", "Name", "Volume(m³)", "Weight(kg)", "Qty", "Color"};
    ui->ContainerProducts->setColumnCount(6);
    ui->ContainerProducts->setHeaderLabels(headers);

    ui->ContainerProducts->setColumnWidth(0, 100);
    ui->ContainerProducts->setColumnWidth(1, 150);
    ui->ContainerProducts->setColumnWidth(2, 100);
    ui->ContainerProducts->setColumnWidth(3, 100);
    ui->ContainerProducts->setColumnWidth(4, 50);
    ui->ContainerProducts->setColumnWidth(5, 50);

    loadVPDataIntoTree();

    loadProductsIntoTree();

    loadTruckDataIntoTree();

    loadContainerDataIntoTree();

    loadWarehouseDataIntoTree();

    ui->stackedWidget->setCurrentIndex(3);
    setBoldButton(ui->HomeButton);

    QWidget *page = ui->stackedWidget->widget(3);

    page->setStyleSheet("background-image: url(:/icons/geometry_4_da738ef8c5.png);"
                        "background-position: center;"
                        "background-repeat: no-repeat;"
                        "background-size: cover;");

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(page);
    page->setGraphicsEffect(effect);

    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(1000);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
    ui->SelectAdd->hide();
    ui->widgetAddProduct->hide();

    // select color unique

    connect(ui->Color1, &QPushButton::clicked, this, &MainWindow::handleColorPick1);
    connect(ui->Color2, &QPushButton::clicked, this, &MainWindow::handleColorPick2);
    connect(ui->Color3, &QPushButton::clicked, this, &MainWindow::handleColorPick3);
    connect(ui->Color4, &QPushButton::clicked, this, &MainWindow::handleColorPick4);
    connect(ui->Color5, &QPushButton::clicked, this, &MainWindow::handleColorPick5);
    connect(ui->Color6, &QPushButton::clicked, this, &MainWindow::handleColorPick6);
    connect(ui->Color7, &QPushButton::clicked, this, &MainWindow::handleColorPick7);
    connect(ui->Color8, &QPushButton::clicked, this, &MainWindow::handleColorPick8);
    connect(ui->Color9, &QPushButton::clicked, this, &MainWindow::handleColorPick9);
    connect(ui->Color10, &QPushButton::clicked, this, &MainWindow::handleColorPick10);
    connect(ui->SelectProductColor, &QPushButton::clicked, this, &MainWindow::handleColorPick12);

    QIntValidator *intValidator = new QIntValidator(0, 100000, this); // int validator

    QDoubleValidator *doubleValidator = new QDoubleValidator(0, 100000.000, 3, this); // int validator

    // validate all over fileds

    ui->Length1->setValidator(intValidator);
    ui->Width1->setValidator(intValidator);
    ui->Height1->setValidator(intValidator);
    ui->Weight1->setValidator(intValidator);
    ui->Qty1->setValidator(intValidator);

    ui->Length2->setValidator(intValidator);
    ui->Width2->setValidator(intValidator);
    ui->Height2->setValidator(intValidator);
    ui->Weight2->setValidator(intValidator);
    ui->Qty2->setValidator(intValidator);

    ui->Length3->setValidator(intValidator);
    ui->Width3->setValidator(intValidator);
    ui->Height3->setValidator(intValidator);
    ui->Weight3->setValidator(intValidator);
    ui->Qty3->setValidator(intValidator);

    ui->Length4->setValidator(intValidator);
    ui->Width4->setValidator(intValidator);
    ui->Height4->setValidator(intValidator);
    ui->Weight4->setValidator(intValidator);
    ui->Qty4->setValidator(intValidator);

    ui->Length5->setValidator(intValidator);
    ui->Width5->setValidator(intValidator);
    ui->Height5->setValidator(intValidator);
    ui->Weight5->setValidator(intValidator);
    ui->Qty5->setValidator(intValidator);

    ui->Length6->setValidator(intValidator);
    ui->Width6->setValidator(intValidator);
    ui->Height6->setValidator(intValidator);
    ui->Weight6->setValidator(intValidator);
    ui->Qty6->setValidator(intValidator);

    ui->Length7->setValidator(intValidator);
    ui->Width7->setValidator(intValidator);
    ui->Height7->setValidator(intValidator);
    ui->Weight7->setValidator(intValidator);
    ui->Qty7->setValidator(intValidator);

    ui->Length8->setValidator(intValidator);
    ui->Width8->setValidator(intValidator);
    ui->Height8->setValidator(intValidator);
    ui->Weight8->setValidator(intValidator);
    ui->Qty8->setValidator(intValidator);

    ui->Length9->setValidator(intValidator);
    ui->Width9->setValidator(intValidator);
    ui->Height9->setValidator(intValidator);
    ui->Weight9->setValidator(intValidator);
    ui->Qty9->setValidator(intValidator);

    ui->Length10->setValidator(intValidator);
    ui->Width10->setValidator(intValidator);
    ui->Height10->setValidator(intValidator);
    ui->Weight10->setValidator(intValidator);
    ui->Qty10->setValidator(intValidator);

    ui->DefaultConLength->setValidator(doubleValidator);
    ui->DefaultConWidth->setValidator(doubleValidator);
    ui->DefaultConHeight->setValidator(doubleValidator);
    ui->DefaultConWeight->setValidator(intValidator);

    ui->AddTruckLength->setValidator(doubleValidator);
    ui->AddTruckWidth->setValidator(doubleValidator);
    ui->AddTruckHeight->setValidator(doubleValidator);
    ui->AddTruckWeight->setValidator(intValidator);

    ui->AddContainerLength->setValidator(doubleValidator);
    ui->AddContainerWidth->setValidator(doubleValidator);
    ui->AddContainerHeight->setValidator(doubleValidator);
    ui->AddContainerWeight->setValidator(intValidator);

    ui->AddVPLength->setValidator(doubleValidator);
    ui->AddVPWidth->setValidator(doubleValidator);
    ui->AddVPHeight->setValidator(doubleValidator);
    ui->AddVPWeight->setValidator(intValidator);

    ui->AddWarehouseLength->setValidator(doubleValidator);
    ui->AddWarehouseWidth->setValidator(doubleValidator);
    ui->AddWarehouseHeight->setValidator(doubleValidator);
    ui->AddWarehouseWeight->setValidator(intValidator);

    // hide above 5 fileds

    ui->Pname6->hide();
    ui->Length6->hide();
    ui->Width6->hide();
    ui->Height6->hide();
    ui->Weight6->hide();
    ui->Qty6->hide();
    ui->label_80->hide();
    ui->label_71->hide();
    ui->label_33->hide();
    ui->label_25->hide();
    ui->Color6->hide();
    ui->Line6->hide();
    ui->comboBox6->hide();

    ui->Pname7->hide();
    ui->Length7->hide();
    ui->Width7->hide();
    ui->Height7->hide();
    ui->Weight7->hide();
    ui->Qty7->hide();
    ui->label_81->hide();
    ui->label_70->hide();
    ui->label_35->hide();
    ui->label_26->hide();
    ui->Color7->hide();
    ui->Line7->hide();
    ui->comboBox7->hide();

    ui->Pname8->hide();
    ui->Length8->hide();
    ui->Width8->hide();
    ui->Height8->hide();
    ui->Weight8->hide();
    ui->Qty8->hide();
    ui->label_82->hide();
    ui->label_69->hide();
    ui->label_36->hide();
    ui->label_27->hide();
    ui->Color8->hide();
    ui->Line8->hide();
    ui->comboBox8->hide();

    ui->Pname9->hide();
    ui->Length9->hide();
    ui->Width9->hide();
    ui->Height9->hide();
    ui->Weight9->hide();
    ui->Qty9->hide();
    ui->label_83->hide();
    ui->label_68->hide();
    ui->label_37->hide();
    ui->label_28->hide();
    ui->Color9->hide();
    ui->Line9->hide();
    ui->comboBox9->hide();

    ui->Pname10->hide();
    ui->Length10->hide();
    ui->Width10->hide();
    ui->Height10->hide();
    ui->Weight10->hide();
    ui->Qty10->hide();
    ui->label_84->hide();
    ui->label_67->hide();
    ui->label_38->hide();
    ui->label_29->hide();
    ui->Color10->hide();
    ui->Line10->hide();
    ui->comboBox10->hide();

    // ....................adding css with all fields........................

    ui->ConVolume->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->ConWeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->ConType->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->ConName->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->ProVolume->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->ProWeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color1->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color2->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color3->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color4->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color5->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color6->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color7->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color8->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color9->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Color10->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->SelectProductColor->setStyleSheet(R"(
    QPushButton {
        border: 1px solid #999999;
        border-radius: 12px;
    }
)");

    ui->Pname1->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Pname2->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Pname3->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Pname4->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Pname5->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Pname6->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Pname7->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Pname8->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Pname9->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Pname10->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Length1->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length2->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length3->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length4->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length5->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length6->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length7->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length8->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length9->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Length10->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width1->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width2->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width3->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width4->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width5->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width6->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width7->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width8->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width9->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Width10->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height1->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height2->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height3->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height4->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height5->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height6->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height7->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height8->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height9->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Height10->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight1->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight2->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight3->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight4->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight5->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight6->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight7->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight8->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight9->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Weight10->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty1->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty2->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty3->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty4->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty5->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty6->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty7->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty8->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty9->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->Qty10->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->comboBox1->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox2->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox3->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox4->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox5->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox6->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox7->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox8->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox9->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->comboBox10->setStyleSheet(R"(
    QComboBox {
        border: 2px solid #999999;
        border-radius: 6px;
        font-size: 14px;
        background-color: white;
    }

    QComboBox:drop-down {
        subcontrol-origin: padding;
        subcontrol-position: top right;
        width: 28px;
        border-left: 1px solid #999999;
    }

    QComboBox::down-arrow {
        image: url(:/icons/down-alt-svgrepo-com.svg);
        width: 18px;
        height: 20px;
    }

    QComboBox QAbstractItemView {
        border: 1px solid #999999;
        selection-background-color: #e0f7ff;
        background-color: white;
    }
)");

    ui->ContainerProducts->setStyleSheet(R"(
QTreeWidget {
    border: 1px solid #cccccc;
    border-radius: 8px;
    background-color: #fdfdfd;
    alternate-background-color: #f0f0f0;
    padding: 4px;
    font-size: 14px;
}

QTreeWidget::item {
    padding: 6px;
}

QTreeWidget::item:hover {
    background-color: #d0eaff;
}

QTreeWidget::item:selected {
    background-color: #4ab1c8;
    color: white;
}

QHeaderView::section {
    background-color: #3a87ad;
    color: white;
    padding: 6px;
    font-weight: bold;
    border: none;
}

QScrollBar:vertical {
    border: none;
    background: #eeeeee;
    width: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:vertical {
    background: #888888;
    min-height: 20px;
    border-radius: 5px;
}

QScrollBar::handle:vertical:hover {
    background: #555555;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0;
}

QScrollBar:horizontal {
    border: none;
    background: #eeeeee;
    height: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal {
    background: #888888;
    min-width: 20px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal:hover {
    background: #555555;
}

QScrollBar::add-line:horizontal,
QScrollBar::sub-line:horizontal {
    width: 0;
}
)");

    ui->AddTruckName->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddTruckLength->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddTruckWidth->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddTruckHeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddTruckWeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddContainerName->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddContainerLength->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddContainerWidth->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddContainerHeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddContainerWeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddWarehouseName->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");


    ui->AddWarehouseLength->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddWarehouseWidth->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddWarehouseHeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddWarehouseWeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddVPName->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddVPLength->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddVPWidth->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddVPHeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->AddVPWeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->DefaultConName->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->DefaultConLength->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->DefaultConWidth->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->DefaultConHeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->DefaultConWeight->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->ProductLine->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->TruckLine->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->WarehouseLine->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->VPLine->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    ui->ContainerLine->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 14px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }

)");

    // ......................................................................

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setBoldButton(QPushButton* active)
{
    QList<QPushButton*> buttons = {
        ui->ProductButton,
        ui->ContainerButton,
        ui->LoadingButton,
        ui->SelectVP,
        ui->SelectTruck,
        ui->SelectContainer,
        ui->SelectWarehouse,
        ui->ProductInContainer,
        ui->ProfileButton,
        ui->HomeButton,
        ui->AboutButton,
        ui->ContactButton
    };

    for (QPushButton* btn : buttons) {
        QFont font = btn->font();
        font.setBold(btn == active);
        btn->setFont(font);
    }
}

void MainWindow::on_ProductButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
    setBoldButton(ui->ProductButton);
}


void MainWindow::on_ContainerButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
    setBoldButton(ui->ContainerButton);
}


void MainWindow::on_LoadingButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
    setBoldButton(ui->LoadingButton);
}


void MainWindow::on_SelectVP_clicked() // display vp table for select vp in containr
{
    loadVPDataIntoTree();

    ui->SelectAdd->show();
    ui->SelectAdd->setCurrentIndex(3);
    setBoldButton(ui->SelectVP);

    ui->label_13->hide();
    ui->label_14->hide();
    ui->label_15->hide();
    ui->label_16->hide();
    ui->label_17->hide();
    ui->DefaultConName->hide();
    ui->DefaultConLength->hide();
    ui->DefaultConWidth->hide();
    ui->DefaultConHeight->hide();
    ui->DefaultConWeight->hide();
    ui->label_103->hide();
    ui->label_104->hide();
    ui->label_105->hide();
    ui->label_106->hide();
    ui->ShowDefaultContainer->hide();
    ui->DefaultContainer->hide();
    ui->ClearDefaultContainer->hide();
    ui->SelectDefaultContainer->hide();
    ui->label_34->hide();

    ui->VPTreeWidget->setStyleSheet(R"(
QTreeWidget {
    border: 1px solid #cccccc;
    border-radius: 8px;
    background-color: #fdfdfd;
    alternate-background-color: #f0f0f0;
    padding: 4px;
    font-size: 14px;
}

QTreeWidget::item {
    padding: 6px;
}

QTreeWidget::item:hover {
    background-color: #d0eaff;
}

QTreeWidget::item:selected {
    background-color: #4ab1c8;
    color: white;
}

QHeaderView::section {
    background-color: #3a87ad;
    color: white;
    padding: 6px;
    font-weight: bold;
    border: none;
}

QScrollBar:vertical {
    border: none;
    background: #eeeeee;
    width: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:vertical {
    background: #888888;
    min-height: 20px;
    border-radius: 5px;
}

QScrollBar::handle:vertical:hover {
    background: #555555;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0;
}

QScrollBar:horizontal {
    border: none;
    background: #eeeeee;
    height: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal {
    background: #888888;
    min-width: 20px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal:hover {
    background: #555555;
}

QScrollBar::add-line:horizontal,
QScrollBar::sub-line:horizontal {
    width: 0;
}
)");
}


void MainWindow::on_SelectTruck_clicked() // display Truck table for select Truck in containr
{
    loadTruckDataIntoTree();

    ui->SelectAdd->show();
    ui->SelectAdd->setCurrentIndex(0);
    setBoldButton(ui->SelectTruck);

    ui->label_13->hide();
    ui->label_14->hide();
    ui->label_15->hide();
    ui->label_16->hide();
    ui->label_17->hide();
    ui->DefaultConName->hide();
    ui->DefaultConLength->hide();
    ui->DefaultConWidth->hide();
    ui->DefaultConHeight->hide();
    ui->DefaultConWeight->hide();
    ui->label_103->hide();
    ui->label_104->hide();
    ui->label_105->hide();
    ui->label_106->hide();
    ui->ShowDefaultContainer->hide();
    ui->DefaultContainer->hide();
    ui->ClearDefaultContainer->hide();
    ui->SelectDefaultContainer->hide();
    ui->label_34->hide();

    ui->TruckTreeWidget->setStyleSheet(R"(
QTreeWidget {
    border: 1px solid #cccccc;
    border-radius: 8px;
    background-color: #fdfdfd;
    alternate-background-color: #f0f0f0;
    padding: 4px;
    font-size: 14px;
}

QTreeWidget::item {
    padding: 6px;
}

QTreeWidget::item:hover {
    background-color: #d0eaff;
}

QTreeWidget::item:selected {
    background-color: #4ab1c8;
    color: white;
}

QHeaderView::section {
    background-color: #3a87ad;
    color: white;
    padding: 6px;
    font-weight: bold;
    border: none;
}

QScrollBar:vertical {
    border: none;
    background: #eeeeee;
    width: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:vertical {
    background: #888888;
    min-height: 20px;
    border-radius: 5px;
}

QScrollBar::handle:vertical:hover {
    background: #555555;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0;
}

QScrollBar:horizontal {
    border: none;
    background: #eeeeee;
    height: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal {
    background: #888888;
    min-width: 20px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal:hover {
    background: #555555;
}

QScrollBar::add-line:horizontal,
QScrollBar::sub-line:horizontal {
    width: 0;
}
)");
}


void MainWindow::on_SelectContainer_clicked() // display Container table for select Container in containr
{
    loadContainerDataIntoTree();

    ui->SelectAdd->show();
    ui->SelectAdd->setCurrentIndex(1);
    setBoldButton(ui->SelectContainer);

    ui->label_13->hide();
    ui->label_14->hide();
    ui->label_15->hide();
    ui->label_16->hide();
    ui->label_17->hide();
    ui->DefaultConName->hide();
    ui->DefaultConLength->hide();
    ui->DefaultConWidth->hide();
    ui->DefaultConHeight->hide();
    ui->DefaultConWeight->hide();
    ui->label_103->hide();
    ui->label_104->hide();
    ui->label_105->hide();
    ui->label_106->hide();
    ui->ShowDefaultContainer->hide();
    ui->DefaultContainer->hide();
    ui->ClearDefaultContainer->hide();
    ui->SelectDefaultContainer->hide();
    ui->label_34->hide();

    ui->ContainerTreeWidget->setStyleSheet(R"(
QTreeWidget {
    border: 1px solid #cccccc;
    border-radius: 8px;
    background-color: #fdfdfd;
    alternate-background-color: #f0f0f0;
    padding: 4px;
    font-size: 14px;
}

QTreeWidget::item {
    padding: 6px;
}

QTreeWidget::item:hover {
    background-color: #d0eaff;
}

QTreeWidget::item:selected {
    background-color: #4ab1c8;
    color: white;
}

QHeaderView::section {
    background-color: #3a87ad;
    color: white;
    padding: 6px;
    font-weight: bold;
    border: none;
}

QScrollBar:vertical {
    border: none;
    background: #eeeeee;
    width: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:vertical {
    background: #888888;
    min-height: 20px;
    border-radius: 5px;
}

QScrollBar::handle:vertical:hover {
    background: #555555;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0;
}

QScrollBar:horizontal {
    border: none;
    background: #eeeeee;
    height: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal {
    background: #888888;
    min-width: 20px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal:hover {
    background: #555555;
}

QScrollBar::add-line:horizontal,
QScrollBar::sub-line:horizontal {
    width: 0;
}
)");
}


void MainWindow::on_SelectWarehouse_clicked() // display warehouse table for select warehouse in containr
{
    loadWarehouseDataIntoTree();

    ui->SelectAdd->show();
    ui->SelectAdd->setCurrentIndex(2);
    setBoldButton(ui->SelectWarehouse);

    ui->label_13->hide();
    ui->label_14->hide();
    ui->label_15->hide();
    ui->label_16->hide();
    ui->label_17->hide();
    ui->DefaultConName->hide();
    ui->DefaultConLength->hide();
    ui->DefaultConWidth->hide();
    ui->DefaultConHeight->hide();
    ui->DefaultConWeight->hide();
    ui->label_103->hide();
    ui->label_104->hide();
    ui->label_105->hide();
    ui->label_106->hide();
    ui->ShowDefaultContainer->hide();
    ui->DefaultContainer->hide();
    ui->ClearDefaultContainer->hide();
    ui->SelectDefaultContainer->hide();
    ui->label_34->hide();

    ui->WarehouseTreeWidget->setStyleSheet(R"(
QTreeWidget {
    border: 1px solid #cccccc;
    border-radius: 8px;
    background-color: #fdfdfd;
    alternate-background-color: #f0f0f0;
    padding: 4px;
    font-size: 14px;
}

QTreeWidget::item {
    padding: 6px;
}

QTreeWidget::item:hover {
    background-color: #d0eaff;
}

QTreeWidget::item:selected {
    background-color: #4ab1c8;
    color: white;
}

QHeaderView::section {
    background-color: #3a87ad;
    color: white;
    padding: 6px;
    font-weight: bold;
    border: none;
}

QScrollBar:vertical {
    border: none;
    background: #eeeeee;
    width: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:vertical {
    background: #888888;
    min-height: 20px;
    border-radius: 5px;
}

QScrollBar::handle:vertical:hover {
    background: #555555;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0;
}

QScrollBar:horizontal {
    border: none;
    background: #eeeeee;
    height: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal {
    background: #888888;
    min-width: 20px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal:hover {
    background: #555555;
}

QScrollBar::add-line:horizontal,
QScrollBar::sub-line:horizontal {
    width: 0;
}
)");
}



void MainWindow::on_ProductInContainer_clicked() // display product table for select product in containr
{
    loadProductsIntoTree();

    ui->widgetAddProduct->show();
    setBoldButton(ui->ProductInContainer);

    ui->ResultPlaceholder->hide();
    ui->label_39->hide();
    ui->label_40->hide();
    ui->label_41->hide();
    ui->label_42->hide();
    ui->label_43->hide();
    ui->label_44->hide();
    ui->label_45->hide();
    ui->label_46->hide();
    ui->label_72->hide();
    ui->label_73->hide();
    ui->ConVolume->hide();
    ui->ConWeight->hide();
    ui->ConType->hide();
    ui->ConName->hide();
    ui->ProVolume->hide();
    ui->ProWeight->hide();

    ui->ProductTreeWidget->setStyleSheet(R"(
QTreeWidget {
    border: 1px solid #cccccc;
    border-radius: 8px;
    background-color: #fdfdfd;
    alternate-background-color: #f0f0f0;
    padding: 4px;
    font-size: 14px;
}

QTreeWidget::item {
    padding: 6px;
}

QTreeWidget::item:hover {
    background-color: #d0eaff;
}

QTreeWidget::item:selected {
    background-color: #4ab1c8;
    color: white;
}

QHeaderView::section {
    background-color: #3a87ad;
    color: white;
    padding: 6px;
    font-weight: bold;
    border: none;
}

QScrollBar:vertical {
    border: none;
    background: #eeeeee;
    width: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:vertical {
    background: #888888;
    min-height: 20px;
    border-radius: 5px;
}

QScrollBar::handle:vertical:hover {
    background: #555555;
}

QScrollBar::add-line:vertical,
QScrollBar::sub-line:vertical {
    height: 0;
}

QScrollBar:horizontal {
    border: none;
    background: #eeeeee;
    height: 10px;
    margin: 0px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal {
    background: #888888;
    min-width: 20px;
    border-radius: 5px;
}

QScrollBar::handle:horizontal:hover {
    background: #555555;
}

QScrollBar::add-line:horizontal,
QScrollBar::sub-line:horizontal {
    width: 0;
}
)");
}


void MainWindow::on_Cancle_clicked() // hide product table
{
    ui->ResultPlaceholder->show();
    ui->label_39->show();
    ui->label_40->show();
    ui->label_41->show();
    ui->label_42->show();
    ui->label_43->show();
    ui->label_44->show();
    ui->label_45->show();
    ui->label_46->show();
    ui->label_72->show();
    ui->label_73->show();
    ui->ConVolume->show();
    ui->ConWeight->show();
    ui->ConType->show();
    ui->ConName->show();
    ui->ProVolume->show();
    ui->ProWeight->show();

    ui->widgetAddProduct->hide();
    setBoldButton(ui->LoadingButton);
}


void MainWindow::on_CancleContainer_clicked() // hide container table
{
    setBoldButton(ui->ContainerButton);

    ui->label_13->show();
    ui->label_14->show();
    ui->label_15->show();
    ui->label_16->show();
    ui->label_17->show();
    ui->DefaultConName->show();
    ui->DefaultConLength->show();
    ui->DefaultConWidth->show();
    ui->DefaultConHeight->show();
    ui->DefaultConWeight->show();
    ui->label_103->show();
    ui->label_104->show();
    ui->label_105->show();
    ui->label_106->show();
    ui->ShowDefaultContainer->show();
    ui->DefaultContainer->show();
    ui->ClearDefaultContainer->show();
    ui->SelectDefaultContainer->show();
    ui->label_34->show();

    ui->SelectAdd->hide();
}


void MainWindow::on_CancleWarehouse_clicked() // hide warehouse table
{
    setBoldButton(ui->ContainerButton);

    ui->label_13->show();
    ui->label_14->show();
    ui->label_15->show();
    ui->label_16->show();
    ui->label_17->show();
    ui->DefaultConName->show();
    ui->DefaultConLength->show();
    ui->DefaultConWidth->show();
    ui->DefaultConHeight->show();
    ui->DefaultConWeight->show();
    ui->label_103->show();
    ui->label_104->show();
    ui->label_105->show();
    ui->label_106->show();
    ui->ShowDefaultContainer->show();
    ui->DefaultContainer->show();
    ui->ClearDefaultContainer->show();
    ui->SelectDefaultContainer->show();
    ui->label_34->show();

    ui->SelectAdd->hide();
}


void MainWindow::on_CancleVP_clicked() // hide vp table
{
    setBoldButton(ui->ContainerButton);

    ui->label_13->show();
    ui->label_14->show();
    ui->label_15->show();
    ui->label_16->show();
    ui->label_17->show();
    ui->DefaultConName->show();
    ui->DefaultConLength->show();
    ui->DefaultConWidth->show();
    ui->DefaultConHeight->show();
    ui->DefaultConWeight->show();
    ui->label_103->show();
    ui->label_104->show();
    ui->label_105->show();
    ui->label_106->show();
    ui->ShowDefaultContainer->show();
    ui->DefaultContainer->show();
    ui->ClearDefaultContainer->show();
    ui->SelectDefaultContainer->show();
    ui->label_34->show();

    ui->SelectAdd->hide();
}


void MainWindow::on_CancleTruck_clicked()  // hide truck table
{
    setBoldButton(ui->ContainerButton);

    ui->label_13->show();
    ui->label_14->show();
    ui->label_15->show();
    ui->label_16->show();
    ui->label_17->show();
    ui->DefaultConName->show();
    ui->DefaultConLength->show();
    ui->DefaultConWidth->show();
    ui->DefaultConHeight->show();
    ui->DefaultConWeight->show();
    ui->label_103->show();
    ui->label_104->show();
    ui->label_105->show();
    ui->label_106->show();
    ui->ShowDefaultContainer->show();
    ui->DefaultContainer->show();
    ui->ClearDefaultContainer->show();
    ui->SelectDefaultContainer->show();
    ui->label_34->show();

    ui->SelectAdd->hide();
}


int count=0;
void MainWindow::on_Add_clicked() // add box if want default 5 filed gives
{
    if(count==0){
        ui->Pname6->show();
        ui->Length6->show();
        ui->Width6->show();
        ui->Height6->show();
        ui->Weight6->show();
        ui->Qty6->show();
        ui->label_80->show();
        ui->label_71->show();
        ui->label_33->show();
        ui->label_25->show();
        ui->Color6->show();
        ui->Line6->show();
        ui->comboBox6->show();
    }

    if(count==1){
        ui->Pname7->show();
        ui->Length7->show();
        ui->Width7->show();
        ui->Height7->show();
        ui->Weight7->show();
        ui->Qty7->show();
        ui->label_81->show();
        ui->label_70->show();
        ui->label_35->show();
        ui->label_26->show();
        ui->Color7->show();
        ui->Line7->show();
        ui->comboBox7->show();
    }

    if(count==2){
        ui->Pname8->show();
        ui->Length8->show();
        ui->Width8->show();
        ui->Height8->show();
        ui->Weight8->show();
        ui->Qty8->show();
        ui->label_82->show();
        ui->label_69->show();
        ui->label_36->show();
        ui->label_27->show();
        ui->Color8->show();
        ui->Line8->show();
        ui->comboBox8->show();
    }

    if(count==3){
        ui->Pname9->show();
        ui->Length9->show();
        ui->Width9->show();
        ui->Height9->show();
        ui->Weight9->show();
        ui->Qty9->show();
        ui->label_83->show();
        ui->label_68->show();
        ui->label_37->show();
        ui->label_28->show();
        ui->Color9->show();
        ui->Line9->show();
        ui->comboBox9->show();
    }

    if(count==4){
        ui->Pname10->show();
        ui->Length10->show();
        ui->Width10->show();
        ui->Height10->show();
        ui->Weight10->show();
        ui->Qty10->show();
        ui->label_84->show();
        ui->label_67->show();
        ui->label_38->show();
        ui->label_29->show();
        ui->Color10->show();
        ui->Line10->show();
        ui->comboBox10->show();
    }

    count++;
}


void MainWindow::on_DeleteAll_clicked() // after insert data into container then clear other fileds because only 5 fileds dispaly
{
    count = 0;

    MainWindow::on_Line1_clicked();
    MainWindow::on_Line2_clicked();
    MainWindow::on_Line3_clicked();
    MainWindow::on_Line4_clicked();
    MainWindow::on_Line5_clicked();
    MainWindow::on_Line6_clicked();
    MainWindow::on_Line7_clicked();
    MainWindow::on_Line8_clicked();
    MainWindow::on_Line9_clicked();
    MainWindow::on_Line10_clicked();

    ui->Pname6->hide();
    ui->Length6->hide();
    ui->Width6->hide();
    ui->Height6->hide();
    ui->Weight6->hide();
    ui->Qty6->hide();
    ui->label_80->hide();
    ui->label_71->hide();
    ui->label_33->hide();
    ui->label_25->hide();
    ui->Color6->hide();
    ui->Line6->hide();
    ui->comboBox6->hide();

    ui->Pname7->hide();
    ui->Length7->hide();
    ui->Width7->hide();
    ui->Height7->hide();
    ui->Weight7->hide();
    ui->Qty7->hide();
    ui->label_81->hide();
    ui->label_70->hide();
    ui->label_35->hide();
    ui->label_26->hide();
    ui->Color7->hide();
    ui->Line7->hide();
    ui->comboBox7->hide();

    ui->Pname8->hide();
    ui->Length8->hide();
    ui->Width8->hide();
    ui->Height8->hide();
    ui->Weight8->hide();
    ui->Qty8->hide();
    ui->label_82->hide();
    ui->label_69->hide();
    ui->label_36->hide();
    ui->label_27->hide();
    ui->Color8->hide();
    ui->Line8->hide();
    ui->comboBox8->hide();

    ui->Pname9->hide();
    ui->Length9->hide();
    ui->Width9->hide();
    ui->Height9->hide();
    ui->Weight9->hide();
    ui->Qty9->hide();
    ui->label_83->hide();
    ui->label_68->hide();
    ui->label_37->hide();
    ui->label_28->hide();
    ui->Color9->hide();
    ui->Line9->hide();
    ui->comboBox9->hide();

    ui->Pname10->hide();
    ui->Length10->hide();
    ui->Width10->hide();
    ui->Height10->hide();
    ui->Weight10->hide();
    ui->Qty10->hide();
    ui->label_84->hide();
    ui->label_67->hide();
    ui->label_38->hide();
    ui->label_29->hide();
    ui->Color10->hide();
    ui->Line10->hide();
    ui->comboBox10->hide();

}


void MainWindow::handleColorPick1() { // get color from default product
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }


    selectedColorsSet.remove(selectedColor1.name().toLower());

    selectedColor1 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color1->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));

}



void MainWindow::handleColorPick2() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor2.name().toLower());

    selectedColor2 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color2->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));
}


void MainWindow::handleColorPick3() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor3.name().toLower());

    selectedColor3 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color3->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));
}


void MainWindow::handleColorPick4() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor4.name().toLower());

    selectedColor4 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color4->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));

}


void MainWindow::handleColorPick5() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor5.name().toLower());

    selectedColor5 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color5->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));
}


void MainWindow::handleColorPick6() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor6.name().toLower());

    selectedColor6 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color6->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));
}


void MainWindow::handleColorPick7() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor7.name().toLower());

    selectedColor7 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color7->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));
}


void MainWindow::handleColorPick8() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor8.name().toLower());

    selectedColor8 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color8->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));
}


void MainWindow::handleColorPick9() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor9.name().toLower());

    selectedColor9 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color9->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));

}


void MainWindow::handleColorPick10() // get color from default product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor10.name().toLower());

    selectedColor10 = color;
    selectedColorsSet.insert(colorHex);

    ui->Color10->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999; border-radius: 15px;").arg(colorHex));
}


void MainWindow::handleColorPick12() // get color from table selected product
{
    QColor color = QColorDialog::getColor();
    if (!color.isValid()) return;

    QString colorHex = color.name().toLower();

    if (selectedColorsSet.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color has already been selected. Please choose a unique color.");
        return;
    }

    selectedColorsSet.remove(selectedColor12.name().toLower());

    selectedColor12 = color;
    selectedColorsSet.insert(colorHex);

    ui->SelectProductColor->setStyleSheet(QString("background-color: %1; color: black;border: 1px solid #999999;border-radius: 15px;").arg(colorHex));

    ui->SelectProductforLoading->setEnabled(true);

}


void MainWindow::clearProductRow(int row) // clear inserted information in product
{
    QString index = QString::number(row);

    QStringList fieldNames = {"Pname", "Length", "Width", "Height", "Weight", "Qty"};
    for (const QString& field : fieldNames) {
        QLineEdit* edit = findChild<QLineEdit*>(field + index);
        if (edit) edit->clear();
    }

    QPushButton* colorButton = findChild<QPushButton*>("Color" + index);
    if (colorButton) {
        colorButton->setStyleSheet("background-color: white; border: 1px solid #999999; border-radius: 12px;");
    }

    QComboBox* combo = findChild<QComboBox*>("comboBox" + index);
    if (combo) combo->setCurrentIndex(-1);

    for (int j = 0; j < 6; ++j)
        str[row - 1][j].clear();
}


void MainWindow::on_Line1_clicked() // clear inserted information in product
{
    clearProductRow(1);
}


void MainWindow::on_Line2_clicked() // clear inserted information in product
{
    clearProductRow(2);
}


void MainWindow::on_Line3_clicked() // clear inserted information in product
{
    clearProductRow(3);
}


void MainWindow::on_Line4_clicked() // clear inserted information in product
{
    clearProductRow(4);
}


void MainWindow::on_Line5_clicked() // clear inserted information in product
{
    clearProductRow(5);
}


void MainWindow::on_Line6_clicked() // clear inserted information in product
{
    clearProductRow(6);
}


void MainWindow::on_Line7_clicked() // clear inserted information in product
{
    clearProductRow(7);
}


void MainWindow::on_Line8_clicked() // clear inserted information in product
{
    clearProductRow(8);
}


void MainWindow::on_Line9_clicked() // clear inserted information in product
{
    clearProductRow(9);
}


void MainWindow::on_Line10_clicked() // clear inserted information in product
{
    clearProductRow(10);
}


void MainWindow::on_ClearDefaultContainer_clicked() // clear default contaner
{
    ui->DefaultConName->clear();
    ui->DefaultConLength->clear();
    ui->DefaultConWidth->clear();
    ui->DefaultConHeight->clear();
    ui->DefaultConWeight->clear();

    QLayout *existingLayout = ui->DefaultContainer->layout();
    if (existingLayout) {
        QLayoutItem* item;
        while ((item = existingLayout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->deleteLater();
            }
            delete item;
        }
        delete existingLayout;
    }
}


Qt3DCore::QEntity* MainWindow::createColoredBox(Qt3DCore::QEntity* root, float length, float height, float width, const QColor &color)
{ // give color to box in container
    if (!root) {
        return nullptr;
    }

    auto* entity = new Qt3DCore::QEntity(root);
    auto* mesh = new Qt3DExtras::QCuboidMesh();
    auto* material = new Qt3DExtras::QPhongMaterial();

    if (!entity || !mesh || !material) {
        delete entity;
        delete mesh;
        delete material;
        return nullptr;
    }

    mesh->setXExtent(length);
    mesh->setYExtent(height);
    mesh->setZExtent(width);
    material->setDiffuse(color);

    entity->addComponent(mesh);
    entity->addComponent(material);
    return entity;
}



bool doesOverlap(const PlacedBox& a, const PlacedBox& b) {
    return !(
        a.x + a.length <= b.x || b.x + b.length <= a.x ||
        a.y + a.height <= b.y || b.y + b.height <= a.y ||
        a.z + a.width  <= b.z || b.z + b.width  <= a.z
        );
}

bool fitsInBounds(const ExtremePoint& pt, float len, float hei, float wid,
                  float containerLength, float containerHeight, float containerWidth) {
    return pt.x + len <= containerLength &&
           pt.y + hei <= containerHeight &&
           pt.z + wid <= containerWidth;
}


void MainWindow::render3DContainerView() // container view with boxes
{
    if (!container3DView)
        container3DView = new Qt3DExtras::Qt3DWindow();

    QWidget* containerWidget = QWidget::createWindowContainer(container3DView);
    containerWidget->setMinimumSize(ui->ResultPlaceholder->size());
    containerWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    if (ui->ResultPlaceholder->layout()) {
        QLayoutItem* item;
        while ((item = ui->ResultPlaceholder->layout()->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete ui->ResultPlaceholder->layout();
    }

    QHBoxLayout* layout = new QHBoxLayout();
    layout->addWidget(containerWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    ui->ResultPlaceholder->setLayout(layout);

    container3DView->setRootEntity(rootEntity);

    Qt3DRender::QCamera* camera = container3DView->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(containerLength * 2, containerHeight * 2, containerWidth * 2));
    camera->setViewCenter(QVector3D(containerLength / 2, containerHeight / 2, containerWidth / 2));

    Qt3DExtras::QOrbitCameraController* camController = new Qt3DExtras::QOrbitCameraController(rootEntity);
    camController->setCamera(camera);
}


void MainWindow::on_AddInContainer_clicked() // insert product into the container
{

    QString containerName = ui->ConName->text().trimmed();

    if (containerName.isEmpty()) {
        QMessageBox::warning(this, "No Container Selected", "Please select a container before adding products.");
        return;
    }

    str[0][0] = ui -> Pname1 -> text();
    str[0][1] = ui -> Length1 -> text();
    str[0][2] = ui -> Width1 -> text();
    str[0][3] = ui -> Height1 -> text();
    str[0][4] = ui -> Weight1 -> text();
    str[0][5] = ui -> Qty1 -> text();
    str[0][6] =  selectedColor1.name();
    str[0][7] = ui->comboBox1->currentText();

    str[1][0]  = ui -> Pname2 -> text();
    str[1][1]  = ui -> Length2 -> text();
    str[1][2]  = ui -> Width2 -> text();
    str[1][3]  = ui -> Height2 -> text();
    str[1][4]  = ui -> Weight2 -> text();
    str[1][5]  = ui -> Qty2 -> text();
    str[1][6]  =  selectedColor2.name();
    str[1][7] = ui->comboBox2->currentText();

    str[2][0]  = ui -> Pname3 -> text();
    str[2][1]  = ui -> Length3 -> text();
    str[2][2]  = ui -> Width3 -> text();
    str[2][3]  = ui -> Height3 -> text();
    str[2][4]  = ui -> Weight3 -> text();
    str[2][5]  = ui -> Qty3 -> text();
    str[2][6]  =  selectedColor3.name();
    str[2][7] = ui->comboBox3->currentText();

    str[3][0]  = ui -> Pname4 -> text();
    str[3][1]  = ui -> Length4 -> text();
    str[3][2]  = ui -> Width4 -> text();
    str[3][3]  = ui -> Height4 -> text();
    str[3][4]  = ui -> Weight4 -> text();
    str[3][5]  = ui -> Qty4 -> text();
    str[3][6]  =  selectedColor4.name();
    str[3][7] = ui->comboBox4->currentText();

    str[4][0]  = ui -> Pname5 -> text();
    str[4][1]  = ui -> Length5 -> text();
    str[4][2]  = ui -> Width5 -> text();
    str[4][3]  = ui -> Height5 -> text();
    str[4][4]  = ui -> Weight5 -> text();
    str[4][5]  = ui -> Qty5 -> text();
    str[4][6]  =  selectedColor5.name();
    str[4][7] = ui->comboBox5->currentText();

    str[5][0]  = ui -> Pname6 -> text();
    str[5][1]  = ui -> Length6 -> text();
    str[5][2]  = ui -> Width6 -> text();
    str[5][3]  = ui -> Height6 -> text();
    str[5][4]  = ui -> Weight6 -> text();
    str[5][5]  = ui -> Qty6 -> text();
    str[5][6]  =  selectedColor6.name();
    str[5][7] = ui->comboBox6->currentText();

    str[6][0]  = ui -> Pname7 -> text();
    str[6][1]  = ui -> Length7 -> text();
    str[6][2]  = ui -> Width7 -> text();
    str[6][3]  = ui -> Height7 -> text();
    str[6][4]  = ui -> Weight7 -> text();
    str[6][5]  = ui -> Qty7 -> text();
    str[6][6]  =  selectedColor7.name();
    str[6][7] = ui->comboBox7->currentText();

    str[7][0]  = ui -> Pname8 -> text();
    str[7][1]  = ui -> Length8 -> text();
    str[7][2]  = ui -> Width8 -> text();
    str[7][3]  = ui -> Height8 -> text();
    str[7][4]  = ui -> Weight8 -> text();
    str[7][5]  = ui -> Qty8 -> text();
    str[7][6]  =  selectedColor8.name();
    str[7][7] = ui->comboBox8->currentText();

    str[8][0]  = ui -> Pname9 -> text();
    str[8][1]  = ui -> Length9 -> text();
    str[8][2]  = ui -> Width9 -> text();
    str[8][3]  = ui -> Height9 -> text();
    str[8][4]  = ui -> Weight9 -> text();
    str[8][5]  = ui -> Qty9 -> text();
    str[8][6]  =  selectedColor9.name();
    str[8][7] = ui->comboBox9->currentText();

    str[9][0]  = ui -> Pname10 -> text();
    str[9][1]  = ui -> Length10 -> text();
    str[9][2]  = ui -> Width10 -> text();
    str[9][3]  = ui -> Height10 -> text();
    str[9][4]  = ui -> Weight10 -> text();
    str[9][5]  = ui -> Qty10 -> text();
    str[9][6]  =  selectedColor10.name();
    str[9][7] = ui->comboBox10->currentText();

    bool hasFormProducts = false;
    for (int i = 0; i < 10; ++i) {
        bool hasAnyField = false, hasAllFields = true;
        for (int j = 0; j < 8; ++j) {
            QString val = str[i][j].trimmed();
            if (!val.isEmpty() && !(j == 6 && val.toLower() == "#000000")) hasAnyField = true;
            if (val.isEmpty() || (j == 6 && val.toLower() == "#000000")) hasAllFields = false;
        }
        if (hasAnyField && !hasAllFields) {
            QMessageBox::warning(this, "Incomplete Product", QString("Please complete all fields for Product %1.").arg(i + 1));
            return;
        }
        if (hasAllFields) hasFormProducts = true;
    }

    for (int i = 0; i < 10; ++i) {
        if (str[i][0].trimmed().isEmpty()) continue;

        LoadedProduct p;
        p.type     = str[i][7];
        p.name     = str[i][0];
        p.length   = str[i][1].toFloat() / 100.0f;
        p.width    = str[i][2].toFloat() / 100.0f;
        p.height   = str[i][3].toFloat() / 100.0f;
        p.weight   = str[i][4].toFloat();
        p.quantity = str[i][5].toInt();
        p.color    = QColor(str[i][6]);

        addProductToContainerProducts(p, "Form");  // 👈 fixed call
    }


    if (!hasFormProducts && loadedProducts.isEmpty()) {
        QMessageBox::warning(this, "No Products", "Please add a product from ProductTreeWidget or fill at least one product in the form.");
        return;
    }

    renderAllProductsIntoContainer();

    ui->stackedWidget->setCurrentIndex(2);
    setBoldButton(ui->LoadingButton);
}

void MainWindow::on_SaveProduct_clicked() // save product button click
{
    fillStrArrayFromUI();

    bool hasProduct = false;
    for (int i = 0; i < 10; ++i) {
        if (!str[i][0].trimmed().isEmpty()) {
            hasProduct = true;
            break;
        }
    }

    if (!hasProduct) {
        QMessageBox::warning(this, "Missing Field", "Enter at least 1 Product!");
        return;
    }

    QFile saveFile("products_data.json");
    QJsonArray productArray;

    if (saveFile.exists()) {
        if (saveFile.open(QIODevice::ReadOnly)) {
            QByteArray data = saveFile.readAll();
            QJsonDocument loadDoc = QJsonDocument::fromJson(data);
            QJsonObject root = loadDoc.object();
            if (root.contains("products") && root["products"].isArray()) {
                productArray = root["products"].toArray();
            }
            saveFile.close();
        }
    }

    QStringList duplicateNames;
    int savedCount = 0;

    for (int i = 0; i < 10; ++i) {
        if (!str[i][0].isEmpty()) {
            QJsonObject productObj;
            productObj["name"]     = str[i][0];
            productObj["length"]   = str[i][1].toInt();
            productObj["width"]    = str[i][2].toInt();
            productObj["height"]   = str[i][3].toInt();
            productObj["weight"]   = str[i][4].toInt();
            productObj["quantity"] = str[i][5].toInt();

            QComboBox* combo = findChild<QComboBox*>("comboBox" + QString::number(i + 1));
            productObj["type"] = combo ? combo->currentText().trimmed() : "";

            bool isDuplicate = false;
            for (const QJsonValue &val : productArray) {
                QJsonObject existing = val.toObject();
                if (existing["name"].toString().compare(productObj["name"].toString(), Qt::CaseInsensitive) == 0) {
                    isDuplicate = true;
                    break;
                }
            }

            if (isDuplicate) {
                duplicateNames.append(productObj["name"].toString());
            } else {
                productArray.append(productObj);
                savedCount++;
            }
        }
    }

    QJsonObject rootObj;
    rootObj["products"] = productArray;
    QJsonDocument saveDoc(rootObj);

    if (!saveFile.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Save Error", "Could not open file to write.");
        return;
    }

    saveFile.write(saveDoc.toJson(QJsonDocument::Indented));
    saveFile.close();

    QString message;
    if (savedCount > 0)
        message += QString::number(savedCount) + " product(s) saved successfully.\n";

    if (!duplicateNames.isEmpty())
        message += "\nDuplicate product(s) skipped:\n" + duplicateNames.join(", ");

    if (message.isEmpty())
        message = "No new products were saved.";

    QMessageBox::information(this, "Save Result", message);

    on_DeleteAll_clicked();

    loadProductsIntoTree();
}


void MainWindow::fillStrArrayFromUI()
{
    str[0][0] = ui->Pname1->text();
    str[0][1] = ui->Length1->text();
    str[0][2] = ui->Width1->text();
    str[0][3] = ui->Height1->text();
    str[0][4] = ui->Weight1->text();
    str[0][5] = ui->Qty1->text();
    str[0][6] = ui->Color1->palette().button().color().name();
    str[0][7] = ui->comboBox1->currentText();

    str[1][0] = ui->Pname2->text();
    str[1][1] = ui->Length2->text();
    str[1][2] = ui->Width2->text();
    str[1][3] = ui->Height2->text();
    str[1][4] = ui->Weight2->text();
    str[1][5] = ui->Qty2->text();
    str[1][6] = ui->Color2->palette().button().color().name();
    str[1][7] = ui->comboBox2->currentText();

    str[2][0] = ui->Pname3->text();
    str[2][1] = ui->Length3->text();
    str[2][2] = ui->Width3->text();
    str[2][3] = ui->Height3->text();
    str[2][4] = ui->Weight3->text();
    str[2][5] = ui->Qty3->text();
    str[2][6] = ui->Color3->palette().button().color().name();
    str[2][7] = ui->comboBox3->currentText();

    str[3][0] = ui->Pname4->text();
    str[3][1] = ui->Length4->text();
    str[3][2] = ui->Width4->text();
    str[3][3] = ui->Height4->text();
    str[3][4] = ui->Weight4->text();
    str[3][5] = ui->Qty4->text();
    str[3][6] = ui->Color4->palette().button().color().name();
    str[3][7] = ui->comboBox4->currentText();

    str[4][0] = ui->Pname5->text();
    str[4][1] = ui->Length5->text();
    str[4][2] = ui->Width5->text();
    str[4][3] = ui->Height5->text();
    str[4][4] = ui->Weight5->text();
    str[4][5] = ui->Qty5->text();
    str[4][6] = ui->Color5->palette().button().color().name();
    str[4][7] = ui->comboBox5->currentText();

    str[5][0] = ui->Pname6->text();
    str[5][1] = ui->Length6->text();
    str[5][2] = ui->Width6->text();
    str[5][3] = ui->Height6->text();
    str[5][4] = ui->Weight6->text();
    str[5][5] = ui->Qty6->text();
    str[5][6] = ui->Color6->palette().button().color().name();
    str[5][7] = ui->comboBox6->currentText();

    str[6][0] = ui->Pname7->text();
    str[6][1] = ui->Length7->text();
    str[6][2] = ui->Width7->text();
    str[6][3] = ui->Height7->text();
    str[6][4] = ui->Weight7->text();
    str[6][5] = ui->Qty7->text();
    str[6][6] = ui->Color7->palette().button().color().name();
    str[6][7] = ui->comboBox7->currentText();

    str[7][0] = ui->Pname8->text();
    str[7][1] = ui->Length8->text();
    str[7][2] = ui->Width8->text();
    str[7][3] = ui->Height8->text();
    str[7][4] = ui->Weight8->text();
    str[7][5] = ui->Qty8->text();
    str[7][6] = ui->Color8->palette().button().color().name();
    str[7][7] = ui->comboBox8->currentText();

    str[8][0] = ui->Pname9->text();
    str[8][1] = ui->Length9->text();
    str[8][2] = ui->Width9->text();
    str[8][3] = ui->Height9->text();
    str[8][4] = ui->Weight9->text();
    str[8][5] = ui->Qty9->text();
    str[8][6] = ui->Color9->palette().button().color().name();
    str[8][7] = ui->comboBox9->currentText();

    str[9][0] = ui->Pname10->text();
    str[9][1] = ui->Length10->text();
    str[9][2] = ui->Width10->text();
    str[9][3] = ui->Height10->text();
    str[9][4] = ui->Weight10->text();
    str[9][5] = ui->Qty10->text();
    str[9][6] = ui->Color10->palette().button().color().name();
    str[9][7] = ui->comboBox10->currentText();

}


void MainWindow::loadProductsIntoTree() // insert product data into table
{
    QFile loadFile("products_data.json");

    if (!loadFile.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Load Error", "Could not open products_data.json");
        return;
    }

    QByteArray data = loadFile.readAll();
    loadFile.close();

    QJsonDocument loadDoc = QJsonDocument::fromJson(data);
    QJsonObject rootObj = loadDoc.object();

    if (!rootObj.contains("products") || !rootObj["products"].isArray()) {
        QMessageBox::warning(this, "Invalid Format", "products_data.json is corrupted or missing 'products'.");
        return;
    }

    QJsonArray productArray = rootObj["products"].toArray();

    ui->ProductTreeWidget->clear();
    ui->ProductTreeWidget->setColumnCount(7);

    QStringList headers = {"Type", "Name", "Length", "Width", "Height", "Weight", "Qty"};
    ui->ProductTreeWidget->setHeaderLabels(headers);

    for (const QJsonValue &value : productArray) {
        QJsonObject obj = value.toObject();

        QString type = obj["type"].toString();
        QString name = obj["name"].toString();

        QTreeWidgetItem *item = new QTreeWidgetItem();
        item->setText(0, type);

        QIcon icon;
        if (type.compare("Box", Qt::CaseInsensitive) == 0) {
            icon = QIcon(":/icons/box-minimalistic-svgrepo-com.svg");
        } else if (type.compare("Sacks", Qt::CaseInsensitive) == 0) {
            icon = QIcon(":/icons/knotted-sack-icon.svg");
        } else if (type.compare("Bag", Qt::CaseInsensitive) == 0) {
            icon = QIcon(":/icons/bag-svgrepo-com.svg");
        } else if (type.compare("Barrel", Qt::CaseInsensitive) == 0) {
            icon = QIcon(":/icons/barrel-svgrepo-com.svg");
        } else if (type.compare("Pipe", Qt::CaseInsensitive) == 0) {
            icon = QIcon(":/icons/toilet-paper-3-svgrepo-com.svg");
        } else {
            icon = QIcon(":/icons/default-icon.png");
        }

        item->setIcon(0, icon);

        item->setText(1, name);
        item->setText(2, QString::number(obj["length"].toInt()));
        item->setText(3, QString::number(obj["width"].toInt()));
        item->setText(4, QString::number(obj["height"].toInt()));
        item->setText(5, QString::number(obj["weight"].toInt()));
        item->setText(6, QString::number(obj["quantity"].toInt()));

        ui->ProductTreeWidget->addTopLevelItem(item);
    }

    ui->ProductTreeWidget->setHeaderLabels(headers);

    ui->ProductTreeWidget->setColumnWidth(0, 100);
    ui->ProductTreeWidget->setColumnWidth(1, 190);
    ui->ProductTreeWidget->setColumnWidth(2, 80);
    ui->ProductTreeWidget->setColumnWidth(3, 80);
    ui->ProductTreeWidget->setColumnWidth(4, 80);
    ui->ProductTreeWidget->setColumnWidth(5, 80);
    ui->ProductTreeWidget->setColumnWidth(6, 60);

}



void MainWindow::on_VPSave_clicked() // vp save button click
{
    QString name   = ui->AddVPName->text().trimmed();
    QString length = ui->AddVPLength->text().trimmed();
    QString width  = ui->AddVPWidth->text().trimmed();
    QString height = ui->AddVPHeight->text().trimmed();
    QString weight = ui->AddVPWeight->text().trimmed();

    if (name.isEmpty() || length.isEmpty() || width.isEmpty() || height.isEmpty() || weight.isEmpty()) {
        QMessageBox::warning(this, "Missing Field", "Please fill all VP fields.");
        return;
    }

    QFile file("vp_data.json");
    QJsonArray vpArray;

    if (file.exists()) {
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);
            QJsonObject root = doc.object();
            if (root.contains("vp") && root["vp"].isArray()) {
                vpArray = root["vp"].toArray();
            }
            file.close();
        }
    }

    for (const QJsonValue &val : vpArray) {
        QJsonObject obj = val.toObject();
        if (obj["name"].toString().compare(name, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, "Duplicate VP", "VP with this name already exists.");
            return;
        }
    }

    QJsonObject newVP;
    newVP["name"]   = name;
    newVP["length"] = length.toFloat();
    newVP["width"]  = width.toFloat();
    newVP["height"] = height.toFloat();
    newVP["weight"] = weight.toFloat();

    vpArray.append(newVP);

    QJsonObject rootObj;
    rootObj["vp"] = vpArray;
    QJsonDocument saveDoc(rootObj);

    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Save Error", "Failed to open file for writing.");
        return;
    }

    file.write(saveDoc.toJson(QJsonDocument::Indented));
    file.close();

    QMessageBox::information(this, "Saved", "VP saved successfully.");

    ui->AddVPName->clear();
    ui->AddVPLength->clear();
    ui->AddVPWidth->clear();
    ui->AddVPHeight->clear();
    ui->AddVPWeight->clear();

    loadVPDataIntoTree();
}


void MainWindow::loadVPDataIntoTree() // insert vp data into table
{
    ui->VPTreeWidget->clear();

    QStringList headers = {"Name", "Length", "Width", "Height", "Weight"};
    ui->VPTreeWidget->setColumnCount(headers.size());
    ui->VPTreeWidget->setHeaderLabels(headers);
    ui->VPTreeWidget->setAlternatingRowColors(true);

    ui->VPTreeWidget->setColumnWidth(0, 280);
    ui->VPTreeWidget->setColumnWidth(1, 110);
    ui->VPTreeWidget->setColumnWidth(2, 110);
    ui->VPTreeWidget->setColumnWidth(3, 110);
    ui->VPTreeWidget->setColumnWidth(4, 110);

    QFile file("vp_data.json");

    if (!file.exists()) {
        return;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Cannot open vp_data.json for reading.");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return;

    QJsonObject root = doc.object();
    if (!root.contains("vp") || !root["vp"].isArray()) return;

    QJsonArray vpArray = root["vp"].toArray();
    for (const QJsonValue &val : vpArray) {
        QJsonObject obj = val.toObject();

        QString name   = obj["name"].toString();
        QString length = QString::number(obj["length"].toDouble());
        QString width  = QString::number(obj["width"].toDouble());
        QString height = QString::number(obj["height"].toDouble());
        QString weight = QString::number(obj["weight"].toDouble());

        QTreeWidgetItem *item = new QTreeWidgetItem(ui->VPTreeWidget);
        item->setText(0, name);
        item->setText(1, length);
        item->setText(2, width);
        item->setText(3, height);
        item->setText(4, weight);
    }
}

void MainWindow::on_TruckSave_clicked() // truck save button click
{
    QString name   = ui->AddTruckName->text().trimmed();
    QString length = ui->AddTruckLength->text().trimmed();
    QString width  = ui->AddTruckWidth->text().trimmed();
    QString height = ui->AddTruckHeight->text().trimmed();
    QString weight = ui->AddTruckWeight->text().trimmed();

    if (name.isEmpty() || length.isEmpty() || width.isEmpty() || height.isEmpty() || weight.isEmpty()) {
        QMessageBox::warning(this, "Missing Field", "Please fill all Truck fields.");
        return;
    }

    QFile file("truck_data.json");
    QJsonArray truckArray;

    if (file.exists()) {
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);
            QJsonObject root = doc.object();
            if (root.contains("trucks") && root["trucks"].isArray()) {
                truckArray = root["trucks"].toArray();
            }
            file.close();
        }
    }

    for (const QJsonValue &val : truckArray) {
        QJsonObject obj = val.toObject();
        if (obj["name"].toString().compare(name, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, "Duplicate Truck", "Truck with this name already exists.");
            return;
        }
    }

    QJsonObject newTruck;
    newTruck["name"]   = name;
    newTruck["length"] = length.toFloat();
    newTruck["width"]  = width.toFloat();
    newTruck["height"] = height.toFloat();
    newTruck["weight"] = weight.toFloat();

    truckArray.append(newTruck);

    QJsonObject rootObj;
    rootObj["trucks"] = truckArray;
    QJsonDocument saveDoc(rootObj);

    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Save Error", "Failed to open file for writing.");
        return;
    }

    file.write(saveDoc.toJson(QJsonDocument::Indented));
    file.close();

    QMessageBox::information(this, "Saved", "Truck saved successfully.");

    ui->AddTruckName->clear();
    ui->AddTruckLength->clear();
    ui->AddTruckWidth->clear();
    ui->AddTruckHeight->clear();
    ui->AddTruckWeight->clear();

    loadTruckDataIntoTree();
}

void MainWindow::loadTruckDataIntoTree() // insert truck data into table
{
    ui->TruckTreeWidget->clear();

    QStringList headers = {"Name", "Length", "Width", "Height", "Weight"};
    ui->TruckTreeWidget->setColumnCount(headers.size());
    ui->TruckTreeWidget->setHeaderLabels(headers);
    ui->TruckTreeWidget->setAlternatingRowColors(true);

    ui->TruckTreeWidget->setColumnWidth(0, 280);
    ui->TruckTreeWidget->setColumnWidth(1, 110);
    ui->TruckTreeWidget->setColumnWidth(2, 110);
    ui->TruckTreeWidget->setColumnWidth(3, 110);
    ui->TruckTreeWidget->setColumnWidth(4, 110);

    QFile file("truck_data.json");

    if (!file.exists())
        return;

    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Unable to open truck_data.json");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject root = doc.object();

    if (!root.contains("trucks") || !root["trucks"].isArray())
        return;

    QJsonArray truckArray = root["trucks"].toArray();
    for (const QJsonValue &val : truckArray) {
        QJsonObject obj = val.toObject();

        QString name   = obj["name"].toString();
        QString length = QString::number(obj["length"].toDouble());
        QString width  = QString::number(obj["width"].toDouble());
        QString height = QString::number(obj["height"].toDouble());
        QString weight = QString::number(obj["weight"].toDouble());

        QTreeWidgetItem *item = new QTreeWidgetItem(ui->TruckTreeWidget);
        item->setText(0, name);
        item->setText(1, length);
        item->setText(2, width);
        item->setText(3, height);
        item->setText(4, weight);
    }
}


void MainWindow::on_ContainerSave_clicked()  // container save button click
{
    QString name   = ui->AddContainerName->text().trimmed();
    QString length = ui->AddContainerLength->text().trimmed();
    QString width  = ui->AddContainerWidth->text().trimmed();
    QString height = ui->AddContainerHeight->text().trimmed();
    QString weight = ui->AddContainerWeight->text().trimmed();

    if (name.isEmpty() || length.isEmpty() || width.isEmpty() || height.isEmpty() || weight.isEmpty()) {
        QMessageBox::warning(this, "Missing Field", "Please fill all Container fields.");
        return;
    }


    QFile file("container_data.json");
    QJsonArray containerArray;

    if (file.exists()) {
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);
            QJsonObject root = doc.object();
            if (root.contains("containers") && root["containers"].isArray()) {
                containerArray = root["containers"].toArray();
            }
            file.close();
        }
    }

    for (const QJsonValue &val : containerArray) {
        QJsonObject obj = val.toObject();
        if (obj["name"].toString().compare(name, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, "Duplicate Container", "Container with this name already exists.");
            return;
        }
    }

    QJsonObject newContainer;
    newContainer["name"]   = name;
    newContainer["length"] = length.toFloat();
    newContainer["width"]  = width.toFloat();
    newContainer["height"] = height.toFloat();
    newContainer["weight"] = weight.toFloat();

    containerArray.append(newContainer);

    QJsonObject rootObj;
    rootObj["containers"] = containerArray;
    QJsonDocument saveDoc(rootObj);

    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Save Error", "Failed to open file for writing.");
        return;
    }

    file.write(saveDoc.toJson(QJsonDocument::Indented));
    file.close();

    QMessageBox::information(this, "Saved", "Container saved successfully.");

    ui->AddContainerName->clear();
    ui->AddContainerLength->clear();
    ui->AddContainerWidth->clear();
    ui->AddContainerHeight->clear();
    ui->AddContainerWeight->clear();

    loadContainerDataIntoTree();
}


void MainWindow::loadContainerDataIntoTree() // insert container data into table
{
    ui->ContainerTreeWidget->clear();

    QStringList headers = {"Name", "Length", "Width", "Height", "Weight"};
    ui->ContainerTreeWidget->setColumnCount(headers.size());
    ui->ContainerTreeWidget->setHeaderLabels(headers);
    ui->ContainerTreeWidget->setAlternatingRowColors(true);

    ui->ContainerTreeWidget->setColumnWidth(0, 280); // Name
    ui->ContainerTreeWidget->setColumnWidth(1, 110); // Length
    ui->ContainerTreeWidget->setColumnWidth(2, 110); // Width
    ui->ContainerTreeWidget->setColumnWidth(3, 110); // Height
    ui->ContainerTreeWidget->setColumnWidth(4, 110); // Weight

    QFile file("container_data.json");

    if (!file.exists()) return;

    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Unable to open container_data.json");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject root = doc.object();

    if (!root.contains("containers") || !root["containers"].isArray())
        return;

    QJsonArray containerArray = root["containers"].toArray();
    for (const QJsonValue &val : containerArray) {
        QJsonObject obj = val.toObject();

        QString name   = obj["name"].toString();
        QString length = QString::number(obj["length"].toDouble());
        QString width  = QString::number(obj["width"].toDouble());
        QString height = QString::number(obj["height"].toDouble());
        QString weight = QString::number(obj["weight"].toDouble());

        QTreeWidgetItem *item = new QTreeWidgetItem(ui->ContainerTreeWidget);
        item->setText(0, name);
        item->setText(1, length);
        item->setText(2, width);
        item->setText(3, height);
        item->setText(4, weight);
    }
}


void MainWindow::on_WarehouseSave_clicked() // warehouse save click
{
    QString name   = ui->AddWarehouseName->text().trimmed();
    QString length = ui->AddWarehouseLength->text().trimmed();
    QString width  = ui->AddWarehouseWidth->text().trimmed();
    QString height = ui->AddWarehouseHeight->text().trimmed();
    QString weight = ui->AddWarehouseWeight->text().trimmed();

    if (name.isEmpty() || length.isEmpty() || width.isEmpty() || height.isEmpty() || weight.isEmpty()) {
        QMessageBox::warning(this, "Missing Field", "Please fill all Warehouse fields.");
        return;
    }

    QFile file("warehouse_data.json");
    QJsonArray warehouseArray;

    if (file.exists()) {
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);
            QJsonObject root = doc.object();
            if (root.contains("warehouses") && root["warehouses"].isArray()) {
                warehouseArray = root["warehouses"].toArray();
            }
            file.close();
        }
    }

    for (const QJsonValue &val : warehouseArray) {
        QJsonObject obj = val.toObject();
        if (obj["name"].toString().compare(name, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, "Duplicate Warehouse", "Warehouse with this name already exists.");
            return;
        }
    }

    QJsonObject newWarehouse;
    newWarehouse["name"]   = name;
    newWarehouse["length"] = length.toFloat();
    newWarehouse["width"]  = width.toFloat();
    newWarehouse["height"] = height.toFloat();
    newWarehouse["weight"] = weight.toFloat();

    warehouseArray.append(newWarehouse);

    QJsonObject rootObj;
    rootObj["warehouses"] = warehouseArray;
    QJsonDocument saveDoc(rootObj);

    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Save Error", "Unable to open file for writing.");
        return;
    }

    file.write(saveDoc.toJson(QJsonDocument::Indented));
    file.close();

    QMessageBox::information(this, "Saved", "Warehouse saved successfully.");

    ui->AddWarehouseName->clear();
    ui->AddWarehouseLength->clear();
    ui->AddWarehouseWidth->clear();
    ui->AddWarehouseHeight->clear();
    ui->AddWarehouseWeight->clear();

    loadWarehouseDataIntoTree();
}


void MainWindow::loadWarehouseDataIntoTree()  // insert warehoue data into table
{
    ui->WarehouseTreeWidget->clear();

    QStringList headers = {"Name", "Length", "Width", "Height", "Weight"};
    ui->WarehouseTreeWidget->setColumnCount(headers.size());
    ui->WarehouseTreeWidget->setHeaderLabels(headers);
    ui->WarehouseTreeWidget->setAlternatingRowColors(true);

    ui->WarehouseTreeWidget->setColumnWidth(0, 280);
    ui->WarehouseTreeWidget->setColumnWidth(1, 110);
    ui->WarehouseTreeWidget->setColumnWidth(2, 110);
    ui->WarehouseTreeWidget->setColumnWidth(3, 110);
    ui->WarehouseTreeWidget->setColumnWidth(4, 110);

    QFile file("warehouse_data.json");
    if (!file.exists()) return;

    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Could not open warehouse_data.json");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject root = doc.object();

    if (!root.contains("warehouses") || !root["warehouses"].isArray())
        return;

    QJsonArray warehouseArray = root["warehouses"].toArray();
    for (const QJsonValue &val : warehouseArray) {
        QJsonObject obj = val.toObject();

        QString name   = obj["name"].toString();
        QString length = QString::number(obj["length"].toDouble());
        QString width  = QString::number(obj["width"].toDouble());
        QString height = QString::number(obj["height"].toDouble());
        QString weight = QString::number(obj["weight"].toDouble());

        QTreeWidgetItem *item = new QTreeWidgetItem(ui->WarehouseTreeWidget);
        item->setText(0, name);
        item->setText(1, length);
        item->setText(2, width);
        item->setText(3, height);
        item->setText(4, weight);
    }
}


void MainWindow::on_ProfileButton_clicked() // profile display button
{
    setBoldButton(ui->ProfileButton);

    setBoldButton(ui->ProfileButton);

    if (!profileWindow) {
        profileWindow = new Profile(this);

        profileWindow->setFixedSize(850, 650);

        profileWindow->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);

        profileWindow->move(350, 80);

        profileWindow->setWindowTitle("About Us");
    }
    profileWindow->show();
    profileWindow->raise();
    profileWindow->activateWindow();
}


void MainWindow::on_HomeButton_clicked() // home display button
{
    ui->stackedWidget->setCurrentIndex(3);
    setBoldButton(ui->HomeButton);

    QWidget *page = ui->stackedWidget->widget(3);

    page->setStyleSheet("background-image: url(:/icons/geometry_4_da738ef8c5.png);"
                        "background-position: center;"
                        "background-repeat: no-repeat;"
                        "background-size: cover;");

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(page);
    page->setGraphicsEffect(effect);

    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(1000);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void MainWindow::on_AboutButton_clicked()
{
    setBoldButton(ui->AboutButton);

    if (!aboutUsWindow) {
        aboutUsWindow = new AboutUs(this);

        aboutUsWindow->setFixedSize(900, 650);

        aboutUsWindow->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);

        aboutUsWindow->move(350, 80);

        aboutUsWindow->setWindowTitle("About Us");
    }

    aboutUsWindow->show();
    aboutUsWindow->raise();
    aboutUsWindow->activateWindow();
}

void MainWindow::on_ContactButton_clicked()
{
    setBoldButton(ui->ContactButton);

    if (!contactUsWindow) {
        contactUsWindow = new ContactUs(this);

        contactUsWindow->setFixedSize(900, 650);

        contactUsWindow->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);

        contactUsWindow->move(350, 80);

        contactUsWindow->setWindowTitle("Contact Us");
    }

    contactUsWindow->show();
    contactUsWindow->raise();
    contactUsWindow->activateWindow();
}


void MainWindow::on_SelectProductforLoading_clicked()  // select save product
{
    QString containerName = ui->ConName->text().trimmed();
    if (containerName.isEmpty()) {
        QMessageBox::warning(this, "No Container Selected", "Please select a container first.");
        return;
    }

    QTreeWidgetItem* selectedItem = ui->ProductTreeWidget->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "No Product Selected", "Please select a product to load.");
        return;
    }

    QColor color = selectedColor12;
    QString colorHex = color.name().toLower();
    if (color == QColor("#000000")) {
        QMessageBox::warning(this, "No Color Selected", "Please select a color using SelectProductColor.");
        return;
    }
    if (usedColorsInContainer.contains(colorHex)) {
        QMessageBox::warning(this, "Duplicate Color", "This color is already used. Please pick a unique color.");
        return;
    }

    usedColorsInContainer.insert(colorHex);    

    // Extract values in correct order
    LoadedProduct p;
    p.type     = selectedItem->text(0);
    p.name     = selectedItem->text(1);
    p.length   = selectedItem->text(2).toFloat() / 100.0f;  // cm to m
    p.width    = selectedItem->text(3).toFloat() / 100.0f;
    p.height   = selectedItem->text(4).toFloat() / 100.0f;
    p.weight   = selectedItem->text(5).toFloat();
    p.quantity = selectedItem->text(6).toInt();
    p.color    = color;

    loadedProducts.append(p);

    addProductToContainerProducts(p, "Tree");

    renderAllProductsIntoContainer();

    // UI display
    ui->widgetAddProduct->hide();
    setBoldButton(ui->LoadingButton);

    ui->ResultPlaceholder->show();
    ui->label_39->show();
    ui->label_40->show();
    ui->label_41->show();
    ui->label_42->show();
    ui->label_43->show();
    ui->label_44->show();
    ui->label_45->show();
    ui->label_46->show();
    ui->label_72->show();
    ui->label_73->show();
    ui->ConVolume->show();
    ui->ConWeight->show();
    ui->ConType->show();
    ui->ConName->show();
    ui->ProVolume->show();
    ui->ProWeight->show();

}


void MainWindow::addProductToContainerProducts(const LoadedProduct& p, const QString& source) {
    // Check for duplicates by name and color
    for (int i = 0; i < ui->ContainerProducts->topLevelItemCount(); ++i) {
        QTreeWidgetItem* existing = ui->ContainerProducts->topLevelItem(i);

        QString existingName = existing->text(1);
        QColor existingColor = existing->background(5).color();

        if (existingName == p.name && existingColor == p.color) {
            return;  // Already exists, skip
        }
    }

    // add the product
    QTreeWidgetItem* item = new QTreeWidgetItem();

    QString typeIconPath;
    if (p.type == "Box")
        typeIconPath = ":/icons/box-minimalistic-svgrepo-com.svg";
    else if (p.type == "Barrel")
        typeIconPath = ":/icons/barrel-svgrepo-com.svg";
    else if (p.type == "Bag")
        typeIconPath = ":/icons/bag-svgrepo-com.svg";
    else if (p.type == "Pipe")
        typeIconPath = ":/icons/toilet-paper-3-svgrepo-com.svg";
    else if (p.type == "Sacks")
        typeIconPath = ":/icons/knotted-sack-icon.svg";
    else
        typeIconPath = ":/icons/default.png";

    item->setIcon(0, QIcon(typeIconPath));
    item->setText(0, p.type);
    item->setText(1, p.name);

    double volume = p.length * p.width * p.height * p.quantity;
    double totalWeight = p.weight * p.quantity;

    item->setText(2, QString::number(volume, 'f', 3));
    item->setText(3, QString::number(totalWeight, 'f', 2));
    item->setText(4, QString::number(p.quantity));
    item->setBackground(5, QBrush(p.color));
    item->setText(6, source);

    ui->ContainerProducts->addTopLevelItem(item);
}




void MainWindow::renderAllProductsIntoContainer() {
    if (containerLength <= 0 || containerWidth <= 0 || containerHeight <= 0)
        return;

    // Reset
    extremePoints.clear();
    placedBoxes.clear();
    extremePoints.append({0.0f, 0.0f, 0.0f});

    if (rootEntity) {
        rootEntity->deleteLater();
        rootEntity = nullptr;
    }
    rootEntity = new Qt3DCore::QEntity();
    createWireframeBox(rootEntity, containerLength, containerHeight, containerWidth, Qt::black);

    QVector<QColor> productColors = {
        selectedColor1, selectedColor2, selectedColor3, selectedColor4, selectedColor5,
        selectedColor6, selectedColor7, selectedColor8, selectedColor9, selectedColor10
    };

    // Helper function to place boxes using extreme points
    auto placeBoxExtremePoint = [&](float len, float hei, float wid, const QColor& color) -> bool {
        for (int epIndex = 0; epIndex < extremePoints.size(); ++epIndex) {
            ExtremePoint ep = extremePoints[epIndex];
            PlacedBox newBox = {ep.x, ep.y, ep.z, len, hei, wid};

            if (!fitsInBounds(ep, len, hei, wid, containerLength, containerHeight, containerWidth))
                continue;

            bool overlap = false;
            for (const PlacedBox& placedBox : placedBoxes) {
                if (doesOverlap(newBox, placedBox)) {
                    overlap = true;
                    break;
                }
            }

            if (overlap) continue;

            Qt3DCore::QEntity* boxEntity = createColoredBox(rootEntity, len, hei, wid, color);
            if (!boxEntity) return false;

            auto* transform = new Qt3DCore::QTransform();
            transform->setTranslation(QVector3D(ep.x + len / 2, ep.y + hei / 2, ep.z + wid / 2));
            boxEntity->addComponent(transform);

            placedBoxes.append(newBox);

            // Add new placement points
            extremePoints.append({ep.x + len, ep.y, ep.z});
            extremePoints.append({ep.x, ep.y + hei, ep.z});
            extremePoints.append({ep.x, ep.y, ep.z + wid});

            extremePoints.removeAt(epIndex);  // Remove the used one
            return true;
        }

        return false; // Could not place
    };

    // Place Form-Based Products
    for (int i = 0; i < 10; ++i) {
        if (str[i][0].trimmed().isEmpty()) continue;

        float len = str[i][1].toFloat() / 100.0f;
        float wid = str[i][2].toFloat() / 100.0f;
        float hei = str[i][3].toFloat() / 100.0f;
        int qty = str[i][5].toInt();
        QColor color = productColors[i];

        for (int q = 0; q < qty; ++q) {
            if (!placeBoxExtremePoint(len, hei, wid, color)) {
                qDebug() << "Form product \"" << str[i][0] << "\" skipped at " << q << " of " << qty;
                break;
            }
        }

    }

    //  Place Tree-Selected Products
    for (const LoadedProduct& p : loadedProducts) {
        for (int q = 0; q < p.quantity; ++q) {
            if (!placeBoxExtremePoint(p.length, p.height, p.width, p.color)) {
                qDebug() << "Tree product \"" << p.name << "\" skipped at " << q << " of " << p.quantity;
                break;
            }
        }
    }

    // Calculate total volume and weight
    float totalVolume = 0.0f;
    float totalWeight = 0.0f;

    // Form-based products
    for (int i = 0; i < 10; ++i) {
        if (str[i][0].trimmed().isEmpty()) continue;

        float len = str[i][1].toFloat() / 100.0f;
        float wid = str[i][2].toFloat() / 100.0f;
        float hei = str[i][3].toFloat() / 100.0f;
        float weight = str[i][5].toFloat();
        int qty = str[i][6].toInt();

        float volumePerBox = len * wid * hei;
        totalVolume += volumePerBox * qty;
        totalWeight += weight * qty;
    }

    // Tree-selected products
    for (const LoadedProduct& p : loadedProducts) {
        float volumePerBox = p.length * p.width * p.height;
        totalVolume += volumePerBox * p.quantity;
        totalWeight += p.weight * p.quantity;
    }

    // Set in line edits
    ui->ProVolume->setText("   " + QString::number(totalVolume, 'f', 3));
    ui->ProWeight->setText("   " + QString::number(totalWeight, 'f', 2));

    float containerVolume = containerLength * containerWidth * containerHeight;
    showContainerFillPieChart(totalVolume, containerVolume);

    render3DContainerView();
}



Qt3DCore::QEntity* MainWindow::createWireframeBox(Qt3DCore::QEntity* root, float length, float height, float width, const QColor &color)
{   // container box edges

    // Box parent entity
    Qt3DCore::QEntity* boxEntity = new Qt3DCore::QEntity(root);

    QVector3D A(0, 0, 0);
    QVector3D B(length, 0, 0);
    QVector3D C(length, 0, width);
    QVector3D D(0, 0, width);
    QVector3D E(0, height, 0);
    QVector3D F(length, height, 0);
    QVector3D G(length, height, width);
    QVector3D H(0, height, width);

    auto createEdge = [&](QVector3D start, QVector3D end) {
        QVector3D diff = end - start;
        float edgeLength = diff.length();
        QVector3D center = (start + end) / 2.0f;

        auto *cylinder = new Qt3DExtras::QCylinderMesh();
        cylinder->setLength(edgeLength);
        cylinder->setRadius(0.01f);
        cylinder->setRings(16);
        cylinder->setSlices(16);

        auto *transform = new Qt3DCore::QTransform();
        QMatrix4x4 matrix;
        matrix.translate(center);
        QQuaternion rotation = QQuaternion::rotationTo(QVector3D(0, 1, 0), diff.normalized());
        matrix.rotate(rotation);
        transform->setMatrix(matrix);

        auto *material = new Qt3DExtras::QPhongMaterial();
        material->setDiffuse(color);

        // Put edge into boxEntity, not root
        Qt3DCore::QEntity *edgeEntity = new Qt3DCore::QEntity(boxEntity);
        edgeEntity->addComponent(cylinder);
        edgeEntity->addComponent(transform);
        edgeEntity->addComponent(material);
    };

    // Create 12 edges of box
    createEdge(A, B); createEdge(B, C); createEdge(C, D); createEdge(D, A);
    createEdge(E, F); createEdge(F, G); createEdge(G, H); createEdge(H, E);
    createEdge(A, E); createEdge(B, F); createEdge(C, G); createEdge(D, H);

    // Return the box entity for positioning
    return boxEntity;
}



void MainWindow::create3DContainerInResultPlaceholder(float length, float height, float width, float weight)
{  // create 3d container expression in result placeholder

    if (ui->ResultPlaceholder->layout()) {
        QLayoutItem* item;
        while ((item = ui->ResultPlaceholder->layout()->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete ui->ResultPlaceholder->layout();
    }

    Qt3DExtras::Qt3DWindow *view = new Qt3DExtras::Qt3DWindow();
    QWidget *container = QWidget::createWindowContainer(view);
    container->setMinimumSize(ui->ResultPlaceholder->size());
    container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QHBoxLayout *layout = new QHBoxLayout();
    layout->addWidget(container);
    layout->setContentsMargins(0, 0, 0, 0);
    ui->ResultPlaceholder->setLayout(layout);

    Qt3DCore::QEntity *rootEntity = new Qt3DCore::QEntity();
    createWireframeBox(rootEntity, length, height, width, Qt::black);

    Qt3DRender::QCamera *camera = view->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f / 9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(length * 2, height * 2, width * 2));
    camera->setViewCenter(QVector3D(length / 2, height / 2, width / 2));

    Qt3DExtras::QOrbitCameraController *camController = new Qt3DExtras::QOrbitCameraController(rootEntity);
    camController->setCamera(camera);

    view->setRootEntity(rootEntity);
}


void MainWindow::on_SelectVPforLoading_clicked() // select vp (bogi) in table
{
    loadedProducts.clear();
    usedColorsInContainer.clear();
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 8; ++j)
            str[i][j].clear();

    QTreeWidgetItem* selectedItem = ui->VPTreeWidget->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "No Selection", "Please select a VP from the list.");
        return;
    }

    QString Name = selectedItem->text(0);
    float Length = selectedItem->text(1).toFloat();
    float Width  = selectedItem->text(2).toFloat();
    float Height = selectedItem->text(3).toFloat();
    float Weight = selectedItem->text(4).toFloat();

    ui->ConName->setText("   " + Name);
    ui->ConWeight->setText("   " + QString::number(Weight));
    ui->ConVolume->setText("   " + QString::number(Length * Height * Width, 'f', 2));
    ui->ConType->setText("   VP (Train Bogi)");

    create3DContainerInResultPlaceholder(Length, Height, Width, Weight);

    ui->stackedWidget->setCurrentIndex(2);
    setBoldButton(ui->LoadingButton);

    this->containerLength = Length;
    this->containerWidth = Width;
    this->containerHeight = Height;

}


void MainWindow::on_SelectTruckforLoading_clicked() // select truck in table
{
    loadedProducts.clear();
    usedColorsInContainer.clear();
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 8; ++j)
            str[i][j].clear();

    QTreeWidgetItem* selectedItem = ui->TruckTreeWidget->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "No Selection", "Please select a Truck.");
        return;
    }

    QString Name = selectedItem->text(0);
    float Length = selectedItem->text(1).toFloat();
    float Width  = selectedItem->text(2).toFloat();
    float Height = selectedItem->text(3).toFloat();
    float Weight = selectedItem->text(4).toFloat();

    ui->ConName->setText("   " + Name);
    ui->ConWeight->setText("   " + QString::number(Weight));
    ui->ConVolume->setText("   " + QString::number(Length * Height * Width, 'f', 2));
    ui->ConType->setText("   Truck");

    create3DContainerInResultPlaceholder(Length, Height, Width, Weight);

    ui->stackedWidget->setCurrentIndex(2);
    setBoldButton(ui->LoadingButton);

    this->containerLength = Length;
    this->containerWidth = Width;
    this->containerHeight = Height;

}


void MainWindow::on_SelectContainerforLoading_clicked() // select container in table
{
    loadedProducts.clear();
    usedColorsInContainer.clear();
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 8; ++j)
            str[i][j].clear();

    QTreeWidgetItem* selectedItem = ui->ContainerTreeWidget->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "No Selection", "Please select a Truck.");
        return;
    }

    QString Name = selectedItem->text(0);
    float Length = selectedItem->text(1).toFloat();
    float Width  = selectedItem->text(2).toFloat();
    float Height = selectedItem->text(3).toFloat();
    float Weight = selectedItem->text(4).toFloat();

    ui->ConName->setText("   " + Name);
    ui->ConWeight->setText("   " + QString::number(Weight));
    ui->ConVolume->setText("   " + QString::number(Length * Height * Width, 'f', 2));
    ui->ConType->setText("   Container");

    create3DContainerInResultPlaceholder(Length, Height, Width, Weight);

    ui->stackedWidget->setCurrentIndex(2);
    setBoldButton(ui->LoadingButton);

    this->containerLength = Length;
    this->containerWidth = Width;
    this->containerHeight = Height;
}



void MainWindow::on_SelectWarehouseforLoading_clicked()  // select warehouse in table
{
    loadedProducts.clear();
    usedColorsInContainer.clear();
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 8; ++j)
            str[i][j].clear();

    QTreeWidgetItem* selectedItem = ui->WarehouseTreeWidget->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "No Selection", "Please select a Truck.");
        return;
    }

    QString Name = selectedItem->text(0);
    float Length = selectedItem->text(1).toFloat();
    float Width  = selectedItem->text(2).toFloat();
    float Height = selectedItem->text(3).toFloat();
    float Weight = selectedItem->text(4).toFloat();

    ui->ConName->setText("   " + Name);
    ui->ConWeight->setText("   " + QString::number(Weight));
    ui->ConVolume->setText("   " + QString::number(Length * Height * Width, 'f', 2));
    ui->ConType->setText("   Warehouse");

    create3DContainerInResultPlaceholder(Length, Height, Width, Weight);

    ui->stackedWidget->setCurrentIndex(2);
    setBoldButton(ui->LoadingButton);

    this->containerLength = Length;
    this->containerWidth = Width;
    this->containerHeight = Height;

}


void MainWindow::on_ShowDefaultContainer_clicked() // see that default container in show click
{
    QString name   = ui->DefaultConName->text();
    float length   = ui->DefaultConLength->text().toFloat();
    float width    = ui->DefaultConWidth->text().toFloat();
    float height   = ui->DefaultConHeight->text().toFloat();
    float weight   = ui->DefaultConWeight->text().toFloat();

    if (length <= 0 || width <= 0 || height <= 0) {
        QMessageBox::warning(this, "Invalid Input", "Length, width, and height must be greater than 0.");
        return;
    }

    showDefault3DContainer( length, height, width);
}


void MainWindow::showDefault3DContainer(float length, float height, float width) // see that default container expression
{
    if (ui->DefaultContainer->layout()) {
        QLayoutItem* item;
        while ((item = ui->DefaultContainer->layout()->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete ui->DefaultContainer->layout();
    }

    Qt3DExtras::Qt3DWindow *view = new Qt3DExtras::Qt3DWindow();
    QWidget *container = QWidget::createWindowContainer(view);
    container->setMinimumSize(ui->DefaultContainer->size());
    container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QHBoxLayout *layout = new QHBoxLayout();
    layout->addWidget(container);
    layout->setContentsMargins(0, 0, 0, 0);
    ui->DefaultContainer->setLayout(layout);

    Qt3DCore::QEntity *rootEntity = new Qt3DCore::QEntity();

    createWireframeBox(rootEntity, length, height, width, Qt::black);

    Qt3DRender::QCamera *camera = view->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f / 9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(length * 2, height * 2, width * 2));
    camera->setViewCenter(QVector3D(length / 2, height / 2, width / 2));

    Qt3DExtras::QOrbitCameraController *camController = new Qt3DExtras::QOrbitCameraController(rootEntity);
    camController->setCamera(camera);

    view->setRootEntity(rootEntity);
}


void MainWindow::on_SelectDefaultContainer_clicked() // select default container
{
    loadedProducts.clear();
    usedColorsInContainer.clear();
    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 8; ++j)
            str[i][j].clear();

    QString Name   = ui->DefaultConName->text();
    float Length   = ui->DefaultConLength->text().toFloat();
    float Width    = ui->DefaultConWidth->text().toFloat();
    float Height   = ui->DefaultConHeight->text().toFloat();
    float Weight   = ui->DefaultConWeight->text().toFloat();

    if (Name.isEmpty() || Length <= 0 || Width <= 0 || Height <= 0 || Weight <= 0) {
        QMessageBox::warning(this, "Invalid Input", "fill all fields of default container ");
        return;
    }

    create3DContainerInResultPlaceholder(Length, Height, Width, Weight);

    ui->ConName->setText("  " + Name);
    ui->ConWeight->setText("  " + QString::number(Weight));
    ui->ConVolume->setText("  " + QString::number(Length * Height * Width , 'f', 2));
    ui->ConType->setText("  Default");

    ui->stackedWidget->setCurrentIndex(2);
    setBoldButton(ui->LoadingButton);

    this->containerLength = Length;
    this->containerWidth = Width;
    this->containerHeight = Height;

}


void MainWindow::on_Clear_clicked() // clear selected container
{
    // Clear 3D scene
    QLayout *layout = ui->ResultPlaceholder->layout();
    if (layout) {
        QLayoutItem* item;
        while ((item = layout->takeAt(0)) != nullptr) {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
        delete layout;
    }

    // Reset color selection
    selectedColor12 = QColor("#000000");
    ui->SelectProductColor->setStyleSheet("background-color: white; border: 1px solid #999999; border-radius: 12px;");

    // Clear internal data
    loadedProducts.clear();
    usedColorsInContainer.clear();

    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 8; ++j)
            str[i][j].clear();

    // Reset container visuals
    if (rootEntity) {
        rootEntity->deleteLater();
        rootEntity = nullptr;
    }

    // Clear container info fields
    ui->ConName->clear();
    ui->ConType->clear();
    ui->ConVolume->clear();
    ui->ConWeight->clear();
    ui->ProVolume->clear();
    ui->ProWeight->clear();

    // Clear data structures
    ContainerProducts.clear();
    loadedProducts.clear();
    selectedColorsSet.clear();
    selectedColor12 = QColor("#000000");

    //  Clear ContainerProducts QTreeWidget
    ui->ContainerProducts->clear();

    // Clear pie chart (PercentDiagram)
    QLayout* pieLayout = ui->PercentDiagram->layout();
    if (pieLayout) {
        QLayoutItem* item;
        while ((item = pieLayout->takeAt(0)) != nullptr) {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
        delete pieLayout;
    }
}



void MainWindow::on_SavedDataButton_clicked() // saved .json data window
{
    if (!savedDataWindow) {
        savedDataWindow = new SavedData(this);

        savedDataWindow->setFixedSize(980, 750);

        savedDataWindow->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);

        savedDataWindow->move(350, 20);

        savedDataWindow->setWindowTitle("Saved Data");
    }

    savedDataWindow->show();
    savedDataWindow->raise();
    savedDataWindow->activateWindow();
}


void MainWindow::filterTreeWidget(QTreeWidget *tree, const QString &text, int columnToSearch)  // search function that call vp,truck ...
{
    QString searchText = text.trimmed().toLower();

    for (int i = 0; i < tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = tree->topLevelItem(i);
        QString value = item->text(columnToSearch).toLower();
        bool match = value.contains(searchText);
        item->setHidden(!match);
    }
}


void MainWindow::on_VPLine_textChanged(const QString &text) // search vp
{
    filterTreeWidget(ui->VPTreeWidget, text, 0);
}

void MainWindow::on_TruckLine_textChanged(const QString &text) // search truck
{
    filterTreeWidget(ui->TruckTreeWidget, text, 0);
}

void MainWindow::on_ProductLine_textChanged(const QString &text) // search product
{
    filterTreeWidget(ui->ProductTreeWidget, text, 1);
}

void MainWindow::on_ContainerLine_textChanged(const QString &text) // search container
{
    filterTreeWidget(ui->ContainerTreeWidget, text, 0);
}

void MainWindow::on_WarehouseLine_textChanged(const QString &text) // search warehous
{
    filterTreeWidget(ui->WarehouseTreeWidget, text, 0);
}


void MainWindow::on_Remove_clicked() // remove last roduct from container
{
    // Remove last Tree-selected product if available
    if (!loadedProducts.isEmpty()) {
        LoadedProduct last = loadedProducts.takeLast();

        QString name = last.name.trimmed();
        usedColorsInContainer.remove(last.color.name().toLower());

        // Remove matching item from ContainerProducts using name only
        for (int i = ui->ContainerProducts->topLevelItemCount() - 1; i >= 0; --i) {
            QTreeWidgetItem* item = ui->ContainerProducts->topLevelItem(i);
            if (item->text(1).trimmed().compare(name, Qt::CaseInsensitive) == 0) {
                delete ui->ContainerProducts->takeTopLevelItem(i);
                break;
            }
        }

        renderAllProductsIntoContainer();
        return;
    }

    // Remove last Form-based product if available
    for (int i = 9; i >= 0; --i) {
        if (!str[i][0].trimmed().isEmpty()) {

            //  Store name and color **before clearing**
            QString name = str[i][0].trimmed();
            QString colorHex = str[i][7].toLower();

            // Remove color usage
            usedColorsInContainer.remove(colorHex);

            // Clear form row
            for (int j = 0; j < 8; ++j)
                str[i][j].clear();

            //  Remove matching item from ContainerProducts using name only
            for (int k = ui->ContainerProducts->topLevelItemCount() - 1; k >= 0; --k) {
                QTreeWidgetItem* item = ui->ContainerProducts->topLevelItem(k);
                qDebug() << "Trying to remove form product: " << name;
                qDebug() << "Checking against item name: " << item->text(1);

                if (item->text(1).trimmed().compare(name, Qt::CaseInsensitive) == 0) {
                    delete ui->ContainerProducts->takeTopLevelItem(k);
                    qDebug() << "Trying to remove form product: " << name;
                    qDebug() << "Checking against item name: " << item->text(1);
                    break;

                }
            }

            renderAllProductsIntoContainer();
            return;
        }
    }

    QMessageBox::information(this, "Nothing to Remove", "No more products to remove.");
}


void MainWindow::showContainerFillPieChart(float usedVolume, float totalVolume) // how much % container fill or empty
{
    if (totalVolume <= 0) return;

    float fillPercent = (usedVolume / totalVolume) * 100.0f;
    float emptyPercent = 100.0f - fillPercent;

    QPieSeries *series = new QPieSeries();
    series->append("Filled", fillPercent);
    series->append("Empty", emptyPercent);

    QPieSlice *filledSlice = series->slices().at(0);
    filledSlice->setColor(QColor("#00b050"));
    filledSlice->setLabel(QString("Filled: %1%").arg(fillPercent, 0, 'f', 1));
    filledSlice->setLabelVisible(true);

    QPieSlice *emptySlice = series->slices().at(1);
    emptySlice->setColor(QColor("#d9d9d9"));
    emptySlice->setLabel(QString("Empty: %1%").arg(emptyPercent, 0, 'f', 1));
    emptySlice->setLabelVisible(true);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Container Fill Percentage");
    chart->legend()->setAlignment(Qt::AlignBottom);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Clear any previous content from PercentDiagram (a scroll area)
    QLayout *layout = ui->PercentDiagram->layout();
    if (!layout) {
        layout = new QVBoxLayout(ui->PercentDiagram);
        ui->PercentDiagram->setLayout(layout);
    }
    QLayoutItem* item;
    while ((item = layout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    layout->addWidget(chartView);
}

void MainWindow::on_ProductPrint_clicked() // create product pdf
{
    QString html;

    // Header with App Branding and Date-Time
    html += "<h1 style='text-align:center;'>Loading Optimization Software</h1>";
    html += "<p style='text-align:right; font-size:10pt;'><b>Date:</b> " + QDate::currentDate().toString("dd MMM yyyy") +
            "<br><b>Time:</b> " + QTime::currentTime().toString("hh:mm AP") + "</p>";
    html += "<h2>Product Information</h2>";
    html += "<table border='1' cellspacing='0' cellpadding='4' width='100%'>";
    html += "<tr style='background-color:#f0f0f0;'>"
            "<th>Type</th>"
            "<th>Name</th>"
            "<th>Volume (m³)</th>"
            "<th>Total Weight (kg)</th>"
            "<th>Qty</th>"
            "<th>Color</th>"
            "</tr>";

    // Loop through ContainerProducts tree widget
    for (int i = 0; i < ui->ContainerProducts->topLevelItemCount(); ++i) {
        QTreeWidgetItem* item = ui->ContainerProducts->topLevelItem(i);

        QString type   = item->text(0);
        QString name   = item->text(1);
        QString volume = item->text(2);
        QString weight = item->text(3);
        QString qty    = item->text(4);
        QString color  = item->background(5).color().name().toLower();

        html += "<tr>";

        // Convert type icon to base64
        QString iconPath;
        if (type == "Box")      iconPath = ":/icons/box-minimalistic-svgrepo-com.svg";
        else if (type == "Bag") iconPath = ":/icons/bag-svgrepo-com.svg";
        else if (type == "Barrel") iconPath = ":/icons/barrel-svgrepo-com.svg";
        else if (type == "Pipe") iconPath = ":/icons/toilet-paper-3-svgrepo-com.svg";
        else if (type == "Sacks") iconPath = ":/icons/knotted-sack-icon.svg";
        else iconPath = ":/icons/default.png";

        QFile iconFile(iconPath);
        if (iconFile.open(QIODevice::ReadOnly)) {
            QByteArray iconData = iconFile.readAll();
            QString base64Icon = QString(iconData.toBase64());
            html += "<td><img src='data:image/png;base64," + base64Icon + "' width='24' height='24'/></td>";
        } else {
            html += "<td>" + type + "</td>";
        }

        html += "<td>" + name + "</td>";
        html += "<td>" + volume + "</td>";
        html += "<td>" + weight + "</td>";
        html += "<td>" + qty + "</td>";
        html += "<td style='background-color:" + color + ";'>&nbsp;</td>";

        html += "</tr>";
    }

    html += "</table>";

    // Create the document
    QTextDocument document;
    document.setHtml(html);

    // Ask user where to save the PDF
    QString filePath = QFileDialog::getSaveFileName(this, "Export to PDF", "Product_Info.pdf", "PDF Files (*.pdf)");
    if (!filePath.isEmpty()) {
        if (!filePath.endsWith(".pdf", Qt::CaseInsensitive))
            filePath += ".pdf";

        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(filePath);
        printer.setPageMargins(QMarginsF(15, 15, 15, 15));
        printer.setPageSize(QPageSize(QPageSize::A4));

        document.print(&printer);

        QMessageBox::information(this, "Exported", "Product information exported successfully to:\n" + filePath);
    }
}


void MainWindow::on_Print3D_clicked() // create container pdf layer wise
{
    if (placedBoxes.isEmpty()) {
        QMessageBox::warning(this, "No Data", "No products placed in container.");
        return;
    }

    QTextDocument doc;
    QString html;

    html += "<h1 style='text-align:center;'>Layer-wise Container Layout</h1>";
    html += "<p style='text-align:center;'>Generated on: " + QDateTime::currentDateTime().toString("dd MMM yyyy hh:mm:ss") + "</p>";

    // 1. Collect unique z-layers
    QSet<float> zLayers;
    for (const PlacedBox& box : placedBoxes)
        zLayers.insert(qRound(box.z * 1000.0f) / 1000.0f); // 3 decimal precision

    QList<float> sortedZLayers = zLayers.values();
    std::sort(sortedZLayers.begin(), sortedZLayers.end());

    QDir tempDir(QDir::tempPath() + "/container_layer_images");
    tempDir.removeRecursively();
    tempDir.mkpath(".");

    QStringList imagePaths;
    int index = 0;

    for (float z : sortedZLayers) {
        QPixmap pixmap(800, 500);
        pixmap.fill(Qt::white);

        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);

        float scaleX = pixmap.width() / containerLength;
        float scaleY = pixmap.height() / containerWidth;

        // Draw boundary
        painter.setPen(QPen(Qt::black, 2));
        painter.drawRect(0, 0, pixmap.width() - 1, pixmap.height() - 1);

        for (const PlacedBox& box : placedBoxes) {
            if (qAbs(box.z - z) < 0.001f) {
                QRectF rect(box.x * scaleX, box.y * scaleY, box.length * scaleX, box.width * scaleY);
                painter.fillRect(rect, box.color);
                painter.setPen(QPen(Qt::black, 1));
                painter.drawRect(rect);
            }
        }

        painter.end();

        QString imagePath = tempDir.absoluteFilePath(QString("layer_%1.png").arg(index++));
        pixmap.save(imagePath, "PNG");
        imagePaths << imagePath;

        html += QString("<h2 style='text-align:center;'>Layer Z = %1</h2>").arg(z);
        html += QString("<div style='text-align:center;'><img src='file:///%1' width='700'></div>").arg(imagePath);
        html += "<br><hr><br>";
    }

    doc.setHtml(html);

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    QString filename = QFileDialog::getSaveFileName(this, "Save Container PDF", "", "PDF Files (*.pdf)");
    if (!filename.endsWith(".pdf", Qt::CaseInsensitive)) {
        filename += ".pdf";
    }

    printer.setOutputFileName(filename);
    doc.print(&printer);

    // Clean up temporary image files
    for (const QString& path : imagePaths)
        QFile::remove(path);
    tempDir.rmdir(tempDir.absolutePath());

    QMessageBox::information(this, "Done", "Layer-wise container view saved as PDF.");
}




