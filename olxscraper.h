#ifndef OLXSCRAPER_H
#define OLXSCRAPER_H

#include "Scraper.h"
#include "qnetworkaccessmanager.h"

class OlxScraper : public Scraper
{
    Q_OBJECT

public:

    explicit OlxScraper(const ScraperConfig &config,QObject *parent = nullptr);

    int pageToCheck = 3;

public slots:

    void run(int pages) override;

protected:
    QNetworkAccessManager *manager;

    QVector<Offer> scrape(int pages) override;



    double median(QVector<double> prices);

    QVector<double> pricesToMed;

    void parseDetails(Offer &offer,const QString &detailHtml);

    void sendToDiscord(const Offer &offer);

    double getDistanceInKm(double lat1, double lon1, double lat2, double lon2);

    QDateTime parsePolishDate(QString rawDate);



    bool isOfferInactive(const QString &url);

    void checkForOldOffers() override;

};

#endif
