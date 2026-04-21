#include "saveddata.h"
#include "ui_saveddata.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDebug>
#include <QMessageBox>

#include <QTreeWidget>

SavedData::SavedData(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::SavedData)
{
    ui->setupUi(this);

    on_SavedVP_clicked();

    connect(ui->VPLine, &QLineEdit::textChanged, this, &SavedData::on_VPLine_textChanged);

    ui->VPWidget->setStyleSheet(R"(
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
}

SavedData::~SavedData()
{
    delete ui;
}


void SavedData::setBoldButton(QPushButton* active)
{
    QList<QPushButton*> buttons = {
        ui->SavedProduct,
        ui->SavedVP,
        ui->SavedTruck,
        ui->SavedContainer,
        ui->SavedWarehouse
    };

    for (QPushButton* btn : buttons) {
        QFont font = btn->font();
        font.setBold(btn == active);
        btn->setFont(font);
    }
}


void SavedData::on_SavedProduct_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
    setBoldButton(ui->SavedProduct);

    QFile file("products_data.json");
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Could not open product_data.json");
        return;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        QMessageBox::warning(this, "Error", "JSON parse error: " + parseError.errorString());
        return;
    }

    if (!doc.isObject() || !doc["products"].isArray()) {
        QMessageBox::warning(this, "Error", "Missing or invalid 'product' array in JSON");
        return;
    }

    QJsonArray array = doc["products"].toArray();
    ui->ProductWidget->clear();
    ui->ProductWidget->setColumnCount(5);
    ui->ProductWidget->setHeaderLabels({"Name", "Length", "Width", "Height", "Weight"});
    ui->ProductWidget->setAlternatingRowColors(true);

    for (const QJsonValue &val : array) {
        QJsonObject obj = val.toObject();
        QTreeWidgetItem *item = new QTreeWidgetItem({
            obj["name"].toString(),
            QString::number(obj["length"].toDouble()),
            QString::number(obj["width"].toDouble()),
            QString::number(obj["height"].toDouble()),
            QString::number(obj["weight"].toDouble())
        });
        ui->ProductWidget->addTopLevelItem(item);
    }

    ui->ProductWidget->setColumnWidth(0, 280);
    ui->ProductWidget->setColumnWidth(1, 100);
    ui->ProductWidget->setColumnWidth(2, 100);
    ui->ProductWidget->setColumnWidth(3, 100);
    ui->ProductWidget->setColumnWidth(4, 100);

    ui->ProductWidget->setStyleSheet(R"(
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


void SavedData::filterTreeWidget(QTreeWidget *tree, const QString &text)
{
    QString searchText = text.trimmed().toLower();

    for (int i = 0; i < tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = tree->topLevelItem(i);
        QString name = item->text(0).toLower();
        bool match = name.contains(searchText);
        item->setHidden(!match);
    }
}


void SavedData::on_VPLine_textChanged(const QString &text)
{
    filterTreeWidget(ui->VPWidget, text);
}

void SavedData::on_TruckLine_textChanged(const QString &text)
{
    filterTreeWidget(ui->TruckWidget, text);
}

void SavedData::on_ProductLine_textChanged(const QString &text)
{
    filterTreeWidget(ui->ProductWidget, text);
}

void SavedData::on_ContainerLine_textChanged(const QString &text)
{
    filterTreeWidget(ui->ContainerWidget, text);
}

void SavedData::on_WarehouseLine_textChanged(const QString &text)
{
    filterTreeWidget(ui->WarehouseWidget, text);
}


void SavedData::on_SavedVP_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
    setBoldButton(ui->SavedVP);

    QFile file("vp_data.json");
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Could not open vp_data.json");
        return;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonParseError parseError;

    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        QMessageBox::warning(this, "Error", "JSON parse error: " + parseError.errorString());
        return;
    }

    if (!doc.isObject()) {
        QMessageBox::warning(this, "Error", "Expected a JSON object at the root of vp_data.json");
        return;
    }

    QJsonObject rootObj = doc.object();

    if (!rootObj.contains("vp") || !rootObj["vp"].isArray()) {
        QMessageBox::warning(this, "Error", "Missing or invalid 'vp' array in vp_data.json");
        return;
    }

    QJsonArray vpArray = rootObj["vp"].toArray();

    ui->VPWidget->clear();
    ui->VPWidget->setColumnCount(5);
    ui->VPWidget->setHeaderLabels({"Name", "Length", "Width", "Height", "Weight"});
    ui->VPWidget->setAlternatingRowColors(true);

    for (const QJsonValue &val : vpArray) {
        QJsonObject obj = val.toObject();

        QString name   = obj.value("name").toString();
        QString length = QString::number(obj.value("length").toDouble());
        QString width  = QString::number(obj.value("width").toDouble());
        QString height = QString::number(obj.value("height").toDouble());
        QString weight = QString::number(obj.value("weight").toDouble());

        QTreeWidgetItem *item = new QTreeWidgetItem({name, length, width, height, weight});
        ui->VPWidget->addTopLevelItem(item);
    }

    ui->VPWidget->setColumnWidth(0, 280);
    ui->VPWidget->setColumnWidth(1, 100);
    ui->VPWidget->setColumnWidth(2, 100);
    ui->VPWidget->setColumnWidth(3, 100);
    ui->VPWidget->setColumnWidth(4, 100);

    ui->VPWidget->setStyleSheet(R"(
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


void SavedData::on_SavedTruck_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
    setBoldButton(ui->SavedTruck);

    QFile file("truck_data.json");
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Could not open truck_data.json");
        return;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        QMessageBox::warning(this, "Error", "JSON parse error: " + parseError.errorString());
        return;
    }

    if (!doc.isObject() || !doc["trucks"].isArray()) {
        QMessageBox::warning(this, "Error", "Invalid or missing 'truck' array in JSON");
        return;
    }

    QJsonArray array = doc["trucks"].toArray();

    ui->TruckWidget->clear();
    ui->TruckWidget->setColumnCount(5);
    ui->TruckWidget->setHeaderLabels({"Name", "Length", "Width", "Height", "Weight"});
    ui->TruckWidget->setAlternatingRowColors(true);

    for (const QJsonValue &val : array) {
        QJsonObject obj = val.toObject();
        QTreeWidgetItem *item = new QTreeWidgetItem({
            obj["name"].toString(),
            QString::number(obj["length"].toDouble()),
            QString::number(obj["width"].toDouble()),
            QString::number(obj["height"].toDouble()),
            QString::number(obj["weight"].toDouble())
        });
        ui->TruckWidget->addTopLevelItem(item);
    }

    ui->TruckWidget->setColumnWidth(0, 280);
    ui->TruckWidget->setColumnWidth(1, 100);
    ui->TruckWidget->setColumnWidth(2, 100);
    ui->TruckWidget->setColumnWidth(3, 100);
    ui->TruckWidget->setColumnWidth(4, 100);

    ui->TruckWidget->setStyleSheet(R"(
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


void SavedData::on_SavedContainer_clicked()
{
        ui->stackedWidget->setCurrentIndex(3);
    setBoldButton(ui->SavedContainer);

    QFile file("container_data.json");
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Could not open container_data.json");
        return;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        QMessageBox::warning(this, "Error", "JSON parse error: " + parseError.errorString());
        return;
    }

    if (!doc.isObject() || !doc["containers"].isArray()) {
        QMessageBox::warning(this, "Error", "Missing or invalid 'container' array in JSON");
        return;
    }

    QJsonArray array = doc["containers"].toArray();
    ui->ContainerWidget->clear();
    ui->ContainerWidget->setColumnCount(5);
    ui->ContainerWidget->setHeaderLabels({"Name", "Length", "Width", "Height", "Weight"});
    ui->ContainerWidget->setAlternatingRowColors(true);

    for (const QJsonValue &val : array) {
        QJsonObject obj = val.toObject();
        QTreeWidgetItem *item = new QTreeWidgetItem({
            obj["name"].toString(),
            QString::number(obj["length"].toDouble()),
            QString::number(obj["width"].toDouble()),
            QString::number(obj["height"].toDouble()),
            QString::number(obj["weight"].toDouble())
        });
        ui->ContainerWidget->addTopLevelItem(item);
    }

    ui->ContainerWidget->setColumnWidth(0, 280);
    ui->ContainerWidget->setColumnWidth(1, 100);
    ui->ContainerWidget->setColumnWidth(2, 100);
    ui->ContainerWidget->setColumnWidth(3, 100);
    ui->ContainerWidget->setColumnWidth(4, 100);

    ui->ContainerWidget->setStyleSheet(R"(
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


void SavedData::on_SavedWarehouse_clicked()
{
    ui->stackedWidget->setCurrentIndex(4);
    setBoldButton(ui->SavedWarehouse);

    QFile file("warehouse_data.json");
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Could not open warehouse_data.json");
        return;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        QMessageBox::warning(this, "Error", "JSON parse error: " + parseError.errorString());
        return;
    }

    if (!doc.isObject() || !doc["warehouses"].isArray()) {
        QMessageBox::warning(this, "Error", "Missing or invalid 'warehouse' array in JSON");
        return;
    }

    QJsonArray array = doc["warehouses"].toArray();
    ui->WarehouseWidget->clear();
    ui->WarehouseWidget->setColumnCount(5);
    ui->WarehouseWidget->setHeaderLabels({"Name", "Length", "Width", "Height", "Weight"});
    ui->WarehouseWidget->setAlternatingRowColors(true);

    for (const QJsonValue &val : array) {
        QJsonObject obj = val.toObject();
        QTreeWidgetItem *item = new QTreeWidgetItem({
            obj["name"].toString(),
            QString::number(obj["length"].toDouble()),
            QString::number(obj["width"].toDouble()),
            QString::number(obj["height"].toDouble()),
            QString::number(obj["weight"].toDouble())
        });
        ui->WarehouseWidget->addTopLevelItem(item);
    }

    ui->WarehouseWidget->setColumnWidth(0, 280);
    ui->WarehouseWidget->setColumnWidth(1, 100);
    ui->WarehouseWidget->setColumnWidth(2, 100);
    ui->WarehouseWidget->setColumnWidth(3, 100);
    ui->WarehouseWidget->setColumnWidth(4, 100);

    ui->WarehouseWidget->setStyleSheet(R"(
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


void SavedData::on_DeleteContainer_clicked()
{
    deleteItemFromTreeAndJson(ui->ContainerWidget, "container_data.json", "containers");
}


void SavedData::on_DeleteWarehouse_clicked()
{
    deleteItemFromTreeAndJson(ui->WarehouseWidget, "warehouse_data.json", "warehouses");
}


void SavedData::on_DeleteVP_clicked()
{
    deleteItemFromTreeAndJson(ui->VPWidget, "vp_data.json", "vp");

}


void SavedData::on_DeleteProduct_clicked()
{
    deleteItemFromTreeAndJson(ui->ProductWidget, "products_data.json", "products");
}


void SavedData::on_DeleteTruck_clicked()
{
    deleteItemFromTreeAndJson(ui->TruckWidget, "truck_data.json", "trucks");
}


void SavedData::deleteItemFromTreeAndJson(QTreeWidget *tree, const QString &jsonFile, const QString &arrayKey)
{
    QTreeWidgetItem *selectedItem = tree->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "No Selection", "Please select an item to delete.");
        return;
    }

    QString nameToDelete = selectedItem->text(0);

    // Confirm delete
    QMessageBox::StandardButton confirm = QMessageBox::question(
        this,
        "Confirm Deletion",
        "Are you sure you want to permanently delete \"" + nameToDelete + "\"?",
        QMessageBox::Yes | QMessageBox::No
        );

    if (confirm != QMessageBox::Yes)
        return;

    delete selectedItem;

    QFile file(jsonFile);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Could not open " + jsonFile);
        return;
    }

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
    file.close();

    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        QMessageBox::warning(this, "Error", "Failed to parse " + jsonFile);
        return;
    }

    QJsonObject root = doc.object();
    if (!root.contains(arrayKey) || !root[arrayKey].isArray()) {
        QMessageBox::warning(this, "Error", "Missing or invalid '" + arrayKey + "' array in JSON.");
        return;
    }

    QJsonArray oldArray = root[arrayKey].toArray();
    QJsonArray newArray;

    for (const QJsonValue &val : oldArray) {
        QJsonObject obj = val.toObject();
        if (obj["name"].toString() != nameToDelete) {
            newArray.append(obj);
        }
    }

    root[arrayKey] = newArray;

    QFile outFile(jsonFile);
    if (!outFile.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, "Error", "Could not write to " + jsonFile);
        return;
    }

    outFile.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    outFile.close();
}
