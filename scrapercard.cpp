#include "scrapercard.h"
#include "qmessagebox.h"
#include "scraper.h"
#include "ui_scrapercard.h"
#include "addscraperdialog.h"
#include "scraper.h"
#include "appcore.h"

ScraperCard::ScraperCard(Scraper *scraper, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::scraperCard)
{
    ui->setupUi(this);

    setAttribute(Qt::WA_StyledBackground);

    ui->nameLabel->setText(
        scraper->getName()
        );

    connect(scraper,&Scraper::statusChanged,this,&ScraperCard::updateStatus);

    connect(scraper,&Scraper::lastRunChanged,this,&ScraperCard::setLastRun);

    connect(&AppCore::instance().scrapers(), &ScrapersManager::globalStatusChanged, this, &ScraperCard::setStatus);



    scraperP = scraper;

    scraper->loadLastRun();

    setStatus(scraper->getStatus());
}

ScraperCard::~ScraperCard()
{
    delete ui;
}

void ScraperCard::setName(QString n)
{
    ui->nameLabel->setText(n);
    name = n;
}

void ScraperCard::setUrl(QString u)
{
    ui->urlLabel->setText(u);
    url = u;
}

void ScraperCard::setStatus(QString s)
{
    if (this->status == "Disabled") {
        return;
    }

    ui->statusLabel->setText(s);
    status = s;


    bool isBlocked = (s == "Disabled" || s.contains("Blocked") || s.contains("Cooldown"));

    if(isBlocked) {
        ui->runButton->setEnabled(false);
        ui->statusLabel->setStyleSheet("color: #FF0000; font-weight: bold;");
    } else {

        ui->runButton->setEnabled(true);
        ui->statusLabel->setStyleSheet("");
    }
}

void ScraperCard::setLastRun(QString l)
{
    ui->lastRunLabel->setText(l);
    lastrun = l;

}

Scraper *ScraperCard::scraper()
{
    return scraperP;
}

void ScraperCard::updateStatus(QString status)
{
    QString currentLabel = ui->statusLabel->text();

    if (status == "Running") {
        ui->deleteButton->setEnabled(false);
        ui->editButton->setEnabled(false);
        ui->runButton->setText("Stop");
        ui->runButton->setStyleSheet("background-color: #f44336; color: white;");
        ui->statusLabel->setText(status);
        ui->runButton->setEnabled(true);
    }
    else if (status == "Idle") {





        bool shouldBeDisabled = (currentLabel == "Disabled" || currentLabel.contains("Blocked"));

        if (shouldBeDisabled) {
            ui->runButton->setEnabled(false);
            ui->deleteButton->setEnabled(true);
            ui->editButton->setEnabled(true);
        } else {
            ui->deleteButton->setEnabled(true);
            ui->editButton->setEnabled(true);
            ui->runButton->setEnabled(true);
            ui->runButton->setText("Run");
            ui->runButton->setStyleSheet("");
            ui->statusLabel->setText(status);
        }

        bool shouldBeBlocked = currentLabel.contains("Blocked");

        if(!shouldBeBlocked){
            ui->statusLabel->setText(status);
        }
    }
}

void ScraperCard::on_runButton_clicked()
{

    if (ui->runButton->text() == "Run") {
        scraperP->run(3);
    } else {

        ui->runButton->setEnabled(false);
        ui->runButton->setText("Zatrzymywanie...");

        scraperP->stop();
    }
}


void ScraperCard::on_editButton_clicked()
{
    scraperP->paused = true;


    AddScraperDialog dialog(scraperP->getConfig(),this);


    if(dialog.exec() == QDialog::Accepted)
    {
        ScraperConfig config = dialog.getConfig();



        AppCore::instance()
            .scrapers()
            .updateScraper(scraperP, config);

        if(config.enabled){
            ui->statusLabel->setText("Idle");
            status = "Idle";
            ui->runButton->setEnabled(true);
        } else{
            ui->statusLabel->setText("Disabled");
            status = "Disabled";
            ui->runButton->setEnabled(false);
        }

        dialog.clearAll();


    }

    scraperP->paused = false;

}


void ScraperCard::on_deleteButton_clicked()
{
    QMessageBox::StandardButton reply =
        QMessageBox::question(
            this,
            "Usuwanie scrapera",
            "Czy na pewno chcesz usunąć tego scrapera?\n\n"
            "Wraz z usunięciem scrapera zostaną usunięte znalezione przez niego oferty.",
            QMessageBox::Yes | QMessageBox::No
            );

    if (reply != QMessageBox::Yes)
        return;

    scraperP->deleteOffers();

    AppCore::instance()
        .scrapers()
        .removeScraper(scraperP);

}


void ScraperCard::on_deleteOffersButton_clicked()
{
    scraperP->deleteOffers();
}

