#ifndef OFFERSMANAGER_H
#define OFFERSMANAGER_H

#include <QObject>
#include <QVector>
#include <QSet>
#include "offer.h"

class OffersManager : public QObject
{
    Q_OBJECT

public:
    explicit OffersManager(QObject *parent = nullptr);

    void loadOffers();
    void saveOffers();

    void addOffers(const QVector<Offer> &offers);

    void updateOffers(const QVector<Offer> &offers);

    const QVector<Offer>& getOffers() const;

    bool isOfferKnown(const QString &id) const;
    void clearOffers();

    void toggleFavorite(const QString &id);

    void ignoreOffer(const QString &id);

    Offer getOfferById(const QString &id);

    void removeOffer(const Offer &o);

    void removeOffers(const QVector<Offer> toRemove);

    Offer* getOfferPointerById(const QString &id);

signals:
    void offersUpdated(QVector<Offer> newOffers);

    void offerCleard();

private:
    QVector<Offer> allOffers;
    QSet<QString> knownOfferIds;

    QString storagePath() const;
};

#endif
