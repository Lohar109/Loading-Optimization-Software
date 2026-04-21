#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QTreeWidget>

#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DCore/QEntity>
#include <Qt3DExtras/QOrbitCameraController>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DCore/QTransform>
#include <QPropertyAnimation>
#include <QSet>

#include "saveddata.h"
#include "contactus.h"
#include "aboutus.h"
#include "login.h"
#include "profile.h"

struct ExtremePoint {
    float x, y, z;
};

struct PlacedBox {
    float x, y, z;
    float length, width, height;
    QColor color;
    QString name;
};

struct LoadedProduct {
    QString name;
    float length;
    float width;
    float height;
    float weight;
    int quantity;
    QColor color;
    QString type;
};

struct ContainerProductInfo {
    QString type;
    QString name;
    float volume;        // in m³
    float totalWeight;   // weight * qty
    int quantity;
    QString color;       // hex string (e.g., "#ff0000")
};

extern QVector<ContainerProductInfo> ContainerProducts;

extern QString registeredUserName;
extern QString registeredCompanyName;
extern QString registeredEmail;
extern QString registeredMobile;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_ProductButton_clicked();

    void on_ContainerButton_clicked();

    void on_LoadingButton_clicked();

    void on_SelectVP_clicked();

    void on_SelectTruck_clicked();

    void on_SelectContainer_clicked();

    void on_SelectWarehouse_clicked();

    void on_ProductInContainer_clicked();

    void on_Cancle_clicked();

    void on_CancleContainer_clicked();

    void on_CancleWarehouse_clicked();

    void on_CancleVP_clicked();

    void on_CancleTruck_clicked();

    void on_Add_clicked();

    void on_DeleteAll_clicked();

    void handleColorPick1();
    void handleColorPick2();
    void handleColorPick3();
    void handleColorPick4();
    void handleColorPick5();
    void handleColorPick6();
    void handleColorPick7();
    void handleColorPick8();
    void handleColorPick9();
    void handleColorPick10();
    void handleColorPick12();

    void on_Line1_clicked();
    void on_Line2_clicked();
    void on_Line3_clicked();
    void on_Line4_clicked();
    void on_Line5_clicked();
    void on_Line6_clicked();
    void on_Line7_clicked();
    void on_Line8_clicked();
    void on_Line9_clicked();
    void on_Line10_clicked();

    void on_ClearDefaultContainer_clicked();

    void on_AddInContainer_clicked();

    void on_SaveProduct_clicked();

    void on_VPSave_clicked();

    void on_TruckSave_clicked();

    void on_ContainerSave_clicked();

    void on_WarehouseSave_clicked();

    void on_ProfileButton_clicked();

    void on_HomeButton_clicked();

    void on_AboutButton_clicked();

    void on_ContactButton_clicked();

    void on_SelectProductforLoading_clicked();

    void on_SelectVPforLoading_clicked();

    void on_SelectTruckforLoading_clicked();

    void on_SelectContainerforLoading_clicked();

    void on_SelectWarehouseforLoading_clicked();


    void on_ShowDefaultContainer_clicked();

    void on_SelectDefaultContainer_clicked();

    void on_Clear_clicked();

    void on_SavedDataButton_clicked();

    void on_VPLine_textChanged(const QString &text);

    void on_TruckLine_textChanged(const QString &text);

    void on_ProductLine_textChanged(const QString &text);

    void on_ContainerLine_textChanged(const QString &text);

    void on_WarehouseLine_textChanged(const QString &text);

    void on_Remove_clicked();


    void on_ProductPrint_clicked();

    void on_Print3D_clicked();

private:
    Ui::MainWindow *ui;

    void setBoldButton(QPushButton* active);

    void fillStrArrayFromUI();

    void loadProductsIntoTree();

    void loadVPDataIntoTree();

    void loadTruckDataIntoTree();

    void loadContainerDataIntoTree();

    void loadWarehouseDataIntoTree();

    void clearProductRow(int row);

    void create3DContainerInResultPlaceholder(float length, float height, float width, float weight);

    void showDefault3DContainer(float length, float height, float width);

    Qt3DCore::QEntity* createWireframeBox(Qt3DCore::QEntity* root, float length, float height, float width, const QColor &color);

    SavedData *savedDataWindow = nullptr;

    ContactUs *contactUsWindow = nullptr;

    AboutUs *aboutUsWindow = nullptr;

    Login *loginWindow = nullptr;

    Profile *profileWindow = nullptr;

    void filterTreeWidget(QTreeWidget *tree, const QString &text, int columnToSearch);

    float containerLength = 0.0f;
    float containerWidth = 0.0f;
    float containerHeight = 0.0f;

    Qt3DCore::QEntity* createColoredBox(Qt3DCore::QEntity* root, float length, float height, float width, const QColor &color);

    QList<LoadedProduct> loadedProducts;

    QSet<QString> usedColorsInContainer;

    QList<ExtremePoint> extremePoints;
    QList<PlacedBox> placedBoxes;
    Qt3DCore::QEntity* rootEntity = nullptr;
    Qt3DExtras::Qt3DWindow* container3DView = nullptr;

    void render3DContainerView();

    void renderAllProductsIntoContainer();

    void addProductToContainerProducts(const LoadedProduct& p, const QString& source);

    void showContainerFillPieChart(float usedVolume, float totalVolume);

};
#endif // MAINWINDOW_H
