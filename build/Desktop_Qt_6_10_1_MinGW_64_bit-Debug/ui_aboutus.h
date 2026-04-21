/********************************************************************************
** Form generated from reading UI file 'aboutus.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ABOUTUS_H
#define UI_ABOUTUS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AboutUs
{
public:
    QWidget *centralwidget;
    QTextBrowser *textBrowser;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *AboutUs)
    {
        if (AboutUs->objectName().isEmpty())
            AboutUs->setObjectName("AboutUs");
        AboutUs->resize(1019, 861);
        centralwidget = new QWidget(AboutUs);
        centralwidget->setObjectName("centralwidget");
        textBrowser = new QTextBrowser(centralwidget);
        textBrowser->setObjectName("textBrowser");
        textBrowser->setGeometry(QRect(0, -3, 900, 880));
        AboutUs->setCentralWidget(centralwidget);
        menubar = new QMenuBar(AboutUs);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1019, 26));
        AboutUs->setMenuBar(menubar);
        statusbar = new QStatusBar(AboutUs);
        statusbar->setObjectName("statusbar");
        AboutUs->setStatusBar(statusbar);

        retranslateUi(AboutUs);

        QMetaObject::connectSlotsByName(AboutUs);
    } // setupUi

    void retranslateUi(QMainWindow *AboutUs)
    {
        AboutUs->setWindowTitle(QCoreApplication::translate("AboutUs", "MainWindow", nullptr));
        textBrowser->setHtml(QCoreApplication::translate("AboutUs", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><br /></p>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt;\">Welcome to our application! We are dedicated to providing efficient and user-friendly solutions for logistics, packaging, and transportation management. Our platform empowers businesses by streamlining thei"
                        "r container, truck, and warehouse operations. </span></p>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt; font-weight:700;\">Our Mission</span><span style=\" font-size:10pt;\"> </span></p>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt;\">To revolutionize the way logistics professionals manage and optimize their resources. Our goal is to deliver innovative tools that allow businesses to efficiently utilize their containers, trucks, and warehouses, saving both time and money. </span></p>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt; font-weight:700;\">Why Choose Us?</span><span style=\" font-size:10pt;\"> </span></p>\n"
"<ul style=\"margin-top: 0px; margin-bottom: 0px; margin-left: 0px"
                        "; margin-right: 0px; -qt-list-indent: 1;\">\n"
"<li style=\" font-size:10pt;\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Comprehensive Solutions: From container management to product loading optimization, we offer all the tools you need in one place. </li>\n"
"<li style=\" font-size:10pt;\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">User-Friendly Interface: Navigate through our easy-to-use interface designed for maximum efficiency and simplicity. </li>\n"
"<li style=\" font-size:10pt;\" style=\" margin-top:0px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Customization: Customize your logistics needs with various tools, including product color selection, warehouse management, and more. </li></ul>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent"
                        ":0px;\"><span style=\" font-size:10pt;\">Thank you for choosing our platform. We are committed to providing you with the best experience and support as you streamline your logistics operations. </span></p>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt; font-weight:700;\">Future Goals</span><span style=\" font-size:10pt;\"> </span></p>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt;\">As we look towards the future, our goal is to continuously innovate and improve the way logistics operations are managed. We have several key objectives: </span></p>\n"
"<ol style=\"margin-top: 0px; margin-bottom: 0px; margin-left: 0px; margin-right: 0px; -qt-list-indent: 1;\">\n"
"<li style=\" font-size:10pt;\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text"
                        "-indent:0px;\">Enhance Automation<br />We aim to integrate more automated solutions, from packing algorithms to predictive analytics, to help businesses optimize their processes in real time with minimal human intervention. </li>\n"
"<li style=\" font-size:10pt;\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Expand Integration Capabilities<br />We plan to expand our platform\342\200\231s ability to integrate with a broader range of third-party tools, including inventory management systems, ERP solutions, and shipping services, ensuring seamless connectivity across all business operations. </li>\n"
"<li style=\" font-size:10pt;\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Sustainability Initiatives<br />As part of our commitment to sustainability, we are working on incorporating energy-efficient and eco-friendly solutions into our logistics tools. This will allow bu"
                        "sinesses to minimize their carbon footprint while maintaining operational efficiency. </li>\n"
"<li style=\" font-size:10pt;\" style=\" margin-top:0px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">AI-Powered Insights<br />We are working towards incorporating more advanced artificial intelligence features to offer smarter loading optimizations, better route planning, and insightful predictive analytics that help businesses make data-driven decisions. </li></ol>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt;\">We are excited to continue growing and evolving with our customers, providing them with powerful tools to improve efficiency, reduce costs, and make logistics smarter for the future. </span></p>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt"
                        ";\">\302\240 </span></p>\n"
"<p style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt;\">\302\240 </span></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AboutUs: public Ui_AboutUs {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ABOUTUS_H
