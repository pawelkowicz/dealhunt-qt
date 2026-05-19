#include "scraperpage.h"
#include "OlxScraper.h"
#include "addscraperdialog.h"
#include "qdir.h"
#include "qjsonarray.h"
#include "qjsondocument.h"
#include "qjsonobject.h"
#include "scrapercard.h"
#include "ui_scraperpage.h"
#include "appcore.h"

ScraperPage::ScraperPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ScraperPage)
{
    ui->setupUi(this);

    addScraperDialog = new AddScraperDialog(this);


    connect(&AppCore::instance().scrapers(),&ScrapersManager::scraperAdded,this,&ScraperPage::addScraperCard);

    connect(&AppCore::instance().scrapers(), &ScrapersManager::scraperRemoved,this, &ScraperPage::removeScraperCard);

}

ScraperPage::~ScraperPage()
{
    delete ui;
}

#include <QFile>





































































































void ScraperPage::addScraperCard(Scraper *scraper)
{

    ScraperCard *card = new ScraperCard(scraper, this);
    int totalItems = ui->scrapersLayout->count();



    int spacerIndex = qMax(0, totalItems - 1);

    if (scraper->config.enabled) {
        int insertIndex = 0;
        bool foundDisabled = false;

        for (int i = 0; i < spacerIndex; ++i) {
            QLayoutItem* item = ui->scrapersLayout->itemAt(i);
            ScraperCard* existingCard = qobject_cast<ScraperCard*>(item->widget());


            if (existingCard && !existingCard->scraper()->config.enabled) {
                insertIndex = i;
                foundDisabled = true;
                break;
            }
        }




        if (!foundDisabled) {
            insertIndex = spacerIndex;
        }

        ui->scrapersLayout->insertWidget(insertIndex, card);
    } else {

        ui->scrapersLayout->insertWidget(spacerIndex, card);
    }

    m_scraperCards[scraper] = card;

}

void ScraperPage::removeScraperCard(Scraper *scraper)
{
    if (m_scraperCards.contains(scraper)) {
        QWidget* card = m_scraperCards.take(scraper);
        ui->scrapersLayout->removeWidget(card);
        delete card;
    }
}








































void ScraperPage::on_addScraperButton_clicked()
{

    if(addScraperDialog->exec() == QDialog::Accepted)
    {
        ScraperConfig config =
            addScraperDialog->getConfig();

        qDebug() << config.name;
        qDebug() << config.URL;

        auto &manager =
            AppCore::instance().scrapers();

        manager.addScraper(config);

    }

}


void ScraperPage::on_refreshButton_clicked()
{
    AppCore::instance().scrapers().loadNewScrapers();
}

