#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

#include "settingsmanager.h"
#include <QSettings>

SettingsManager::SettingsManager()
{
    load();
}

Settings& SettingsManager::data()
{
    return settings;
}

void SettingsManager::load()
{

    QSettings s("ŁowiczCoding", "DealHunt");

    settings.smallInterval  = s.value("smallInterval", 3).toInt();
    settings.smallPages     = s.value("smallPages", 2).toInt();

    settings.mediumInterval = s.value("mediumInterval", 10).toInt();
    settings.mediumPages    = s.value("mediumPages", 5).toInt();

    settings.deepInterval   = s.value("deepInterval", 30).toInt();
    settings.deepPages      = s.value("deepPages", 15).toInt();

    settings.maxParallel    = s.value("maxParallel", 5).toInt();

    settings.discordEnabled = s.value("discordEnabled", true).toBool();
    settings.soundEnabled   = s.value("soundEnabled", true).toBool();

    settings.location = s.value("location", "warszawa-mazowieckie").toString();


}

void SettingsManager::save()
{
    QSettings s("ŁowiczCoding", "DealHunt");

    s.setValue("smallInterval",  settings.smallInterval);
    s.setValue("smallPages",     settings.smallPages);

    s.setValue("mediumInterval", settings.mediumInterval);
    s.setValue("mediumPages",    settings.mediumPages);

    s.setValue("deepInterval",   settings.deepInterval);
    s.setValue("deepPages",      settings.deepPages);

    s.setValue("maxParallel",    settings.maxParallel);

    s.setValue("discordEnabled", settings.discordEnabled);
    s.setValue("soundEnabled",   settings.soundEnabled);

    s.setValue("location", settings.location);


    s.sync();
}
