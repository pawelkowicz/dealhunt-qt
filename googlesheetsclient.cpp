#include "googlesheetsclient.h"
#include "qjsonobject.h"
#include "qnetworkreply.h"


GoogleSheetsClient::GoogleSheetsClient(const QString& endpointUrl)
{
    manager = new QNetworkAccessManager();
    endpoint = QUrl(endpointUrl);

    qDebug() << endpointUrl;
}

void GoogleSheetsClient::sendOffer(const Offer& offer)
{
    QJsonObject json;

    json["id"] = offer.id;
    json["title"] = offer.title;
    json["url"] = offer.url;
    json["price"] = offer.price;
    json["location"] = offer.location;
    json["sellerName"] = offer.sellerName;
    json["score"] = offer.score;
    json["scraperName"] = offer.scraperName;
    json["type"] = offer.type;

    json["description"] = offer.description;

    json["date"] = offer.date.toString(Qt::ISODate);
    json["adDate"] = offer.adDate.toString(Qt::ISODate);

    json["distance"] = offer.distance;

    json["isFav"] = offer.isFav;
    json["isIgnored"] = offer.isIgnored;
    json["wasKnown"] = offer.wasKnown;

    json["priceScore"] = offer.priceScore;
    json["descriptionPoints"] = offer.descriptionPoints;
    json["detailsPoints"] = offer.detailsPoints;
    json["accountPoints"] = offer.accountPoints;
    json["distPoints"] = offer.distPoints;


    QJsonObject detailsObj;
    for (auto it = offer.details.begin(); it != offer.details.end(); ++it)
        detailsObj[it.key()] = it.value();

    json["details"] = detailsObj;

    QJsonObject priceHistoryObj;
    for (auto it = offer.priceHistory.begin(); it != offer.priceHistory.end(); ++it)
        priceHistoryObj[it.key()] = it.value();

    json["priceHistory"] = priceHistoryObj;

    json["action"] = "upsert";

    qDebug() << "idzie w swiat";


    QByteArray payload = QJsonDocument(json).toJson();

    QNetworkRequest request(endpoint);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setAttribute(QNetworkRequest::Http2AllowedAttribute, false);

    manager->post(request, payload);

















}


void GoogleSheetsClient::deleteOffer(const QString& id)
{
    QJsonObject json;
    json["action"] = "delete";
    json["id"] = id;

    QNetworkRequest request(endpoint);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setAttribute(QNetworkRequest::Http2AllowedAttribute, false);

    QByteArray payload = QJsonDocument(json).toJson();

    manager->post(request, payload);
}

void GoogleSheetsClient::changeEndPoint(QUrl e)
{
    endpoint = e;
}
