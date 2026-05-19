#ifndef SCRAPERSMANAGER_H
#define SCRAPERSMANAGER_H

#include <QObject>
#include <QVector>

#include "Scraper.h"
#include "ScraperConfig.h"
#include "qtimer.h"
#include <QQueue>

class ScrapersManager : public QObject
{
    Q_OBJECT

public:

    explicit ScrapersManager(QObject *parent = nullptr);

    void addScraper(const ScraperConfig &config);

    void removeScraper(Scraper *scraper);

    void updateScraper(Scraper *scraper, ScraperConfig &config);

    QVector<Scraper*> getScrapers() const;

    void saveConfigs();


    QVector<Scraper*> loadAllScrapers();
    bool loadFromJson(const QString &filePath);


    QVector<Scraper*> loadNewScrapers();



    bool containsScraper(const QString &name);

public slots:
    void onOffersFound(const QVector<Offer>& offers);
    void onOffersUpdated(const QVector<Offer>& offers);

    void runAll();
    void chceckAllForOld();

    void handleCriticalError();

signals:

    void scraperAdded(Scraper *scraper);

    void scraperRemoved(Scraper *scraper);

    void scraperUpdated(Scraper *scraper);

    void offersFound(QVector<Offer> offers);

    void globalStatusChanged(QString status);

    void offersUpdated(QVector<Offer> offers);

private:

    enum class QueueTaskType {
        RunPages,
        CheckOld
    };

    struct QueueTask {
        Scraper* scraper;
        QueueTaskType type;
        int pages = 0;
    };

    QVector<Scraper*> scrapers;

    bool isOnCooldown = false;
    QTimer* cooldownTimer;


    QQueue<QueueTask> executionQueue;
    bool isProcessingQueue = false;
    Scraper* createScraper(const ScraperConfig &config);
    void processNextInQueue();

public slots:
    void addToQueue(int pages);

    void addCheckOldToQueue();

private slots:
    void onScraperStatusChanged(const QString &status);
    void endCooldown();


};

#endif
