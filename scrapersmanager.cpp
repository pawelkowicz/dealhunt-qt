#include "scrapersmanager.h"
#include "appcore.h"
#include "olxscraper.h"
#include "qdir.h"

ScrapersManager::ScrapersManager(QObject *parent)
    : QObject(parent)
{
    cooldownTimer = new QTimer(this);
    cooldownTimer->setSingleShot(true);
    connect(cooldownTimer, &QTimer::timeout, this, &ScrapersManager::endCooldown);
}

void ScrapersManager::addScraper(const ScraperConfig &config)
{
    Scraper *scraper = createScraper(config);
    if (!scraper) return;

    if (!scraper->config.save()) {
        qDebug() << "Nie udalo sie zapisac configu scrapera:" << scraper->config.name;
    }
}

Scraper* ScrapersManager::createScraper(const ScraperConfig &config)
{
    Scraper *scraper = nullptr;


    scraper = new OlxScraper(config, this);




    if(scraper)
    {
        scrapers.append(scraper);

        connect(scraper, &OlxScraper::offersFound, this, &ScrapersManager::onOffersFound);

        connect(scraper, &OlxScraper::criticalErrorOccurred, this, &ScrapersManager::handleCriticalError);

        emit scraperAdded(scraper);
    }


    return scraper;
}


void ScrapersManager::handleCriticalError() {
    if (isOnCooldown) return;

    qDebug() << "MANAGER: Blokada IP wykryta. Wstrzymuję wszystkie operacje na 15 minut.";

    isOnCooldown = true;


    executionQueue.clear();
    isProcessingQueue = false;


    cooldownTimer->start(10 * 60 * 1000);


    emit globalStatusChanged("Blocked (Cooldown 10m)");
}

void ScrapersManager::endCooldown() {
    isOnCooldown = false;
    qDebug() << "MANAGER: Cooldown zakończony. Można znowu scrapować.";
    emit globalStatusChanged("Idle");
}

void ScrapersManager::removeScraper(Scraper *scraper)
{


    scrapers.removeOne(scraper);

    if (!ScraperConfig::removeSaved(scraper->config.name)) {
        qDebug() << "Nie udalo sie usunac configu scrapera:" << scraper->config.name;
    }

    emit scraperRemoved(scraper);

    delete scraper;
}

void ScrapersManager::updateScraper(Scraper *scraper, ScraperConfig &config)
{
    scraper->setConfig(config);
    scraper->client.changeEndPoint(config.Gsheets);

    if (!scraper->config.save()) {
        qDebug() << "Nie udalo sie zapisac zaktualizowanego configu scrapera:" << scraper->config.name;
    }

    emit scraperUpdated(scraper);
}

void ScrapersManager::saveConfigs()
{
    for (auto* scraper : scrapers) {
        if (!scraper) continue;

        scraper->config.save();
    }
}

QVector<Scraper*> ScrapersManager::getScrapers() const {
    return scrapers;
}

void ScrapersManager::runAll() {






    QVector <Offer> oferty = AppCore::instance().offers().getOffers();

}

void ScrapersManager::chceckAllForOld()
{
    for (auto* scraper : scrapers) {
        if (scraper) {
            scraper->checkForOldOffers();
        }
    }
}

#include <QTimer>




















void ScrapersManager::addToQueue(int pages) {
    if(isOnCooldown){
        qDebug() << "Nie można dodać do kolejki - trwa cooldown.";
        return;
    }

    for (auto* scraper : scrapers) {
        if (scraper && scraper->getConfig().enabled && !scraper->paused) {
            executionQueue.enqueue({
                scraper,
                QueueTaskType::RunPages,
                pages
            });
        }
    }

    if (!isProcessingQueue) {
        processNextInQueue();
    }
}

void ScrapersManager::addCheckOldToQueue()
{
    if(isOnCooldown){
        qDebug() << "Nie można dodać do kolejki - trwa cooldown.";
        return;
    }

    for (auto* scraper : scrapers) {
        if (scraper && scraper->getConfig().enabled && !scraper->paused) {
            executionQueue.enqueue({
                scraper,
                QueueTaskType::CheckOld,
                0
            });
        }
    }

    if (!isProcessingQueue) {
        processNextInQueue();
    }
}






















void ScrapersManager::processNextInQueue() {
    if (executionQueue.isEmpty()) {
        isProcessingQueue = false;
        return;
    }

    isProcessingQueue = true;

    auto task = executionQueue.dequeue();
    Scraper* scraper = task.scraper;

    connect(scraper, &Scraper::statusChanged,
            this, &ScrapersManager::onScraperStatusChanged,
            Qt::UniqueConnection);

    switch (task.type) {

    case QueueTaskType::RunPages:
        scraper->run(task.pages);
        break;

    case QueueTaskType::CheckOld:
        scraper->checkForOldOffers();
        break;
    }
}

void ScrapersManager::onScraperStatusChanged(const QString &status) {
    if (status == "Idle") {

        Scraper* scraper = qobject_cast<Scraper*>(sender());
        if (scraper) {

            disconnect(scraper, &Scraper::statusChanged, this, &ScrapersManager::onScraperStatusChanged);
        }


        QTimer::singleShot(500, this, &ScrapersManager::processNextInQueue);
    }
}








bool ScrapersManager::loadFromJson(const QString &filePath)
{
    ScraperConfig config;
    if (!ScraperConfig::loadFromJson(filePath, config)) {
        qDebug() << "Nie mozna wczytac configu scrapera:" << filePath;
        return false;
    }

    Scraper *scraper = createScraper(config);
    if (!scraper) return false;

    qDebug() << "Zaladowano scraper:" << config.name;
    return true;
}

QVector<Scraper *> ScrapersManager::loadNewScrapers()
{
    QVector<Scraper*> newScrapers;

    QDir dir(ScraperConfig::storageDir());

    if (!dir.exists()) {
        qDebug() << "Folder scrapers nie istnieje";
        return newScrapers;
    }

    QStringList files =
        dir.entryList(QStringList() << "*.json",
                      QDir::Files);

    for (const QString &fileName : files)
    {
        QString fullPath =
            dir.filePath(fileName);


        ScraperConfig config;

        if (!config.loadFromJson(fullPath, config))
            continue;

        if (containsScraper(config.name))
            continue;


        if (loadFromJson(fullPath))
        {
            Scraper *scraper =
                scrapers.last();

            newScrapers.append(scraper);

            qDebug()
                << "Dodano nowy scraper:"
                << scraper->config.name;
        }
    }

    return newScrapers;
}

bool ScrapersManager::containsScraper(const QString &name)
{
    for (Scraper *s : scrapers)
    {
        if (s && s->config.name == name)
            return true;
    }

    return false;
}

void ScrapersManager::onOffersFound(const QVector<Offer> &offers)
{


    emit offersFound(offers);
}

void ScrapersManager::onOffersUpdated(const QVector<Offer> &offers)
{
    emit offersUpdated(offers);
}

QVector<Scraper*> ScrapersManager::loadAllScrapers()
{
    QVector<Scraper*> loadedScrapers;

    QDir dir(ScraperConfig::storageDir());
    if (!dir.exists()) {
        qDebug() << "Folder scrapers nie istnieje";
        return loadedScrapers;
    }

    QStringList files = dir.entryList(QStringList() << "*.json", QDir::Files);

    for (const QString &fileName : files) {
        QString fullPath = dir.filePath(fileName);

        if (loadFromJson(fullPath)) {
            Scraper* scraper = scrapers.last();
            loadedScrapers.append(scraper);
        }
    }

    return loadedScrapers;
}

