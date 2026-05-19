#include "offersmanager.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDir>

OffersManager::OffersManager(QObject *parent)
    : QObject(parent)
{

}

QString OffersManager::storagePath() const
{
    QDir().mkpath("data");
    return "data/offers.json";
}

const QVector<Offer>& OffersManager::getOffers() const
{
    return allOffers;
}

bool OffersManager::isOfferKnown(const QString &id) const
{
    return knownOfferIds.contains(id);
}

void OffersManager::clearOffers()
{
    allOffers.clear();



    knownOfferIds.clear();



    emit offerCleard();

    saveOffers();

    qDebug() << "OfferManager: Wszystkie oferty zostały usunięte.";
}

void OffersManager::toggleFavorite(const QString &id)
{
    auto it = std::find_if(allOffers.begin(), allOffers.end(), [&](const Offer &o) {
        return o.id == id;
    });

    if (it != allOffers.end()) {

        it->isFav = !it->isFav;

        qDebug() << "Oferta" << id << "ulubiona:" << it->isFav;


        saveOffers();
    } else {
        qWarning() << "Nie znaleziono oferty o ID:" << id;
    }
}

void OffersManager::ignoreOffer(const QString &id)
{
    auto it = std::find_if(allOffers.begin(), allOffers.end(), [&](const Offer &o) {
        return o.id == id;
    });

    if (it != allOffers.end()) {
        it->isIgnored = true;
        saveOffers();
    }
}

Offer OffersManager::getOfferById(const QString &id)
{
    for (const Offer &o : allOffers) {
        if (o.id == id) {
            return o;
        }
    }



    return Offer();
}

void OffersManager::removeOffer(const Offer &o)
{
    for (int i = 0; i < allOffers.size(); ++i) {
        if (allOffers[i].id == o.id) {
            allOffers.removeAt(i);
            break;
        }
    }

    knownOfferIds.remove(o.id);
}

void OffersManager::removeOffers(const QVector<Offer> toRemove)
{
    for(auto o: toRemove){
        removeOffer(o);
    }

    emit offerCleard();
    emit offersUpdated(allOffers);
}

Offer *OffersManager::getOfferPointerById(const QString &id)
{
    for (Offer &o : allOffers)
    {
        if (o.id == id)
        {
            return &o;
        }
    }

    return nullptr;
}




void OffersManager::loadOffers()
{
    QFile file(storagePath());



    if(!file.exists())
        return;

    if(!file.open(QIODevice::ReadOnly))
        return;

    QJsonDocument doc =
        QJsonDocument::fromJson(file.readAll());

    QJsonArray arr = doc.array();

    for(const auto &v : arr)
    {
        QJsonObject obj = v.toObject();

        Offer o;

        o.id = obj["id"].toString();
        o.title = obj["title"].toString();
        o.url = obj["url"].toString();
        o.detailsPoints = obj["detailsPoints"].toString();
        o.price = obj["price"].toDouble();
        o.priceScore = obj["priceScore"].toString();
        o.description = obj["description"].toString();
        o.descriptionPoints = obj["descriptionPoints"].toString();
        o.location = obj["location"].toString();
        o.sellerName = obj["sellerName"].toString();
        o.sellerAccountAgeMonths = obj["sellerAccountAgeMonths"].toInt();
        o.accountPoints = obj["accountPoints"].toString();
        o.score = obj["score"].toDouble();
        o.date = QDate::fromString(obj["date"].toString(), Qt::ISODate);
        o.isFav = obj["isFav"].toBool();
        o.scraperName = obj["scraperName"].toString();
        o.isIgnored = obj["isIgnored"].toBool();
        o.distance = obj["dist"].toDouble();
        o.distPoints = obj["distPoints"].toString();
        o.adDate = QDateTime::fromString(obj["adDate"].toString(), Qt::ISODate);\
        o.type = obj["type"].toString();

        QJsonObject historyObj = obj["priceHistory"].toObject();
        for(const QString &key : historyObj.keys()) {
            o.priceHistory[key] = historyObj.value(key).toDouble();
        }

        QJsonArray imagesArray = obj["images"].toArray();



        for (const QJsonValue& value : imagesArray) {
            o.imageUrls.append(value.toString());
        }

        allOffers.append(o);
        knownOfferIds.insert(o.id);
    }

    emit offersUpdated(allOffers);

    file.close();
}

void OffersManager::saveOffers()
{
    QJsonArray arr;

    qDebug() << "zapis" << allOffers.size();

    for(const Offer &data : allOffers)
    {
        QJsonObject obj;

        obj["id"] = data.id;
        obj["title"] = data.title;
        obj["url"] = data.url;
        obj["detailsPoints"] = data.detailsPoints;
        obj["price"] = data.price;
        obj["priceScore"] = data.priceScore;
        obj["description"] = data.description;
        obj["descriptionPoints"] = data.descriptionPoints;
        obj["location"] = data.location;
        obj["sellerName"] = data.sellerName;
        obj["sellerAccountAgeMonths"] = data.sellerAccountAgeMonths;
        obj["accountPoints"] = data.accountPoints;
        obj["score"] = data.score;
        obj["date"] = data.date.toString(Qt::ISODate);
        obj["isFav"] = data.isFav;
        obj["scraperName"] = data.scraperName;
        obj["isIgnored"] = data.isIgnored;
        obj["dist"] = data.distance;
        obj["distPoints"] = data.distPoints;
        obj["adDate"] = data.adDate.toString(Qt::ISODate);
        obj["type"] = data.type;

        QJsonObject historyObj;
        for(auto it = data.priceHistory.begin(); it != data.priceHistory.end(); ++it) {
            historyObj.insert(it.key(), it.value());
        }
        obj["priceHistory"] = historyObj;

        QJsonArray jsonArray;

        for (const QString& url : data.imageUrls) {
            jsonArray.append(url);
        }

        obj["images"] = QJsonArray::fromStringList(data.imageUrls);

        arr.append(obj);
    }

    QFile file(storagePath());

    if(!file.open(QIODevice::WriteOnly))
        return;

    file.write(
        QJsonDocument(arr)
            .toJson(QJsonDocument::Indented)
        );

    file.close();
}

void OffersManager::addOffers(const QVector<Offer> &offers)
{
    QVector<Offer> newOnes;

    for(const Offer &o : offers)
    {
        if(knownOfferIds.contains(o.id)){
            qDebug() << "ID sus" << o.id;
            continue;

        }

        allOffers.append(o);
        knownOfferIds.insert(o.id);

        newOnes.append(o);
    }

    if(!newOnes.isEmpty())
    {
        saveOffers();

        emit offersUpdated(newOnes);
    }
}

void OffersManager::updateOffers(const QVector<Offer> &offers)
{
    if (offers.isEmpty()) return;

    bool anyChanged = false;

    for (const Offer &newOffer : offers) {

        if (!knownOfferIds.contains(newOffer.id)) continue;


        if (newOffer.description.isEmpty()) {
            qDebug() << "MANAGER: [EXPIRED] Oferta" << newOffer.id << "nie ma opisu. Usuwam z bazy.";


            for (int i = 0; i < allOffers.size(); ++i) {
                if (allOffers[i].id == newOffer.id) {
                    allOffers.removeAt(i);
                    break;
                }
            }

            knownOfferIds.remove(newOffer.id);


            anyChanged = true;
            continue;
        }


        for (int i = 0; i < allOffers.size(); ++i) {
            if (allOffers[i].id == newOffer.id) {

                double oldPrice = allOffers[i].price;
                bool wasFav = allOffers[i].isFav;


                allOffers[i] = newOffer;
                allOffers[i].isFav = wasFav;




                if (newOffer.price < oldPrice) {
                    qDebug() << "MANAGER: [PRICE DROP] ID:" << newOffer.id << "z" << oldPrice << "na" << newOffer.price;
                } else {
                    qDebug() << "MANAGER: [UPDATED] ID:" << newOffer.id << "| Score:" << newOffer.score;
                }

                anyChanged = true;
                break;
            }
        }
    }

    if (anyChanged) {
        saveOffers();
        qDebug() << "MANAGER: Baza danych zapisana pomyślnie.";
        emit offerCleard();
        emit offersUpdated(allOffers);
    }
}


