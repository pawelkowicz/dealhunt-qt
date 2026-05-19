#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>
#include "database.h"
#include <QLabel>
#include <QPropertyAnimation>

namespace Ui {
class loginpage;
}

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);
    ~LoginPage();

private slots:
    void on_loginButton_clicked();



private:
    Ui::loginpage *ui;
    Database *db;

    QLabel *loginStatusLabel;
    void showLoginAnimation();

    void resizeEvent(QResizeEvent *event);
    QGraphicsEffect *opacityEffect;

signals:
    void loginSuccessful(QString user);
};

#endif
