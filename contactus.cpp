#include "contactus.h"
#include "ui_contactus.h"

#include <QMessageBox>
#include <QSslSocket>
#include <QTextStream>
#include <QMessageBox>
#include <QRegularExpression>


ContactUs::ContactUs(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ContactUs)
{
    ui->setupUi(this);

    ui->CompanyMail->setText("vaibhavlohar109@gmail.com"); //poojagilada01@gmail.com
    ui->CompanyMail->setReadOnly(true);

    ui->UserMail->setStyleSheet(R"(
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

    ui->CompanyMail->setStyleSheet(R"(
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

    ui->Subject->setStyleSheet(R"(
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

    ui->DiscriptionBox->setStyleSheet(R"(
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

ContactUs::~ContactUs()
{
    delete ui;
}


void ContactUs::on_Send_clicked()
{
    QString userMail = ui->UserMail->text().trimmed();
    QString companyMail = ui->CompanyMail->text().trimmed();
    QString subject = ui->Subject->text().trimmed();
    QString body = ui->DiscriptionBox->toPlainText().trimmed();

    if (userMail.isEmpty() || subject.isEmpty() || body.isEmpty()) {
        QMessageBox::warning(this, "Incomplete Form", "Please fill all fields: Email, Subject, and Message.");
        return;
    }

    QRegularExpression emailRegex(
        R"((^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\.[a-zA-Z0-9-.]+$))"
        );
    QRegularExpressionMatch match = emailRegex.match(userMail);

    if (!match.hasMatch()) {
        QMessageBox::warning(this, "Invalid Email", "Please enter a valid email address.");
        ui->UserMail->setFocus();
        return;
    }

    QSslSocket* socket = new QSslSocket(this);
    socket->connectToHostEncrypted("smtp.gmail.com", 465);
    if (!socket->waitForEncrypted(10000)) {
        QMessageBox::warning(this, "Error", "SSL connection failed.");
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

    QString yourGmail = "vaibhavlohar109@gmail.com";
    QString appPassword = "sjzu wrtk zrzl otwc";

    t << "AUTH LOGIN\r\n"; t.flush(); waitReply();
    t << QByteArray(yourGmail.toUtf8()).toBase64() << "\r\n"; t.flush(); waitReply();
    t << QByteArray(appPassword.toUtf8()).toBase64() << "\r\n"; t.flush(); waitReply();

    t << "MAIL FROM:<" << yourGmail << ">\r\n"; t.flush(); waitReply();
    t << "RCPT TO:<" << companyMail << ">\r\n"; t.flush(); waitReply();
    t << "DATA\r\n"; t.flush(); waitReply();

    t << "From: " << userMail << " <" << yourGmail << ">\r\n";
    t << "Reply-To: " << userMail << "\r\n";
    t << "To: " << companyMail << "\r\n";
    t << "Subject: " << subject << " [From: " << userMail << "]\r\n";

    t << "Content-Type: text/plain; charset=UTF-8\r\n";
    t << "This message was sent by: " << userMail << "\n\n";
    t << body << "\r\n";
    t << ".\r\n";  // End email
    t.flush(); waitReply();

    t << "QUIT\r\n"; t.flush();
    socket->waitForDisconnected();

    QMessageBox::information(this, "Success", "Your email has been sent successfully!");

    ui->UserMail->clear();
    ui->Subject->clear();
    ui->DiscriptionBox->clear();
}

