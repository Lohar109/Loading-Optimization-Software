#ifndef LOGIN_H
#define LOGIN_H

#include <QMainWindow>
#include "register.h"


namespace Ui {
class Login;
}

class Login : public QMainWindow
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

private slots:
    void on_ForgotButton_clicked();

    void on_RegisterButton_clicked();

    void on_Submit_clicked();

private:
    Ui::Login *ui;

    Register *registerWindow = nullptr;

};

#endif // LOGIN_H
