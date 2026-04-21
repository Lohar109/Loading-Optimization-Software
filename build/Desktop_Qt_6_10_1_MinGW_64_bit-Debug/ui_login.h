/********************************************************************************
** Form generated from reading UI file 'login.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGIN_H
#define UI_LOGIN_H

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

class Ui_Login
{
public:
    QWidget *centralwidget;
    QWidget *widget;
    QFrame *frame;
    QPushButton *pushButton;
    QLineEdit *UserName;
    QLineEdit *Password;
    QPushButton *RegisterButton;
    QPushButton *ForgotButton;
    QPushButton *Submit;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Login)
    {
        if (Login->objectName().isEmpty())
            Login->setObjectName("Login");
        Login->resize(682, 807);
        centralwidget = new QWidget(Login);
        centralwidget->setObjectName("centralwidget");
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(0, 0, 661, 731));
        widget->setStyleSheet(QString::fromUtf8("background-color: #87CEEB;\n"
""));
        frame = new QFrame(widget);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(100, 120, 390, 321));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        pushButton = new QPushButton(frame);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(110, 10, 170, 70));
        QFont font;
        font.setPointSize(30);
        pushButton->setFont(font);
        pushButton->setStyleSheet(QString::fromUtf8("border:none;\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/login-svgrepo-com.svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        pushButton->setIcon(icon);
        pushButton->setIconSize(QSize(50, 50));
        UserName = new QLineEdit(frame);
        UserName->setObjectName("UserName");
        UserName->setGeometry(QRect(50, 100, 290, 30));
        QFont font1;
        font1.setPointSize(14);
        UserName->setFont(font1);
        Password = new QLineEdit(frame);
        Password->setObjectName("Password");
        Password->setGeometry(QRect(50, 160, 290, 30));
        Password->setFont(font1);
        RegisterButton = new QPushButton(frame);
        RegisterButton->setObjectName("RegisterButton");
        RegisterButton->setGeometry(QRect(270, 190, 60, 30));
        QFont font2;
        font2.setPointSize(10);
        RegisterButton->setFont(font2);
        RegisterButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        RegisterButton->setStyleSheet(QString::fromUtf8("border:none;\n"
""));
        ForgotButton = new QPushButton(frame);
        ForgotButton->setObjectName("ForgotButton");
        ForgotButton->setGeometry(QRect(50, 190, 130, 29));
        ForgotButton->setFont(font2);
        ForgotButton->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        ForgotButton->setStyleSheet(QString::fromUtf8("border:none;\n"
""));
        Submit = new QPushButton(frame);
        Submit->setObjectName("Submit");
        Submit->setGeometry(QRect(140, 260, 120, 40));
        Submit->setFont(font1);
        Submit->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Login->setCentralWidget(centralwidget);
        menubar = new QMenuBar(Login);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 682, 26));
        Login->setMenuBar(menubar);
        statusbar = new QStatusBar(Login);
        statusbar->setObjectName("statusbar");
        Login->setStatusBar(statusbar);

        retranslateUi(Login);

        QMetaObject::connectSlotsByName(Login);
    } // setupUi

    void retranslateUi(QMainWindow *Login)
    {
        Login->setWindowTitle(QCoreApplication::translate("Login", "MainWindow", nullptr));
        pushButton->setText(QCoreApplication::translate("Login", "Login", nullptr));
        UserName->setPlaceholderText(QCoreApplication::translate("Login", "User Name", nullptr));
        Password->setPlaceholderText(QCoreApplication::translate("Login", "Password", nullptr));
        RegisterButton->setText(QCoreApplication::translate("Login", "Register", nullptr));
        ForgotButton->setText(QCoreApplication::translate("Login", "Forgot Password", nullptr));
        Submit->setText(QCoreApplication::translate("Login", "Submit", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Login: public Ui_Login {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGIN_H
