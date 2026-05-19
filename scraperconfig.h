#ifndef SCRAPERCONFIG_H
#define SCRAPERCONFIG_H

#include <QString>
#include <QVector>
#include <QMap>
#include <QHash>
#include <QJsonObject>
#include "structs.h"


class ScraperConfig
{
public:
    ScraperConfig();

    QString name;
    QString URL;
    QString Discordwebhook;
    QString Gsheets;
    int minPointsToNotifications;
    QVector<QString> negativeKeywords;
    QVector<QString> positiveKeywords;
    bool enabled;

    int priceMaxPoints;


    bool usePrice;

    QVector <PricePoints> price;



    QVector <Detail> details;

    QMap<int, int> accountScore;

    QHash<QString, int> negativeDesc;
    QHash<QString, int> positiveDesc;

    int locZeroPenalty;
    double locPenalty;

    QJsonObject toJson() const;

    bool saveToJson(const QString &filePath) const;
    bool save() const;

    static ScraperConfig fromJson(const QJsonObject &obj);
    static bool loadFromJson(const QString &filePath, ScraperConfig &config);
    static QString storageDir();
    static QString filePathForName(const QString &name);
    static bool removeSaved(const QString &name);
};

#endif
