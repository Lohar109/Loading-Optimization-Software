#include "forgotpassword.h"
#include "ui_forgotpassword.h"

#include <QMessageBox>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>
#include <QRandomGenerator>
#include <QSslSocket>
#include <QIntValidator>


ForgotPassword::ForgotPassword(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ForgotPassword)
{
    ui->setupUi(this);

    ui->ForgotPassWordEMailOTP->setMaxLength(6);
     ui->ForgotPassWordEMailOTP->setValidator(new QIntValidator(000000, 999999, this));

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


    ui->ForgotPassWordEMail->setStyleSheet(R"(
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

    ui->ForgotPassWordEMailOTP->setStyleSheet(R"(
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

    ui->NewPassword->setStyleSheet(R"(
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

    ui->ConfirmPassword->setStyleSheet(R"(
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

    ui->GetForgotPassWordEmailOTP->setStyleSheet(R"(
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

ForgotPassword::~ForgotPassword()
{
    delete ui;
}


void ForgotPassword::on_GetForgotPassWordEmailOTP_clicked()
{
    QString input = ui->ForgotPassWordEMail->text().trimmed();  // Can be email or username

    if (input.isEmpty()) {
        QMessageBox::warning(this, "Missing Field", "Please enter your registered email or username.");
        return;
    }

    QString matchedEmail;
    QFile file("users.json");

    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);

        if (doc.isArray()) {
            QJsonArray usersArray = doc.array();
            for (const QJsonValue &value : usersArray) {
                QJsonObject user = value.toObject();
                QString email = user["email"].toString().trimmed();
                QString username = user["username"].toString().trimmed();

                if (input == email || input == username) {
                    matchedEmail = email;
                    break;
                }
            }
        }
        file.close();
    }

    if (matchedEmail.isEmpty()) {
        QMessageBox::warning(this, "Not Registered", "No user found with that email or username.");
        return;
    }

    QRegularExpression gmailRegex(R"(^[a-zA-Z0-9_.+-]+@gmail\.com$)");
    if (!gmailRegex.match(matchedEmail).hasMatch()) {
        QMessageBox::warning(this, "Invalid Email", "The registered email is not a valid Gmail address.");
        return;
    }

    resolvedEmail = matchedEmail;

    generatedOTP = this->generateOTP();
    sendOTPEmail(matchedEmail, generatedOTP);

    QMessageBox::information(this, "OTP Sent", "A verification OTP has been sent to the user's registered Gmail address.");
}


QString ForgotPassword::generateOTP()
{
    return QString::number(QRandomGenerator::global()->bounded(100000, 999999));  // Generates a 6-digit OTP
}


void ForgotPassword::sendOTPEmail(const QString &email, const QString &otp)
{
    QString subject = "Password Reset OTP";
    QString message = "Your OTP for password reset is: " + otp + "\n\nPlease use this OTP to reset your password.\n\nWarm regards,\nYour App Team";

    QString appEmail = "vaibhavlohar109@gmail.com";         // Your Gmail
    QString appPassword = "sjzu wrtk zrzl otwc";      // Your Gmail App Password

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

    t << "From: Loading Optimization Software <" << appEmail << ">\r\n";
    t << "To: <" << email << ">\r\n";
    t << "Subject: " << subject << "\r\n";
    t << "Content-Type: text/plain; charset=UTF-8\r\n\r\n";
    t << message << "\r\n";
    t << ".\r\n"; t.flush(); waitReply();

    t << "QUIT\r\n"; t.flush();
    socket->waitForDisconnected();
}

void ForgotPassword::on_Submit_clicked()
{
    QString otpInput     = ui->ForgotPassWordEMailOTP->text().trimmed();
    QString newPassword  = ui->NewPassword->text().trimmed();
    QString confirmPass  = ui->ConfirmPassword->text().trimmed();

    // ✅ Check all fields
    if (resolvedEmail.isEmpty() || otpInput.isEmpty() || newPassword.isEmpty() || confirmPass.isEmpty()) {
        QMessageBox::warning(this, "Missing Fields", "Please complete all fields.");
        return;
    }

    // ✅ OTP check
    if (otpInput != generatedOTP) {
        QMessageBox::warning(this, "Invalid OTP", "The OTP you entered is incorrect.");
        return;
    }

    // ✅ Password match
    if (newPassword != confirmPass) {
        QMessageBox::warning(this, "Mismatch", "Passwords do not match.");
        return;
    }

    // ✅ Update users.json
    QFile file("users.json");
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, "Error", "Could not open users.json");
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
    bool userFound = false;

    for (int i = 0; i < usersArray.size(); ++i) {
        QJsonObject user = usersArray[i].toObject();
        if (user["email"].toString().trimmed() == resolvedEmail) {
            QString oldPassword = user["password"].toString().trimmed();

            if (newPassword == oldPassword) {
                QMessageBox::warning(this, "Same Password", "New password cannot be the same as your current password.");
                return;
            }

            user["password"] = newPassword;
            usersArray[i] = user;
            userFound = true;
            break;
        }

    }

    if (!userFound) {
        QMessageBox::critical(this, "Error", "User not found in file.");
        return;
    }

    // ✅ Save updated data
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        QMessageBox::critical(this, "Error", "Failed to save updated password.");
        return;
    }

    file.write(QJsonDocument(usersArray).toJson(QJsonDocument::Indented));
    file.close();

    QMessageBox::information(this, "Success", "Password updated successfully!");
    this->close();
}


