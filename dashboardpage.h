#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H

#include <QWidget>
#include <QGraphicsDropShadowEffect>
#include <appcore.h>

namespace Ui {
class DashboardPage;
}

class DashboardPage : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardPage(QWidget *parent = nullptr);
    ~DashboardPage();

public slots:
    void displayRecentHotDeals(QVector<Offer> allOffers);
    void updateStats();

    void setUserName(QString user);

signals:
    void requestOfferDetails(QString id);

private:
    Ui::DashboardPage *ui;
    void applyFloatingEffect(QWidget *widget);
};

#endif
