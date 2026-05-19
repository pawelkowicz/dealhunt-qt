#ifndef APPCORE_H
#define APPCORE_H

#include <QObject>
#include <QPointF>
#include <QMap>

#include "ScrapersManager.h"
#include "Scheduler.h"
#include "offersmanager.h"
#include "settingsmanager.h"

#include <googlesheetsclient.h>

class AppCore : public QObject
{
    Q_OBJECT

public:

    static AppCore& instance();

    ScrapersManager& scrapers();

    Scheduler& scheduler();

    OffersManager& offers();

    SettingsManager& settings();



    QMap<QString, QPointF> getCities();

private:

    explicit AppCore(
        QObject *parent = nullptr
        );

    ScrapersManager manager;

    Scheduler schedulerObj;

    OffersManager offersManager;

    SettingsManager settingsManager;

    QMap<QString, QPointF> cities;

};

#endif
