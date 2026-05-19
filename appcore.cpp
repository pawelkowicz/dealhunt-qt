#include "AppCore.h"
#include "qregularexpression.h"
#include "qdir.h"
#include "qpoint.h"
#include <QCoreApplication>

AppCore& AppCore::instance() {
    static AppCore instance;
    return instance;
}

ScrapersManager& AppCore::scrapers() {
    return manager;
}

Scheduler& AppCore::scheduler() {
    return schedulerObj;
}

OffersManager &AppCore::offers()
{
    return offersManager;
}

SettingsManager &AppCore::settings()
{
    return settingsManager;
}

QMap<QString, QPointF> AppCore::getCities()
{
    return cities;
}

AppCore::AppCore(QObject *parent)
    : QObject(parent)
{
    connect(
        &manager,
        &ScrapersManager::offersFound,
        &offersManager,
        &OffersManager::addOffers
        );




    QFile file(QCoreApplication::applicationDirPath() + "/miastapos.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.isEmpty()) continue;


            QStringList parts = line.split(QRegularExpression("\\s+"));

            if (parts.size() >= 3) {
                QString key = parts[0].toLower();
                double lat = parts[1].toDouble();
                double lon = parts[2].toDouble();
                cities.insert(key, QPointF(lat, lon));
            }
        }
        file.close();
        qDebug() << "Załadowano miast:" << cities.size();
    }
}
