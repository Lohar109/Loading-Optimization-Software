/********************************************************************************
** Form generated from reading UI file 'profile.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PROFILE_H
#define UI_PROFILE_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Profile
{
public:
    QWidget *centralwidget;
    QWidget *widget;
    QFrame *frame;
    QPushButton *pushButton;
    QLineEdit *Name;
    QComboBox *Gender;
    QLineEdit *DateOFBirth;
    QTextEdit *Address;
    QLineEdit *City;
    QPushButton *SaveProfile;
    QPushButton *EditProfile;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Profile)
    {
        if (Profile->objectName().isEmpty())
            Profile->setObjectName("Profile");
        Profile->resize(1058, 876);
        centralwidget = new QWidget(Profile);
        centralwidget->setObjectName("centralwidget");
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setGeometry(QRect(0, 0, 1010, 831));
        widget->setStyleSheet(QString::fromUtf8("background-color: #87CEEB;"));
        frame = new QFrame(widget);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(170, 50, 520, 530));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        pushButton = new QPushButton(frame);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(160, 10, 190, 70));
        QFont font;
        font.setPointSize(30);
        pushButton->setFont(font);
        pushButton->setStyleSheet(QString::fromUtf8("border:none;\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icons/user-person-profile-check-svgrepo-com.svg"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        pushButton->setIcon(icon);
        pushButton->setIconSize(QSize(50, 50));
        Name = new QLineEdit(frame);
        Name->setObjectName("Name");
        Name->setGeometry(QRect(80, 100, 350, 30));
        Gender = new QComboBox(frame);
        Gender->addItem(QString());
        Gender->addItem(QString());
        Gender->addItem(QString());
        Gender->addItem(QString());
        Gender->setObjectName("Gender");
        Gender->setGeometry(QRect(80, 210, 120, 30));
        DateOFBirth = new QLineEdit(frame);
        DateOFBirth->setObjectName("DateOFBirth");
        DateOFBirth->setGeometry(QRect(80, 160, 210, 30));
        Address = new QTextEdit(frame);
        Address->setObjectName("Address");
        Address->setGeometry(QRect(80, 330, 351, 91));
        City = new QLineEdit(frame);
        City->setObjectName("City");
        City->setGeometry(QRect(80, 270, 350, 30));
        SaveProfile = new QPushButton(frame);
        SaveProfile->setObjectName("SaveProfile");
        SaveProfile->setGeometry(QRect(330, 440, 90, 40));
        QFont font1;
        font1.setPointSize(14);
        SaveProfile->setFont(font1);
        SaveProfile->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        EditProfile = new QPushButton(frame);
        EditProfile->setObjectName("EditProfile");
        EditProfile->setGeometry(QRect(230, 440, 90, 40));
        EditProfile->setFont(font1);
        EditProfile->setCursor(QCursor(Qt::CursorShape::PointingHandCursor));
        Profile->setCentralWidget(centralwidget);
        menubar = new QMenuBar(Profile);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1058, 26));
        Profile->setMenuBar(menubar);
        statusbar = new QStatusBar(Profile);
        statusbar->setObjectName("statusbar");
        Profile->setStatusBar(statusbar);

        retranslateUi(Profile);

        QMetaObject::connectSlotsByName(Profile);
    } // setupUi

    void retranslateUi(QMainWindow *Profile)
    {
        Profile->setWindowTitle(QCoreApplication::translate("Profile", "MainWindow", nullptr));
        pushButton->setText(QCoreApplication::translate("Profile", "Profile", nullptr));
        Name->setText(QString());
        Name->setPlaceholderText(QCoreApplication::translate("Profile", " Full Name", nullptr));
        Gender->setItemText(0, QCoreApplication::translate("Profile", "  Gender", nullptr));
        Gender->setItemText(1, QCoreApplication::translate("Profile", "  Male", nullptr));
        Gender->setItemText(2, QCoreApplication::translate("Profile", "  Female", nullptr));
        Gender->setItemText(3, QCoreApplication::translate("Profile", "  Trans", nullptr));

        DateOFBirth->setPlaceholderText(QCoreApplication::translate("Profile", "  DD / MM / YYYY", nullptr));
        Address->setPlaceholderText(QCoreApplication::translate("Profile", " Address", nullptr));
        City->setPlaceholderText(QCoreApplication::translate("Profile", " City", nullptr));
        SaveProfile->setText(QCoreApplication::translate("Profile", "Save", nullptr));
        EditProfile->setText(QCoreApplication::translate("Profile", "Edit", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Profile: public Ui_Profile {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PROFILE_H
