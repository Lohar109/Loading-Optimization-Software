#ifndef SAVEDDATA_H
#define SAVEDDATA_H

#include <QMainWindow>
#include <QPushButton>
#include <QTreeWidget>

namespace Ui {
class SavedData;
}

class SavedData : public QMainWindow
{
    Q_OBJECT

public:
    explicit SavedData(QWidget *parent = nullptr);
    ~SavedData();

private slots:
    void on_SavedProduct_clicked();

    void on_SavedVP_clicked();

    void on_SavedTruck_clicked();

    void on_SavedContainer_clicked();

    void on_SavedWarehouse_clicked();

    void on_VPLine_textChanged(const QString &text);

    void on_TruckLine_textChanged(const QString &text);

    void on_ProductLine_textChanged(const QString &text);

    void on_ContainerLine_textChanged(const QString &text);

    void on_WarehouseLine_textChanged(const QString &text);

    void on_DeleteContainer_clicked();

    void on_DeleteWarehouse_clicked();

    void on_DeleteVP_clicked();

    void on_DeleteProduct_clicked();

    void on_DeleteTruck_clicked();

private:
    Ui::SavedData *ui;

    void setBoldButton(QPushButton* active);

    void filterTreeWidget(QTreeWidget *tree, const QString &text);

    void deleteItemFromTreeAndJson(QTreeWidget *tree, const QString &jsonFile, const QString &arrayKey);

};

#endif // SAVEDDATA_H
