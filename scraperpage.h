#ifndef SCRAPERPAGE_H
#define SCRAPERPAGE_H

#include <QWidget>
#include "addscraperdialog.h"
#include "scraper.h"

namespace Ui {
class ScraperPage;
}

class ScraperPage : public QWidget
{
    Q_OBJECT

public:
    explicit ScraperPage(QWidget *parent = nullptr);
    ~ScraperPage();

    AddScraperDialog *addScraperDialog;




























public slots:
    void addScraperCard(Scraper *scraper);

    void removeScraperCard(Scraper* scraper);

private slots:
    void on_addScraperButton_clicked();



    void on_refreshButton_clicked();

private:
    Ui::ScraperPage *ui;

    QMap<Scraper*, QWidget*> m_scraperCards;
};

#endif
