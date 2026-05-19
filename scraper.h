#ifndef SCRAPER_H
#define SCRAPER_H

#include <QObject>
#include <QVector>
#include <QDateTime>

#include "Offer.h"
#include "ScraperConfig.h"
#include "googlesheetsclient.h"

class Scraper : public QObject
{
    Q_OBJECT

public:

    explicit Scraper(const ScraperConfig &config,QObject *parent = nullptr);

    virtual ~Scraper();

    QString getName() const;

    QString getUrl() const;

    QString getStatus() const;

    void setConfig(const ScraperConfig &c);

    ScraperConfig getConfig();

    QDateTime getLastRun() const;
    ScraperConfig config;

    void saveLastRun();
    void loadLastRun();

    void setAbort(bool state);

    bool paused = false;

    void deleteOffers();

    GoogleSheetsClient client;


public slots:

    virtual void run(int pages) = 0;

    virtual void stop();

    virtual void checkForOldOffers() = 0;

signals:

    void statusChanged(QString status);

    void lastRunChanged(QString time);

    void offersFound(QVector<Offer> offers);

    void criticalErrorOccurred();

    void offersUpdated(QVector<Offer> offers);

protected:

    virtual QVector<Offer> scrape(int pages) = 0;




protected:

    int runCounter = 0;

    QString status = "Idle";

    QDateTime lastRun;

    bool running = false;

    bool abortRequested = false;



};

#endif
