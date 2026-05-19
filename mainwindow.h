#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "loginpage.h"
#include "dashboardpage.h"
#include "scraperpage.h"
#include "addscraperdialog.h"
#include "offerspage.h"
#include "settingspage.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    LoginPage *loginPage;
    DashboardPage *dashboardPage;
    ScraperPage *scraperPage;
    AddScraperDialog *addScraperDialog;
    OffersPage *offersPage;
    SettingsPage *settingsPage;

private slots:
    void onLoginSuccess(QString user);


    void on_btnScrapers_clicked();
    void on_btnDashboard_clicked();
    void on_btnOffers_clicked();
    void on_btnSettings_clicked();
    void on_btnLogout_clicked();

signals:
    void sendUserName(QString user);
};
#endif
