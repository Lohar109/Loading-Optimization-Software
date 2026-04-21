/********************************************************************************
** Form generated from reading UI file 'contactus.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONTACTUS_H
#define UI_CONTACTUS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ContactUs
{
public:
    QWidget *centralwidget;
    QLabel *label_2;
    QLabel *label_3;
    QLineEdit *UserMail;
    QLabel *label_4;
    QLineEdit *CompanyMail;
    QLabel *label_5;
    QLineEdit *Subject;
    QPushButton *Send;
    QTextEdit *DiscriptionBox;
    QPushButton *pushButton;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *ContactUs)
    {
        if (ContactUs->objectName().isEmpty())
            ContactUs->setObjectName("ContactUs");
        ContactUs->resize(949, 862);
        centralwidget = new QWidget(ContactUs);
        centralwidget->setObjectName("centralwidget");
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(320, 60, 30, 30));
        QFont font;
        font.setPointSize(14);
        font.setItalic(true);
        font.setUnderline(true);
        label_2->setFont(font);
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(70, 110, 70, 40));
        QFont font1;
        font1.setPointSize(14);
        label_3->setFont(font1);
        UserMail = new QLineEdit(centralwidget);
        UserMail->setObjectName("UserMail");
        UserMail->setGeometry(QRect(140, 120, 360, 30));
        QFont font2;
        font2.setPointSize(15);
        UserMail->setFont(font2);
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(93, 160, 40, 40));
        label_4->setFont(font1);
        CompanyMail = new QLineEdit(centralwidget);
        CompanyMail->setObjectName("CompanyMail");
        CompanyMail->setGeometry(QRect(141, 170, 360, 30));
        CompanyMail->setFont(font2);
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(50, 210, 90, 40));
        label_5->setFont(font1);
        Subject = new QLineEdit(centralwidget);
        Subject->setObjectName("Subject");
        Subject->setGeometry(QRect(140, 220, 690, 30));
        Subject->setFont(font2);
        Send = new QPushButton(centralwidget);
        Send->setObjectName("Send");
        Send->setGeometry(QRect(140, 490, 100, 40));
        QFont font3;
        font3.setPointSize(13);
        Send->setFont(font3);
        Send->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Send->setStyleSheet(QString::fromUtf8("background-color:rgba(25,135,84,0.8);\n"
"color:rgba(248,249,250,1);\n"
""));
        DiscriptionBox = new QTextEdit(centralwidget);
        DiscriptionBox->setObjectName("DiscriptionBox");
        DiscriptionBox->setGeometry(QRect(140, 270, 691, 210));
        DiscriptionBox->setFont(font2);
        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(90, 10, 490, 40));
        QFont font4;
        font4.setPointSize(18);
        pushButton->setFont(font4);
        pushButton->setStyleSheet(QString::fromUtf8("border:none;\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/call-centre-headphones-support-svgrepo-com.svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        pushButton->setIcon(icon);
        pushButton->setIconSize(QSize(35, 40));
        ContactUs->setCentralWidget(centralwidget);
        menubar = new QMenuBar(ContactUs);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 949, 26));
        ContactUs->setMenuBar(menubar);
        statusbar = new QStatusBar(ContactUs);
        statusbar->setObjectName("statusbar");
        ContactUs->setStatusBar(statusbar);

        retranslateUi(ContactUs);

        QMetaObject::connectSlotsByName(ContactUs);
    } // setupUi

    void retranslateUi(QMainWindow *ContactUs)
    {
        ContactUs->setWindowTitle(QCoreApplication::translate("ContactUs", "MainWindow", nullptr));
        label_2->setText(QCoreApplication::translate("ContactUs", "OR", nullptr));
        label_3->setText(QCoreApplication::translate("ContactUs", "From :", nullptr));
        label_4->setText(QCoreApplication::translate("ContactUs", "To :", nullptr));
        CompanyMail->setPlaceholderText(QString());
        label_5->setText(QCoreApplication::translate("ContactUs", "Subject :", nullptr));
        Send->setText(QCoreApplication::translate("ContactUs", "Send", nullptr));
        DiscriptionBox->setPlaceholderText(QCoreApplication::translate("ContactUs", "Tell us what we can help you with...", nullptr));
        pushButton->setText(QCoreApplication::translate("ContactUs", "Helpline Number : 012 2345 6789", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ContactUs: public Ui_ContactUs {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONTACTUS_H
