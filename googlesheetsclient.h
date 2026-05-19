#ifndef GOOGLESHEETSCLIENT_H
#define GOOGLESHEETSCLIENT_H

#include <QString>
#include <QNetworkAccessManager>
#include <QUrl>
#include <offer.h>

class GoogleSheetsClient : public QObject {
public:
    GoogleSheetsClient(const QString& url);

    void sendOffer(const Offer& offer);

    void deleteOffer(const QString& id);

    void changeEndPoint(QUrl e);

private:
    QNetworkAccessManager* manager;
    QUrl endpoint;
};

#endif
