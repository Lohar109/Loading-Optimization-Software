#ifndef FORGOTPASSWORD_H
#define FORGOTPASSWORD_H

#include <QMainWindow>

namespace Ui {
class ForgotPassword;
}

class ForgotPassword : public QMainWindow
{
    Q_OBJECT

public:

    explicit ForgotPassword(QWidget *parent = nullptr);

    QString generateOTP();

    ~ForgotPassword();

private slots:

    void on_GetForgotPassWordEmailOTP_clicked();

    void on_Submit_clicked();

private:
    Ui::ForgotPassword *ui;

    void sendOTPEmail(const QString &email, const QString &otp);

     QString generatedOTP;

    QString resolvedEmail;

};

#endif // FORGOTPASSWORD_H
