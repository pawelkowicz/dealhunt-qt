#include "Scheduler.h"
#include "appcore.h"

Scheduler::Scheduler(QObject *parent)
    : QObject(parent)
{
    connect(&timer, &QTimer::timeout, this, &Scheduler::trigger);
}

void Scheduler::setIntervalSeconds(int seconds) {
    timer.setInterval(seconds * 1000);
}

void Scheduler::start() {
    timer.start();
}

void Scheduler::stop() {
    timer.stop();
}

void Scheduler::init()
{
    auto settings = AppCore::instance().settings().data();


    smallTimer = new QTimer(this);
    connect(smallTimer, &QTimer::timeout, this, [this]() {
        AppCore::instance().scrapers().addToQueue(AppCore::instance().settings().data().smallPages);
    });
    smallTimer->start(settings.smallInterval * 60 * 1000);


    mediumTimer = new QTimer(this);
    connect(mediumTimer, &QTimer::timeout, this, [this]() {
        AppCore::instance().scrapers().addToQueue(AppCore::instance().settings().data().mediumPages);
    });
    mediumTimer->start(settings.mediumInterval * 60 * 1000);


    deepTimer = new QTimer(this);
    connect(deepTimer, &QTimer::timeout, this, [this]() {
        AppCore::instance().scrapers().addToQueue(AppCore::instance().settings().data().deepPages);
    });
    deepTimer->start(settings.deepInterval * 60 * 1000);


    checkForOldTimer = new QTimer(this);
    connect(checkForOldTimer, &QTimer::timeout, this, [this]() {
        AppCore::instance().scrapers().addCheckOldToQueue();
    });
    checkForOldTimer->start(2 * 60 * 60 * 1000);

    qDebug() << "Scheduler: Uruchamiam początkowy Medium Scan... (i check dla starych ofert)";


    AppCore::instance().scrapers().addToQueue(settings.mediumPages);

    AppCore::instance().scrapers().addCheckOldToQueue();
}

