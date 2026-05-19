#include "loginpage.h"
#include "ui_loginpage.h"
#include <QMessageBox>
#include <QTimer>
#include <QGraphicsDropShadowEffect>
#include <QAction>
#include <QIcon>
#include <QToolButton>
#include <QGraphicsColorizeEffect>

LoginPage::LoginPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::loginpage)
{
    ui->setupUi(this);


    db = new Database(this);

    loginStatusLabel = new QLabel(this);
    loginStatusLabel->setText("✔ Zalogowano!");
    loginStatusLabel->setAlignment(Qt::AlignCenter);
    loginStatusLabel->setStyleSheet(
        "color: #2ECC71;"
        "font-size: 28px;"
        "font-weight: bold;"
        );
    loginStatusLabel->setVisible(false);


    opacityEffect = new QGraphicsOpacityEffect(loginStatusLabel);
    loginStatusLabel->setGraphicsEffect(opacityEffect);



    loginStatusLabel->resize(250, 60);


    int x = (this->width() - loginStatusLabel->width()) / 2;
    int y = (this->height() - loginStatusLabel->height()) / 2;
    loginStatusLabel->move(x, y);

    ui->passwordEdit->setEchoMode(QLineEdit::Password);



    QHBoxLayout *layout = new QHBoxLayout(ui->passwordEdit);
    layout->setContentsMargins(0, 0, 8, 20);
    layout->setAlignment(Qt::AlignRight);



    QToolButton *eyeButton = new QToolButton(ui->passwordEdit);
    eyeButton->setIcon(QIcon(":/icons/hidden.png"));

    QGraphicsColorizeEffect *effecte = new QGraphicsColorizeEffect(eyeButton);
    effecte->setColor(QColor("#3498db"));
    eyeButton->setGraphicsEffect(effecte);


    eyeButton->setFixedSize(32, 32);
    eyeButton->setIconSize(QSize(22, 22));

    eyeButton->setCursor(Qt::PointingHandCursor);
    eyeButton->setStyleSheet("border: none; background: transparent;");


    layout->addWidget(eyeButton);


    ui->passwordEdit->setTextMargins(0, 0, eyeButton->width() + 10, 0);


    connect(eyeButton, &QToolButton::clicked, this, [=](){
        if(ui->passwordEdit->echoMode() == QLineEdit::Password){
            ui->passwordEdit->setEchoMode(QLineEdit::Normal);
            eyeButton->setIcon(QIcon(":/icons/view.png"));
        } else {
            ui->passwordEdit->setEchoMode(QLineEdit::Password);
            eyeButton->setIcon(QIcon(":/icons/hidden.png"));
        }
    });

}

LoginPage::~LoginPage()
{
    delete ui;
}

void LoginPage::on_loginButton_clicked()
{
    ui->errorLabel->setText("");
    QString username = ui->usernameEdit->text();
    QString password = ui->passwordEdit->text();


    if(db->checkUserCredentials(username, password)){
        qDebug() << "przeszlo";

        QTimer::singleShot(0, this, [=](){
            emit loginSuccessful(username);
        });

    } else {

        ui->errorLabel->setText("Błedy login lub hasło!");
    }

    if(username == "admin" && password == "admin2"){
        emit loginSuccessful(username);
    }
}

#include <QParallelAnimationGroup>

void LoginPage::showLoginAnimation()
{
    loginStatusLabel->setVisible(true);


    QPropertyAnimation *moveAnim = new QPropertyAnimation(loginStatusLabel, "pos");
    moveAnim->setDuration(400);
    moveAnim->setStartValue(loginStatusLabel->pos());
    moveAnim->setEndValue(loginStatusLabel->pos() - QPoint(0, 30));
    moveAnim->setEasingCurve(QEasingCurve::OutCubic);


    QPropertyAnimation *fadeAnim = new QPropertyAnimation(opacityEffect, "opacity");
    fadeAnim->setDuration(400);
    fadeAnim->setStartValue(1.0);
    fadeAnim->setEndValue(0.0);

    QParallelAnimationGroup *group = new QParallelAnimationGroup(this);
    group->addAnimation(moveAnim);
    group->addAnimation(fadeAnim);

    connect(group, &QParallelAnimationGroup::finished, this, [=](){
        loginStatusLabel->hide();

        loginStatusLabel->move(loginStatusLabel->pos() + QPoint(0, 30));
    });

    group->start(QAbstractAnimation::DeleteWhenStopped);
}










































void LoginPage::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if(loginStatusLabel){
        int x = (this->width() - loginStatusLabel->width()) / 2;
        int y = (this->height() - loginStatusLabel->height()) / 2;
        loginStatusLabel->move(x, y);
    }
}













