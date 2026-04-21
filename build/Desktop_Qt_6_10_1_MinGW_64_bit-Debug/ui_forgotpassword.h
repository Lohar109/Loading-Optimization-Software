/********************************************************************************
** Form generated from reading UI file 'forgotpassword.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORGOTPASSWORD_H
#define UI_FORGOTPASSWORD_H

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

class Ui_ForgotPassword
{
public:
    QWidget *centralwidget;
    QWidget *widget;
    QFrame *frame;
    QPushButton *pushButton;
    QPushButton *Submit;
    QLineEdit *ForgotPassWordEMail;
    QPushButton *GetForgotPassWordEmailOTP;
    QLineEdit *ForgotPassWordEMailOTP;
    QLineEdit *NewPassword;
    QLineEdit *ConfirmPassword;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *ForgotPassword)
    {
        if (ForgotPassword->objectName().isEmpty())
            ForgotPassword->setObjectName("ForgotPassword");
        ForgotPassword->resize(731, 856);
        centralwidget = new QWidget(ForgotPassword);
        centralwidget->setObjectName("centralwidget");
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(0, 0, 721, 821));
        widget->setStyleSheet(QString::fromUtf8("background-color: #87CEEB;\n"
""));
        frame = new QFrame(widget);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(104, 100, 390, 370));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        pushButton = new QPushButton(frame);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(20, 10, 320, 70));
        QFont font;
        font.setPointSize(20);
        pushButton->setFont(font);
        pushButton->setStyleSheet(QString::fromUtf8("border:none;\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/icons8-forgot-password-50.png"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        pushButton->setIcon(icon);
        pushButton->setIconSize(QSize(50, 50));
        Submit = new QPushButton(frame);
        Submit->setObjectName("Submit");
        Submit->setGeometry(QRect(140, 310, 120, 40));
        QFont font1;
        font1.setPointSize(14);
        Submit->setFont(font1);
        Submit->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        ForgotPassWordEMail = new QLineEdit(frame);
        ForgotPassWordEMail->setObjectName("ForgotPassWordEMail");
        ForgotPassWordEMail->setGeometry(QRect(20, 110, 320, 30));
        GetForgotPassWordEmailOTP = new QPushButton(frame);
        GetForgotPassWordEmailOTP->setObjectName("GetForgotPassWordEmailOTP");
        GetForgotPassWordEmailOTP->setGeometry(QRect(247, 150, 93, 29));
        GetForgotPassWordEmailOTP->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        ForgotPassWordEMailOTP = new QLineEdit(frame);
        ForgotPassWordEMailOTP->setObjectName("ForgotPassWordEMailOTP");
        ForgotPassWordEMailOTP->setGeometry(QRect(160, 150, 80, 30));
        NewPassword = new QLineEdit(frame);
        NewPassword->setObjectName("NewPassword");
        NewPassword->setGeometry(QRect(20, 200, 320, 30));
        ConfirmPassword = new QLineEdit(frame);
        ConfirmPassword->setObjectName("ConfirmPassword");
        ConfirmPassword->setGeometry(QRect(20, 260, 320, 30));
        ForgotPassword->setCentralWidget(centralwidget);
        menubar = new QMenuBar(ForgotPassword);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 731, 26));
        ForgotPassword->setMenuBar(menubar);
        statusbar = new QStatusBar(ForgotPassword);
        statusbar->setObjectName("statusbar");
        ForgotPassword->setStatusBar(statusbar);

        retranslateUi(ForgotPassword);

        QMetaObject::connectSlotsByName(ForgotPassword);
    } // setupUi

    void retranslateUi(QMainWindow *ForgotPassword)
    {
        ForgotPassword->setWindowTitle(QCoreApplication::translate("ForgotPassword", "MainWindow", nullptr));
        pushButton->setText(QCoreApplication::translate("ForgotPassword", "Forgot PassWord", nullptr));
        Submit->setText(QCoreApplication::translate("ForgotPassword", "Submit", nullptr));
        ForgotPassWordEMail->setPlaceholderText(QCoreApplication::translate("ForgotPassword", "E-Mail / UserName", nullptr));
        GetForgotPassWordEmailOTP->setText(QCoreApplication::translate("ForgotPassword", "Get OTP", nullptr));
        NewPassword->setPlaceholderText(QCoreApplication::translate("ForgotPassword", "Create PassWord", nullptr));
        ConfirmPassword->setPlaceholderText(QCoreApplication::translate("ForgotPassword", "Confirm PassWord", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ForgotPassword: public Ui_ForgotPassword {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORGOTPASSWORD_H
