#include "profile.h"
#include "ui_profile.h"
#include <QMessageBox>

Profile::Profile(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Profile)
{
    ui->setupUi(this);

    ui->Name->setEnabled(false);
    ui->DateOFBirth->setEnabled(false);
    ui->City->setEnabled(false);
    ui->Gender->setEnabled(false);
    ui->Address->setEnabled(false);

    ui->SaveProfile->setEnabled(false);

    ui->EditProfile->setStyleSheet(R"(
    QPushButton {
        background-color: #ffba5a;
        color: white;
        padding: 8px;
        border: none;
        border-radius: 8px;
        font-weight: bold;
    }

    QPushButton:hover {
        background-color: #ff9050;
    }

    QPushButton#registerBtn,
    QPushButton#forgotBtn {
        background-color: transparent;
        color: #2b6cb0;
        font-size: 13px;
        text-decoration: underline;
    }

    QPushButton#registerBtn:hover,
    QPushButton#forgotBtn:hover {
        color: #1a4d8f;
    }
)");

    ui->SaveProfile->setStyleSheet(R"(
    QPushButton {
        background-color: #5d9cec;
        color: white;
        padding: 8px;
        border: none;
        border-radius: 8px;
        font-weight: bold;
    }

    QPushButton:hover {
        background-color: #4a8ad4;
    }

    QPushButton#registerBtn,
    QPushButton#forgotBtn {
        background-color: transparent;
        color: #2b6cb0;
        font-size: 13px;
        text-decoration: underline;
    }

    QPushButton#registerBtn:hover,
    QPushButton#forgotBtn:hover {
        color: #1a4d8f;
    }
)");

    ui->frame->setStyleSheet(R"(
    background-color: white;
    border-radius: 20px;
)");

    ui->Name->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 16px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->City->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 16px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->DateOFBirth->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 10px;
        font-size: 16px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->Gender->setStyleSheet(R"(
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

    ui->Address->setStyleSheet(R"(
QTextEdit {
        border: 1px solid #999999;
        border-radius: 10px;
        padding: 6px 10px;
        font-size: 16px;
        background-color: #ffffff;
        color: #333333;
    }

    QTextEdit:focus {
        border: 1px solid #66B8FF;
    }
)");
}

Profile::~Profile()
{
    delete ui;
}

void Profile::on_EditProfile_clicked()
{
    ui->Name->setEnabled(true);
    ui->DateOFBirth->setEnabled(true);
    ui->City->setEnabled(true);
    ui->Gender->setEnabled(true);
    ui->Address->setEnabled(true);

    ui->Name->setFocus();
    ui->SaveProfile->setEnabled(true);
}

void Profile::on_SaveProfile_clicked()
{
    QString name = ui->Name->text().trimmed();
    QString dob = ui->DateOFBirth->text().trimmed();
    QString city = ui->City->text().trimmed();
    QString gender = ui->Gender->currentText().trimmed();
    QString address = ui->Address->toPlainText().trimmed();

    // Validate empty fields
    if (name.isEmpty() || dob.isEmpty() || city.isEmpty() ||
        gender.isEmpty() || address.isEmpty()) {
        QMessageBox::warning(this, "Incomplete Fields", "Please fill in all the profile fields.");
        return;
    }

    // Validate Date Format dd/mm/yyyy
    QRegularExpression dateRegex(R"(^\d{2}/\d{2}/\d{4}$)");
    if (!dateRegex.match(dob).hasMatch()) {
        QMessageBox::warning(this, "Invalid Date", "Date of Birth must be in format dd/mm/yyyy.");
        ui->DateOFBirth->setFocus();
        return;
    }

    // Disable fields after saving
    ui->Name->setEnabled(false);
    ui->DateOFBirth->setEnabled(false);
    ui->City->setEnabled(false);
    ui->Gender->setEnabled(false);
    ui->Address->setEnabled(false);

    ui->SaveProfile->setEnabled(false);
    QMessageBox::information(this, "Profile Saved", "Your profile information has been saved.");
}

