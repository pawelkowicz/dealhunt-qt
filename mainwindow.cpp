#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>

QIcon recolorIcon(QString path, QColor color)
{
    QPixmap pixmap(path);
    QPixmap coloredPixmap(pixmap.size());
    coloredPixmap.fill(Qt::transparent);

    QPainter painter(&coloredPixmap);
    painter.setCompositionMode(QPainter::CompositionMode_Source);
    painter.drawPixmap(0,0,pixmap);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(coloredPixmap.rect(), color);
    painter.end();

    return QIcon(coloredPixmap);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    loginPage = new LoginPage(this);
    dashboardPage = new DashboardPage(this);
    scraperPage = new ScraperPage(this);
    offersPage = new OffersPage(this);
    settingsPage = new SettingsPage(this);





    ui->stackedWidget->addWidget(loginPage);
    ui->stackedWidget->addWidget(dashboardPage);
    ui->stackedWidget->addWidget(scraperPage);
    ui->stackedWidget->addWidget(offersPage);
    ui->stackedWidget->addWidget(settingsPage);


    ui->sidebar->hide();





    ui->stackedWidget->setCurrentWidget(loginPage);

    ui->stackedWidget->setStyleSheet(
        "QStackedWidget { background: qlineargradient(x1:0,y1:0,x2:0,y2:1, stop:0 #1B1B2F, stop:1 #2E2E4D); }"
        );

    setWindowTitle("DealHunt");

    connect(loginPage, &LoginPage::loginSuccessful,
            this, &MainWindow::onLoginSuccess);

    connect(this, &MainWindow::sendUserName,
            dashboardPage, &DashboardPage::setUserName);

    ui->horizontalLayout->setSpacing(0);

    QColor iconColor("#D0D0E8");

    ui->btnDashboard->setIcon(recolorIcon(":/icons/home.png", iconColor));
    ui->btnOffers->setIcon(recolorIcon(":/icons/offers.png", iconColor));
    ui->btnScrapers->setIcon(recolorIcon(":/icons/scrapers.png", iconColor));
    ui->btnSettings->setIcon(recolorIcon(":/icons/settings.png", iconColor));
    ui->btnLogout->setIcon(recolorIcon(":/icons/logout.png", "#FF6B6B"));


    connect(dashboardPage, &DashboardPage::requestOfferDetails, this, [this](QString id) {

        ui->stackedWidget->setCurrentWidget(offersPage);


        offersPage->setSearchTerm(id);
    });


}

void MainWindow::onLoginSuccess(QString user)
{
    ui->stackedWidget->setCurrentWidget(dashboardPage);
    ui->sidebar->show();

    ui->btnDashboard->setCheckable(true);
    ui->btnDashboard->setChecked(true);

    sendUserName(user);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnScrapers_clicked()
{
    ui->stackedWidget->setCurrentWidget(scraperPage);
    ui->btnScrapers->setCheckable(1);
    ui->btnScrapers->setChecked(1);
    ui->btnDashboard->setChecked(0);
    ui->btnOffers->setChecked(0);
    ui->btnSettings->setChecked(0);

}


void MainWindow::on_btnDashboard_clicked()
{
    ui->stackedWidget->setCurrentWidget(dashboardPage);
    ui->btnDashboard->setChecked(1);
    ui->btnScrapers->setChecked(0);
    ui->btnOffers->setChecked(0);
    ui->btnSettings->setChecked(0);
}


void MainWindow::on_btnOffers_clicked()
{
    ui->stackedWidget->setCurrentWidget(offersPage);
    ui->btnOffers->setCheckable(1);
    ui->btnOffers->setChecked(1);
    ui->btnScrapers->setChecked(0);
    ui->btnDashboard->setChecked(0);
    ui->btnSettings->setChecked(0);
}


void MainWindow::on_btnSettings_clicked()
{
    ui->stackedWidget->setCurrentWidget(settingsPage);
    ui->btnSettings->setCheckable(1);
    ui->btnSettings->setChecked(1);
    ui->btnScrapers->setChecked(0);
    ui->btnDashboard->setChecked(0);
    ui->btnOffers->setChecked(0);
}

void MainWindow::on_btnLogout_clicked()
{
    ui->stackedWidget->setCurrentWidget(loginPage);
    ui->sidebar->hide();

    ui->btnDashboard->setChecked(0);
    ui->btnScrapers->setChecked(0);
    ui->btnOffers->setChecked(0);
    ui->btnSettings->setChecked(0);
}

