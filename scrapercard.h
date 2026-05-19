#ifndef SCRAPERCARD_H
#define SCRAPERCARD_H

#include "scraper.h"
#include <QWidget>

namespace Ui {
class scraperCard;
}

class ScraperCard : public QWidget
{
    Q_OBJECT

public:
    explicit ScraperCard(Scraper *scraper, QWidget* parent = nullptr);
    ~ScraperCard();

    void setName(QString n);
    void setUrl(QString u);
    void setStatus(QString s);
    void setLastRun(QString l);

    Scraper *scraper();

private:
    Ui::scraperCard *ui;

    QString name;
    QString url;
    QString status;
    QString lastrun;

    Scraper *scraperP;

public slots:
    void updateStatus(QString status);
private slots:
    void on_runButton_clicked();
    void on_editButton_clicked();
    void on_deleteButton_clicked();
    void on_deleteOffersButton_clicked();
};

#endif
