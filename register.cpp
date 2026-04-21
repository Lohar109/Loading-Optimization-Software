#include "register.h"
#include "ui_register.h"
#include "mainwindow.h"

#include <cstdlib>
#include <ctime>
#include <QMessageBox>
#include <QSslSocket>
#include <QTextStream>
#include <QRegularExpression>
#include <QRandomGenerator>
#include <QIntValidator>

#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QFile>


Register::Register(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Register)
{
    ui->setupUi(this);

    ui->EMailOTP->setMaxLength(6);
    ui->EMailOTP->setValidator(new QIntValidator(000000, 999999, this));

    ui->RegisterMobile_2->setEnabled(false);
    ui->RegisterMobile->setValidator(new QIntValidator(1000000000, 9999999999, this));


    ui->widget->setStyleSheet(R"(
    QWidget {
        background-color: #87CEEB;
        );
    }
)");

    ui->frame->setStyleSheet(R"(
    background-color: white;
    border-radius: 20px;
)");

    ui->RegisterCompanyName->setStyleSheet(R"(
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

    ui->RegisterConfirmPassword->setStyleSheet(R"(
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

    ui->RegisterEMail->setStyleSheet(R"(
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

    ui->RegisterMobile->setStyleSheet(R"(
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

    ui->RegisterMobile_2->setStyleSheet(R"(
    QLineEdit {
        border: 1px solid #4CAF50;
        border-radius: 10px;
        padding: 0px 3px;
        font-size: 16px;
        border-color: #999999;
    }
    QLineEdit:focus {
        border-color: #66B8FF;
    }
)");

    ui->RegisterPassword->setStyleSheet(R"(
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

    ui->RegisterUserName->setStyleSheet(R"(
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

    ui->EMailOTP->setStyleSheet(R"(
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

    ui->RegisterSubmit->setStyleSheet(R"(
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

    ui->GetEmailOTP->setStyleSheet(R"(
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

Register::~Register()
{
    delete ui;
}


void Register::on_RegisterSubmit_clicked()
{
    QString username     = ui->RegisterUserName->text().trimmed();
    QString companyName  = ui->RegisterCompanyName->text().trimmed();
    QString email        = ui->RegisterEMail->text().trimmed();
    QString mobile       = ui->RegisterMobile->text().trimmed();
    QString password     = ui->RegisterPassword->text();
    QString confirmPass  = ui->RegisterConfirmPassword->text();

    if (username.isEmpty() || companyName.isEmpty() || email.isEmpty() ||
        mobile.isEmpty() || password.isEmpty() || confirmPass.isEmpty()) {
        QMessageBox::warning(this, "Missing Fields", "Please fill in all fields.");
        return;
    }

    QRegularExpression emailRegex(
        R"((^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+$))"
        );
    if (!emailRegex.match(email).hasMatch()) {
        QMessageBox::warning(this, "Invalid Email", "Please enter a valid email address.");
        ui->RegisterEMail->setFocus();
        return;
    }

    QRegularExpression mobileRegex(R"(^\d{10}$)");
    if (!mobileRegex.match(mobile).hasMatch()) {
        QMessageBox::warning(this, "Invalid Mobile", "Please enter a valid 10-digit mobile number.");
        ui->RegisterMobile->setFocus();
        return;
    }

    if (password != confirmPass) {
        QMessageBox::warning(this, "Password Mismatch", "Passwords do not match.");
        ui->RegisterConfirmPassword->setFocus();
        return;
    }

    if (ui->EMailOTP->text().trimmed() != generatedOTP) {
        QMessageBox::warning(this, "Invalid OTP", "The OTP you entered is incorrect.");
        return;
    }

    QJsonObject newUser;
    newUser["username"]     = username;
    newUser["companyName"]  = companyName;
    newUser["mobile"]       = mobile;
    newUser["email"]        = email;
    newUser["password"]     = password;  // You can hash this for safety

    QString filePath = "users.json";
    QFile file(filePath);
    QJsonArray usersArray;

    if (file.exists()) {
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);
            if (doc.isArray()) {
                usersArray = doc.array();
            }
            file.close();
        }
    }

    for (const QJsonValue &val : usersArray) {
        QJsonObject existingUser = val.toObject();
        QString existingEmail = existingUser["email"].toString().trimmed();
        QString existingMobile = existingUser["mobile"].toString().trimmed();

        if (existingEmail.compare(email, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, "Already Registered", "This email is already registered.");
            return;
        }

        if (existingMobile == mobile) {
            QMessageBox::warning(this, "Already Registered", "This mobile number is already registered.");
            return;
        }
    }

    usersArray.append(newUser);

    if (file.open(QIODevice::WriteOnly)) {
        QJsonDocument saveDoc(usersArray);
        file.write(saveDoc.toJson(QJsonDocument::Indented));
        file.close();
    }

    QMessageBox::information(this, "Registration Successful", "You have been registered successfully!");

    QString subject = "Registration Successful";
    QString message = "Dear " + username + ",\n\n"
                                           "Thank you for registering with us.\n"
                                           "Your account has been successfully created.\n\n"
                                           "Warm regards,\n"
                                           "Loading Optimization Software";

    QString appEmail = "vaibhavlohar109@gmail.com";
    QString appPassword = "sjzu wrtk zrzl otwc";

    QSslSocket* socket = new QSslSocket(this);
    socket->connectToHostEncrypted("smtp.gmail.com", 465);
    if (!socket->waitForEncrypted(10000)) {
        QMessageBox::warning(this, "Email Error", "Could not connect to Gmail SMTP.");
        return;
    }

    QTextStream t(socket);
    auto waitReply = [&]() {
        while (socket->waitForReadyRead(3000)) {
            QString line = socket->readLine();
            qDebug() << line.trimmed();
            if (line.startsWith("235") || line.startsWith("250") || line.startsWith("354")) break;
        }
    };

    t << "EHLO localhost\r\n"; t.flush(); waitReply();
    t << "AUTH LOGIN\r\n"; t.flush(); waitReply();
    t << QByteArray(appEmail.toUtf8()).toBase64() << "\r\n"; t.flush(); waitReply();
    t << QByteArray(appPassword.toUtf8()).toBase64() << "\r\n"; t.flush(); waitReply();
    t << "MAIL FROM:<" << appEmail << ">\r\n"; t.flush(); waitReply();
    t << "RCPT TO:<" << email << ">\r\n"; t.flush(); waitReply();
    t << "DATA\r\n"; t.flush(); waitReply();

    t << "From: Loading Optimization <" << appEmail << ">\r\n";
    t << "To: <" << email << ">\r\n";
    t << "Subject: " << subject << "\r\n";
    t << "Content-Type: text/plain; charset=UTF-8\r\n\r\n";
    t << message << "\r\n";
    t << ".\r\n"; t.flush(); waitReply();

    t << "QUIT\r\n"; t.flush();
    socket->waitForDisconnected();

    this->close();
}


void Register::on_GetEmailOTP_clicked()
{
    QString email = ui->RegisterEMail->text().trimmed();

    if (email.isEmpty()) {
        QMessageBox::warning(this, "Missing Email", "Please enter your email first.");
        return;
    }

    QRegularExpression emailRegex(
        R"((^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+$))"
        );
    if (!emailRegex.match(email).hasMatch()) {
        QMessageBox::warning(this, "Invalid Email", "Please enter a valid email address.");
        ui->RegisterEMail->setFocus();
        return;
    }

    generatedOTP = QString::number(QRandomGenerator::global()->bounded(123456, 999999));

    QString appEmail = "vaibhavlohar109@gmail.com";
    QString appPassword = "sjzu wrtk zrzl otwc";
    QString subject = "Your One Time Password";
    QString message = "Your OTP for email verification is: " + generatedOTP + "\nWarm Regards\nUser";

    QSslSocket* socket = new QSslSocket(this);
    socket->connectToHostEncrypted("smtp.gmail.com", 465);
    if (!socket->waitForEncrypted(10000)) {
        QMessageBox::warning(this, "Error", "Could not connect to Gmail SMTP.");
        return;
    }

    QTextStream t(socket);
    auto waitReply = [&]() {
        while (socket->waitForReadyRead(3000)) {
            QString line = socket->readLine();
            qDebug() << line.trimmed();
            if (line.startsWith("235") || line.startsWith("250") || line.startsWith("354")) break;
        }
    };

    t << "EHLO localhost\r\n"; t.flush(); waitReply();
    t << "AUTH LOGIN\r\n"; t.flush(); waitReply();
    t << QByteArray(appEmail.toUtf8()).toBase64() << "\r\n"; t.flush(); waitReply();
    t << QByteArray(appPassword.toUtf8()).toBase64() << "\r\n"; t.flush(); waitReply();
    t << "MAIL FROM:<" << appEmail << ">\r\n"; t.flush(); waitReply();
    t << "RCPT TO:<" << email << ">\r\n"; t.flush(); waitReply();
    t << "DATA\r\n"; t.flush(); waitReply();

    t << "From: Loading Optimization Software <" << appEmail << ">\r\n";
    t << "To: <" << email << ">\r\n";
    t << "Subject: " << subject << "\r\n";
    t << "Content-Type: text/plain; charset=UTF-8\r\n\r\n";
    t << message << "\r\n";
    t << ".\r\n"; t.flush(); waitReply();

    t << "QUIT\r\n"; t.flush();
    socket->waitForDisconnected();

    QMessageBox::information(this, "OTP Sent", "OTP has been sent to your email.");
}


