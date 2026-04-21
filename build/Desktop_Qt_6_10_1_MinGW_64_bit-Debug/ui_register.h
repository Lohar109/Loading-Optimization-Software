/********************************************************************************
** Form generated from reading UI file 'register.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTER_H
#define UI_REGISTER_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Register
{
public:
    QWidget *centralwidget;
    QWidget *widget;
    QFrame *frame;
    QLineEdit *RegisterUserName;
    QLineEdit *RegisterCompanyName;
    QLineEdit *RegisterMobile;
    QLineEdit *RegisterMobile_2;
    QLineEdit *RegisterEMail;
    QPushButton *GetEmailOTP;
    QLineEdit *EMailOTP;
    QLineEdit *RegisterPassword;
    QLineEdit *RegisterConfirmPassword;
    QPushButton *RegisterSubmit;
    QPushButton *pushButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Register)
    {
        if (Register->objectName().isEmpty())
            Register->setObjectName("Register");
        Register->resize(1176, 857);
        centralwidget = new QWidget(Register);
        centralwidget->setObjectName("centralwidget");
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(0, 0, 721, 821));
        widget->setStyleSheet(QString::fromUtf8("background-color: #87CEEB;"));
        frame = new QFrame(widget);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(110, 50, 480, 560));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        RegisterUserName = new QLineEdit(frame);
        RegisterUserName->setObjectName("RegisterUserName");
        RegisterUserName->setGeometry(QRect(80, 100, 320, 30));
        RegisterCompanyName = new QLineEdit(frame);
        RegisterCompanyName->setObjectName("RegisterCompanyName");
        RegisterCompanyName->setGeometry(QRect(80, 160, 320, 30));
        RegisterMobile = new QLineEdit(frame);
        RegisterMobile->setObjectName("RegisterMobile");
        RegisterMobile->setGeometry(QRect(120, 220, 280, 30));
        RegisterMobile_2 = new QLineEdit(frame);
        RegisterMobile_2->setObjectName("RegisterMobile_2");
        RegisterMobile_2->setGeometry(QRect(80, 220, 40, 31));
        RegisterEMail = new QLineEdit(frame);
        RegisterEMail->setObjectName("RegisterEMail");
        RegisterEMail->setGeometry(QRect(80, 280, 320, 30));
        GetEmailOTP = new QPushButton(frame);
        GetEmailOTP->setObjectName("GetEmailOTP");
        GetEmailOTP->setGeometry(QRect(307, 320, 93, 29));
        GetEmailOTP->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        EMailOTP = new QLineEdit(frame);
        EMailOTP->setObjectName("EMailOTP");
        EMailOTP->setGeometry(QRect(220, 320, 80, 30));
        RegisterPassword = new QLineEdit(frame);
        RegisterPassword->setObjectName("RegisterPassword");
        RegisterPassword->setGeometry(QRect(80, 370, 320, 30));
        RegisterConfirmPassword = new QLineEdit(frame);
        RegisterConfirmPassword->setObjectName("RegisterConfirmPassword");
        RegisterConfirmPassword->setGeometry(QRect(80, 430, 320, 30));
        RegisterSubmit = new QPushButton(frame);
        RegisterSubmit->setObjectName("RegisterSubmit");
        RegisterSubmit->setGeometry(QRect(290, 480, 110, 40));
        QFont font;
        font.setPointSize(14);
        RegisterSubmit->setFont(font);
        RegisterSubmit->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        pushButton = new QPushButton(frame);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(74, 10, 320, 70));
        QFont font1;
        font1.setPointSize(30);
        pushButton->setFont(font1);
        pushButton->setStyleSheet(QString::fromUtf8("border:none;\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/icons8-registration-50.png"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        pushButton->setIcon(icon);
        pushButton->setIconSize(QSize(50, 50));
        Register->setCentralWidget(centralwidget);
        menubar = new QMenuBar(Register);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1176, 26));
        Register->setMenuBar(menubar);
        statusbar = new QStatusBar(Register);
        statusbar->setObjectName("statusbar");
        Register->setStatusBar(statusbar);

        retranslateUi(Register);

        QMetaObject::connectSlotsByName(Register);
    } // setupUi

    void retranslateUi(QMainWindow *Register)
    {
        Register->setWindowTitle(QCoreApplication::translate("Register", "MainWindow", nullptr));
        RegisterUserName->setPlaceholderText(QCoreApplication::translate("Register", "Create UserName", nullptr));
        RegisterCompanyName->setPlaceholderText(QCoreApplication::translate("Register", "Company Name", nullptr));
        RegisterMobile->setPlaceholderText(QCoreApplication::translate("Register", "Mobile Number", nullptr));
        RegisterMobile_2->setText(QCoreApplication::translate("Register", "+91", nullptr));
        RegisterMobile_2->setPlaceholderText(QCoreApplication::translate("Register", "Number", nullptr));
        RegisterEMail->setPlaceholderText(QCoreApplication::translate("Register", "E-Mail", nullptr));
        GetEmailOTP->setText(QCoreApplication::translate("Register", "Get OTP", nullptr));
        RegisterPassword->setPlaceholderText(QCoreApplication::translate("Register", "Create PassWord", nullptr));
        RegisterConfirmPassword->setPlaceholderText(QCoreApplication::translate("Register", "Confirm PassWord", nullptr));
        RegisterSubmit->setText(QCoreApplication::translate("Register", "Register", nullptr));
        pushButton->setText(QCoreApplication::translate("Register", "Registration", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Register: public Ui_Register {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTER_H
