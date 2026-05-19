#ifndef OFFER_H
#define OFFER_H

#include "qdatetime.h"
#include <QString>
#include <QMap>

class Offer
{
public:
    QString id;

    QString title;

    QString url;

    QString detailsPoints;

    double price = 0.0;

    QString priceScore;

    QString description;

    QString descriptionPoints;

    QString location = "Błąd";

    QString sellerName;

    int sellerAccountAgeMonths = 0;

    QString accountPoints;

    QMap<QString, QString> details;

    double score = 0.0;

    QDate date;

    int retryCount= 0;

    bool isFav = false;

    QString scraperName;

    bool isIgnored = false;

    double distance;

    QString distPoints;

    QDateTime adDate;

    QString type;

    QMap<QString, double> priceHistory;

    bool wasKnown = false;

    double previousPrice = 0.0;

    QVector <QString> imageUrls;

};

#endif
