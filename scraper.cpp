#include "Scraper.h"
#include "QTimer"
#include "qsettings.h"
#include "appcore.h"

Scraper::Scraper(const ScraperConfig &cfg, QObject *parent)
    : QObject(parent), config(cfg), running(false), client(config.Gsheets)
{


    if(config.enabled){
        status = "Idle";

    } else{
        status = "Disabled";
    }


}

Scraper::~Scraper()
{
}

QString Scraper::getName() const {
    return config.name;
}

QString Scraper::getUrl() const {
    return config.URL;
}

QString Scraper::getStatus() const {
    return status;
}

void Scraper::setConfig(const ScraperConfig &c)
{
    config = c;
}

ScraperConfig Scraper::getConfig()
{
    return config;
}

QDateTime Scraper::getLastRun() const {
    return lastRun;
}

void Scraper::saveLastRun()
{
    QSettings settings("ŁowiczCoding", "DealHunt");

    QString timeStr = QDateTime::currentDateTime().toString(Qt::ISODate);
    settings.setValue("LastRun/" + config.name, timeStr);
     qDebug() << config.name;

    lastRun = QDateTime::currentDateTime();

    QLocale polski(QLocale::Polish, QLocale::Poland);

    QString displayDate;
    if (lastRun.isValid()) {

        displayDate = polski.toString(lastRun, "d MMMM yyyy, HH:mm");
    } else {
        displayDate = "Nigdy";
    }


    emit lastRunChanged(displayDate);
}

void Scraper::loadLastRun() {
    QSettings settings("ŁowiczCoding", "DealHunt");
    QString savedTime = settings.value("LastRun/" + config.name).toString();

    if (!savedTime.isEmpty()) {
        lastRun = QDateTime::fromString(savedTime, Qt::ISODate);
    }


    QLocale polski(QLocale::Polish, QLocale::Poland);

    QString displayDate;
    if (lastRun.isValid()) {

        displayDate = polski.toString(lastRun, "d MMMM yyyy, HH:mm");
    } else {
        displayDate = "Nigdy";
    }

    emit lastRunChanged(displayDate);
}

void Scraper::setAbort(bool state)
{
    abortRequested = state;
}

void Scraper::deleteOffers()
{
    QVector <Offer> offers = AppCore::instance().offers().getOffers();

    QVector<Offer> toRemove;

    for (const auto &o : offers)
    {
        if (o.scraperName == config.name)
        {
            toRemove.push_back(o);
        }
    }

    if (!toRemove.isEmpty())
    {
        AppCore::instance().offers().removeOffers(toRemove);
    }

}



void Scraper::stop() {
    running = false;
    abortRequested = true;
}
