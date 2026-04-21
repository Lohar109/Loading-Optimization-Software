#include "mainwindow.h"
#include "login.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Login loginWindow;

    loginWindow.setFixedSize(600, 650);

    loginWindow.setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::CustomizeWindowHint | Qt::WindowCloseButtonHint);

    loginWindow.move(450, 80);

    loginWindow.setWindowTitle("Login");

    loginWindow.show();

    return a.exec();
}
