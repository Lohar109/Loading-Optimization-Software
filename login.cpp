#include "login.h"
#include "ui_login.h"
#include "forgotpassword.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>
#include "mainwindow.h"


Login::Login(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    ui->frame->setStyleSheet(R"(
    background-color: white;
    border-radius: 20px;
)");

    ui->Password->setStyleSheet(R"(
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

    ui->UserName->setStyleSheet(R"(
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

    ui->Submit->setStyleSheet(R"(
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

}

Login::~Login()
{
    delete ui;
}

#include "forgotpassword.h"

void Login::on_ForgotButton_clicked()
{
    // Create a pointer to the ForgotPassword window
    ForgotPassword *forgotPasswordWindow = new ForgotPassword(this);

    // Set up the ForgotPassword window
    forgotPasswordWindow->setFixedSize(600, 650);  // Set a fixed size
    forgotPasswordWindow->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);
    forgotPasswordWindow->move(450, 80);  // Position the window on the screen
    forgotPasswordWindow->setWindowTitle("Forgot Password");

    // Show the ForgotPassword window
    forgotPasswordWindow->show();
}


void Login::on_RegisterButton_clicked()
{
    if (!registerWindow) {
        registerWindow = new Register(this);

        registerWindow->setFixedSize(700, 700);

        registerWindow->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);

        registerWindow->move(375, 60);

        registerWindow->setWindowTitle("Regiater");
    }

    registerWindow->show();
    registerWindow->raise();
    registerWindow->activateWindow();
}




void Login::on_Submit_clicked()
{
    QString enteredUsername = ui->UserName->text().trimmed();
    QString enteredPassword = ui->Password->text();

    if (enteredUsername.isEmpty() || enteredPassword.isEmpty()) {
        QMessageBox::warning(this, "Missing Fields", "Please enter both username and password.");
        return;
    }

    QFile file("users.json");
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, "Error", "Could not open user database.");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        QMessageBox::critical(this, "Error", "Invalid user data format.");
        return;
    }

    QJsonArray usersArray = doc.array();
    bool loginSuccess = false;

    for (const QJsonValue &value : usersArray) {
        QJsonObject userObj = value.toObject();
        QString storedUsername = userObj["username"].toString();
        QString storedPassword = userObj["password"].toString();

        if (storedUsername == enteredUsername && storedPassword == enteredPassword) {
            loginSuccess = true;
            break;
        }
    }

    if (loginSuccess) {

        MainWindow *mainWindow = new MainWindow();
        mainWindow->showMaximized();

        this->close();
    } else {
        QMessageBox::warning(this, "Login Failed", "Invalid username or password.");
    }
}

