#ifndef OFFERSPAGE_H
#define OFFERSPAGE_H

#include "Offer.h"
#include "qcheckbox.h"
#include "qtablewidget.h"
#include <QWidget>

namespace Ui {
class OffersPage;
}

class OffersPage : public QWidget
{
    Q_OBJECT

public:
    explicit OffersPage(QWidget *parent = nullptr);
    ~OffersPage();

    void addOfferToTable(const Offer& offer);

    bool eventFilter(QObject *obj, QEvent *event);

private slots:
    void on_dealsTable_itemClicked(QTableWidgetItem *item);


    void on_openLinkBtn_clicked();

    void on_refreshBtn_clicked();

    void on_ignore_clicked();







public slots:
    void addOffers(QVector<Offer> offers);

    void clearOffers();

    void setSearchTerm(const QString &id);

private:
    Ui::OffersPage *ui;

    void filterTable(const QString &text);

    QMap<QString, QCheckBox*> scraperBoxes;

    void addScraperFilter(const QString &scraperName);
    void refreshScraperFilters();

    void adjustScrollAreaHeight();

};

#endif
