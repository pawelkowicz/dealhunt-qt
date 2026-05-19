#include "OlxScraper.h"
#include "appcore.h"
#include "qeventloop.h"
#include "qjsonarray.h"
#include "qjsonobject.h"
#include "qnetworkreply.h"
#include "qnetworkrequest.h"
#include "qpoint.h"
#include "qregularexpression.h"
#include <QDebug>
#include <QRandomGenerator>
#include <QtMath>

OlxScraper::OlxScraper(const ScraperConfig &config, QObject *parent)
    : Scraper(config, parent)
{


    manager = new QNetworkAccessManager(this);



}

void OlxScraper::run(int pages) {
    if (running) return;
    abortRequested = false;
    running = true;
    status = "Running";
    emit statusChanged(status);

    QVector<Offer> offers = scrape(pages);
    emit offersFound(offers);


    saveLastRun();



    running = false;

    status = "Idle";

    emit statusChanged(status);

    runCounter++;







}

































































































































































QVector<Offer> OlxScraper::scrape(int pages) {










    QVector<Offer> offers;
    pricesToMed.clear();


    for(int page = 1; page <= pages; page++){
        if (abortRequested) {
            qDebug() << "Scraping aborted by user before page:" << page;
            break;
        }

        QString url;











        url = config.URL;
        url.replace("{page}", QString::number(page));


        qDebug() << "Scraping page:" << page
                 << "| URL:" << url;



        QNetworkRequest request((QUrl(url)));



        request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64)");
        QNetworkReply *reply = manager->get(request);

        QEventLoop loop;
        QTimer timeoutTimer;
        timeoutTimer.setSingleShot(true);
        connect(&timeoutTimer, &QTimer::timeout, &loop, [reply, page, &loop]() {
            if (reply->isRunning()) {
                qWarning() << "OLX list request timeout. Aborting page:" << page;
                reply->abort();
            }
            loop.quit();
        });
        connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        timeoutTimer.start(15000);
        loop.exec();
        timeoutTimer.stop();

        if (reply->error() != QNetworkReply::NoError) {
            const int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            qWarning() << "OLX list request failed. page=" << page
                       << "status=" << statusCode
                       << "error=" << reply->errorString();

            if (statusCode == 403 || reply->error() == QNetworkReply::ContentAccessDenied) {
                emit criticalErrorOccurred();
                abortRequested = true;
            }

            reply->deleteLater();
            if (abortRequested) {
                break;
            }
            continue;
        }

        QString html = reply->readAll();
        reply->deleteLater();



        QRegularExpression cardRegex(R"(data-testid="l-card".*?data-testid="location-date"[^>]*>(.*?)</p>)", QRegularExpression::DotMatchesEverythingOption);
        auto cards = cardRegex.globalMatch(html);

        while (cards.hasNext()) {
            QString card = cards.next().captured(0);


            QRegularExpression linkTitleRegex("<a[^>]*href=\"(/d/oferta/[^\"]+)\"[^>]*>\\s*<h4[^>]*>(.*?)</h4>");
            auto match = linkTitleRegex.match(card);
            if (!match.hasMatch()) continue;

            QString link = "https://www.olx.pl" + match.captured(1);
            QString title = match.captured(2);
            title.remove(QRegularExpression("<.*?>"));
            title = title.trimmed();

            QRegularExpression idUrlRegex("-ID([a-zA-Z0-9]+)\\.html");
            QRegularExpressionMatch matchid = idUrlRegex.match(link);

            QString id;
            if (matchid.hasMatch()) {
                id = matchid.captured(1);

            }



            QRegularExpression locationRegex(
                "<p[^>]*data-testid=\"location-date\"[^>]*>\\s*([^<\\-]+)",
                QRegularExpression::DotMatchesEverythingOption
                );

            QRegularExpressionMatch matchL = locationRegex.match(card);

            QString city = "Brak danych";

            if(matchL.hasMatch()) {
                city = matchL.captured(1).trimmed();
            }



            QRegularExpression priceRegex("data-testid=\"ad-price\"[^>]*>(.*?)</p>");
            auto priceMatch = priceRegex.match(card);
            if (!priceMatch.hasMatch()) continue;

            QString priceText = priceMatch.captured(1);


            priceText.remove(QRegularExpression("<.*?>"));
            priceText.remove(QRegularExpression("[^0-9,\\.]"));
            if (priceText.isEmpty()) continue;



            double priceInt = priceText.replace(',', '.').toDouble();


            bool allKeywords = true;
            for (const QString &word : config.positiveKeywords) {
                if (!title.contains(word, Qt::CaseInsensitive)) {
                    allKeywords = false;
                    break;
                }
            }

            bool antiKeywords = false;
            for (const QString &word : config.negativeKeywords) {
                if (title.contains(word, Qt::CaseInsensitive)) {
                    antiKeywords = true;
                    break;
                }
            }

            if(AppCore::instance().offers().isOfferKnown(id))
            {

                Offer existingOffer = AppCore::instance().offers().getOfferById(id);
                const double oldPrice = existingOffer.price;


                if (existingOffer.date.daysTo(QDate::currentDate()) >= 1) {

                    if (qAbs( existingOffer.price - priceInt) > 0.01) {
                        QString today = QDate::currentDate().toString(Qt::ISODate);
                        existingOffer.priceHistory[today] =  existingOffer.price;
                    }

                    existingOffer.title = title;
                    existingOffer.url = link;
                    existingOffer.price = priceInt;
                    existingOffer.previousPrice = oldPrice;
                    existingOffer.wasKnown = true;
                    existingOffer.id = id;
                    existingOffer.location = city;
                    existingOffer.scraperName = config.name;
                    existingOffer.type = "olx";
                    pricesToMed.append(priceInt);
                    existingOffer.detailsPoints = "";
                    existingOffer.descriptionPoints = "";
                    existingOffer.accountPoints = "";
                    existingOffer.priceScore = "";




                    offers.append(existingOffer);
                    qDebug() << "Planuję odświeżenie znanej oferty:" << id;
                }
                continue;

            }


            if (!allKeywords || antiKeywords) continue;


            Offer offer;
            offer.title = title;
            offer.url = link;
            offer.price = priceInt;
            offer.previousPrice = priceInt;
            offer.wasKnown = false;
            offer.id = id;
            offer.location = city;
            offer.scraperName = config.name;
            offer.type = "olx";
            pricesToMed.append(priceInt);

            qDebug() << "Offer found:" << title << priceInt << priceText << city;

















            offers.append(offer);

        }
    }
    if (offers.isEmpty()) return offers;

    int maxParallel = AppCore::instance().settings().data().maxParallel;
    int nextIndex = 0;
    int finishedCount = 0;
    int total = offers.size();
    int maxRetries = 2;

    offers.reserve(3*offers.size());

    QEventLoop waitLoop;



    std::function<void()> launchNext = [&]() {
        if (nextIndex >= total) return;

        int currentIndex = nextIndex++;


        QNetworkRequest detReq((QUrl(offers[currentIndex].url)));

        detReq.setRawHeader(
            "User-Agent",
            "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
            "AppleWebKit/537.36 (KHTML, like Gecko) "
            "Chrome/120.0 Safari/537.36"
            );
        detReq.setRawHeader("Accept", "text/html,application/xhtml+xml,application/xml;q=0.9,image/avif,image/webp,*/*;q=0.8");
        detReq.setRawHeader("Accept-Language", "pl,en-US;q=0.7,en;q=0.3");
        detReq.setRawHeader("Referer", "https://www.olx.pl/");
        QNetworkReply *detReply = manager->get(detReq);
        QTimer::singleShot(15000, detReply, [detReply]() {
            if (detReply->isRunning()) {
                qWarning() << "OLX details request timeout. URL:" << detReply->url();
                detReply->abort();
            }
        });

        connect(detReply, &QNetworkReply::finished, [&, detReply, currentIndex]() {


            if (detReply->error() == QNetworkReply::NoError) {

                parseDetails(offers[currentIndex], detReply->readAll());
                finishedCount++;
            } else
            {
                if (detReply->error() == QNetworkReply::ContentAccessDenied) {
                    qDebug() << "!!! WYKRYTO 403 (FORBIDDEN) !!!";
                    emit criticalErrorOccurred();

                    abortRequested = true;


                    finishedCount++;
                    detReply->deleteLater();


                    if (finishedCount >= nextIndex) {
                        waitLoop.quit();
                    }
                    return;

                }else{
                    const int statusCode = detReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
                    qDebug()
                    << "Detail request failed:"
                    << detReply->errorString()
                    << "| status:"
                    << statusCode
                    << "| url:"
                    << detReply->url();

                    if (offers[currentIndex].retryCount < maxRetries) {
                        offers[currentIndex].retryCount++;


                        offers.append(offers[currentIndex]);



                        total = offers.size();

                        finishedCount++;

                        qDebug() << "Próba" << offers[currentIndex].retryCount << "dodałem na koniec kolejki.";
                    } else {
                        qDebug() << "Osiągnięto limit prób dla:" << offers[currentIndex].title;
                        finishedCount++;
                    }
                }
            }
            detReply->deleteLater();

            if (abortRequested) {

                if (finishedCount >= nextIndex) {
                    waitLoop.quit();
                }
                return;
            }




            if (nextIndex < total) {
                if (detReply->error() != QNetworkReply::NoError) {
                    QTimer::singleShot(10000, [launchNext]() { launchNext(); });
                } else {


                    int randomDelay = QRandomGenerator::global()->bounded(100, 501);
                    QTimer::singleShot(randomDelay, [launchNext]() { launchNext(); });
                }
            }


            if (finishedCount == total) {
                waitLoop.quit();
            }
        });
    };


    for (int i = 0; i < qMin(maxParallel, total); ++i) {
        launchNext();
    }


    waitLoop.exec();











    QVector<Offer> newOffers;
    QVector<Offer> updatedOffers;

    for (const Offer &o : offers) {
        if (AppCore::instance().offers().isOfferKnown(o.id)) {
            updatedOffers.append(o);
        } else {
            newOffers.append(o);
        }
    }

    newOffers.erase(std::remove_if(newOffers.begin(), newOffers.end(), [](const Offer& o) {
                     return o.description.isEmpty();
                 }), newOffers.end());


    if (!updatedOffers.isEmpty()) {
        AppCore::instance().offers().updateOffers(updatedOffers);
    }

    qDebug() << "Koniec skanowania. Nowych:" << newOffers.size() << "Odświeżonych:" << updatedOffers.size();

    return newOffers;

}

void OlxScraper::parseDetails(Offer &offer,const QString &detailHtml)
{
    double totalScore = 0;



    for (const Detail &detail : config.details)
    {
        QString escapedKey =
            QRegularExpression::escape(
                detail.key
                );

        QString pattern = QString("%1:\\s*([A-Za-zĄ-Żą-ż0-9 ]+)").arg(escapedKey);

        QRegularExpression regex(pattern);

        auto match = regex.match(detailHtml);

        if (match.hasMatch())
        {
            QString foundValue = match.captured(1).trimmed();

            offer.details[detail.key] = foundValue;

            if (foundValue.compare(detail.value,Qt::CaseInsensitive) == 0)
            {
                totalScore += detail.points;

                offer.detailsPoints += QString("Klucz: <b>%1</b><br>").arg(detail.key);
                offer.detailsPoints += QString("Wartość: <b>%1</b><br>").arg(foundValue);
                offer.detailsPoints += QString("Przyznane punkty: <b>%1</b><br>").arg(detail.points);
            }
        }
    }




    QRegularExpression descRegex("<div[^>]*data-testid=\"ad_description\"[^>]*>.*?<div[^>]*>(.*?)</div>\\s*</div>",
        QRegularExpression::DotMatchesEverythingOption
        );

    auto descMatch = descRegex.match(detailHtml);

    QString description;

    if(descMatch.hasMatch())
    {
        description = descMatch.captured(1);

        description.replace(QRegularExpression("<br\\s*/?>")," ");

        description.remove(QRegularExpression("<[^>]+>"));

        description =description.simplified().toLower();

        offer.description =description;
    }



    double descPoints = 0;

    for (auto it =config.positiveDesc.begin(); it != config.positiveDesc.end(); ++it)
    {
        QString word = it.key();
        int points = it.value();


        QString pattern =
            "(^|\\W)" + QRegularExpression::escape(word) + "(?=\\W|$)";

        QRegularExpression wordRegex(pattern,QRegularExpression::CaseInsensitiveOption);

        if (description.contains(wordRegex))
        {
            descPoints += points;

            offer.descriptionPoints += QString("[+] %1 -> %2 pkt<br>").arg(word).arg(points);
        }
    }



    for (auto it =config.negativeDesc.begin();it != config.negativeDesc.end();++it)
    {
        QString word = it.key();
        int points = it.value();


        QString pattern =
            "(^|\\W)" + QRegularExpression::escape(word) + "(?=\\W|$)";

        QRegularExpression wordRegex(pattern,QRegularExpression::CaseInsensitiveOption);

        if (description.contains(wordRegex))
        {
            descPoints += points;

            offer.descriptionPoints += QString("[-] %1 -> %2 pkt<br>").arg(word).arg(points);
        }
    }


    totalScore += std::clamp(descPoints, -50.0, 50.0);



    auto normalize = [](QString t) {
        t = t.toLower().trimmed();
        t.replace("ą", "a").replace("ć", "c").replace("ę", "e")
            .replace("ł", "l").replace("ń", "n").replace("ó", "o")
            .replace("ś", "s").replace("ź", "z").replace("ż", "z");

        t.remove(" ");
        return t;
    };


    QMap<QString, QString> provinceCapitals;
    provinceCapitals.insert("dolnoslaskie", "wroclaw-dolnoslaskie");
    provinceCapitals.insert("kujawsko-pomorskie", "bydgoszcz-kujawsko-pomorskie");
    provinceCapitals.insert("lubelskie", "lublin-lubelskie");
    provinceCapitals.insert("lubuskie", "zielonagora-lubuskie");
    provinceCapitals.insert("lodzkie", "lodz-lodzkie");
    provinceCapitals.insert("malopolskie", "krakow-malopolskie");
    provinceCapitals.insert("mazowieckie", "warszawa-mazowieckie");
    provinceCapitals.insert("opolskie", "opole-opolskie");
    provinceCapitals.insert("podkarpackie", "rzeszow-podkarpackie");
    provinceCapitals.insert("podlaskie", "bialystok-podlaskie");
    provinceCapitals.insert("pomorskie", "gdansk-pomorskie");
    provinceCapitals.insert("slaskie", "katowice-slaskie");
    provinceCapitals.insert("swietokrzyskie", "kielce-swietokrzyskie");
    provinceCapitals.insert("warminsko-mazurskie", "olsztyn-warminsko-mazurskie");
    provinceCapitals.insert("wielkopolskie", "poznan-wielkopolskie");
    provinceCapitals.insert("zachodniopomorskie", "szczecin-zachodniopomorskie");


    QString region = "";
    int regStart = detailHtml.indexOf("\\\"regionName\\\":\\\"");
    if (regStart != -1) {
        regStart += 17;
        int regEnd = detailHtml.indexOf("\\\"", regStart);
        region = detailHtml.mid(regStart, regEnd - regStart);
    }


    QString city = "";
    int cityStart = detailHtml.indexOf("\\\"cityName\\\":\\\"");
    if (cityStart != -1) {
        cityStart += 15;
        int cityEnd = detailHtml.indexOf("\\\"", cityStart);
        city = detailHtml.mid(cityStart, cityEnd - cityStart);
    }

    QString cleanRegion = normalize(region);
    QString searchKey = normalize(city) + "-" + cleanRegion;

    qDebug() << "Szukam klucza:" << searchKey;

    QPointF coords;
    bool found = false;


    if (AppCore::instance().getCities().contains(searchKey)) {
        coords = AppCore::instance().getCities().value(searchKey);

        found = true;
    }

    else if (provinceCapitals.contains(cleanRegion)) {
        QString capitalKey = provinceCapitals.value(cleanRegion);
        if (AppCore::instance().getCities().contains(capitalKey)) {
            coords = AppCore::instance().getCities().value(capitalKey);
            qDebug() << "⚠️ Nie znam miasta" << searchKey << "- biorę stolicę:" << capitalKey;
            found = true;
        }
    }




    QPointF mycity = AppCore::instance().getCities().value(AppCore::instance().settings().data().location);


    const double MY_LAT = mycity.x();
    const double MY_LON = mycity.y();




    if (found) {


        double dist = getDistanceInKm(MY_LAT, MY_LON, coords.x(), coords.y());

        offer.distance = dist;
    } else {
        qDebug() << "❌ Totalna klapa. Nie znam miasta ani województwa:" << searchKey;
    }

    int distancePenalty = 0;
    if (offer.distance > config.locZeroPenalty) {

        distancePenalty = (offer.distance - config.locZeroPenalty) * config.locPenalty;
    }

    offer.distPoints = QString::number(offer.distance) + "km = -"+QString::number(distancePenalty);

    totalScore -= distancePenalty;

    QRegularExpression re("data-cy=\"ad-posted-at\".*?>(?:Dodane|Odświeżono)\\s*(?:)?\\s*(.*?)<\\/span>");
    QRegularExpressionMatch matchd = re.match(detailHtml);

    if (matchd.hasMatch()) {
        QString rawDate = matchd.captured(1);



        static QRegularExpression htmlCommentRe("<!-- -->");
        rawDate.remove(htmlCommentRe);


        QString cleanDate = rawDate.trimmed();

        QDateTime finalDateTime = parsePolishDate(cleanDate);

        qDebug() << finalDateTime;

        offer.adDate = finalDateTime;

    }




    QRegularExpression accountRegex(
        "Na OLX od\\s*<span>([a-zA-Ząćęłńóśżź]+)\\s+(\\d{4})</span>",
        QRegularExpression::CaseInsensitiveOption
        );

    auto userSince = accountRegex.match(detailHtml);

    QString month;
    int year = 0;

    if(userSince.hasMatch())
    {
        month = userSince.captured(1);

        year = userSince.captured(2).toInt();
    }

    QMap<QString,int> months = {
        {"styczen",1},{"luty",2},
        {"marzec",3},{"kwiecien",4},
        {"maj",5},{"czerwiec",6},
        {"lipiec",7},{"sierpien",8},
        {"wrzesien",9},{"pazdziernik",10},
        {"listopad",11},{"grudzien",12}
    };

    month = month.toLower().normalized(QString::NormalizationForm_D).remove(QRegularExpression("[\\x{0300}-\\x{036F}]"));

    QDate now = QDate::currentDate();

    offer.date = now;

    int m = months.value(month,1);

    QDate accountDate(year,m,1);

    int monthsOld = accountDate.daysTo(now) / 30;

    offer.sellerAccountAgeMonths = monthsOld;


    int score = 10;

    for (auto it = config.accountScore.begin(); it != config.accountScore.end(); it++)
    {

        if (monthsOld < it.key())
        {
            score = it.value();
            break;
        }
    }

    offer.accountPoints += QString("Konto założone: %1 %2<br>").arg(month).arg(year);
    offer.accountPoints += QString("Konto ma %1 miesięcy<br>").arg(monthsOld);
    offer.accountPoints += QString("Punkty za wiek konta: %1<br>").arg(score);


    totalScore += score;



    QRegularExpression regex(
        "<img[^>]+src=\"(https:\\/\\/ireland\\.apollo\\.olxcdn\\.com[^\"]+)\""
        );
    QRegularExpressionMatchIterator it = regex.globalMatch(detailHtml);

    while (it.hasNext()) {
        QRegularExpressionMatch match = it.next();
        QString imageUrl = match.captured(1);


        offer.imageUrls.push_back(imageUrl);
    }



    double med = median(pricesToMed);
    double priceScore = 0.0;
    if (med > 0.0001) {
        priceScore = std::max(0.0, (med - offer.price) / med * config.priceMaxPoints);
    } else {
        qWarning() << "Median is zero/invalid. Skipping dynamic price score. offerId=" << offer.id;
    }



    for (const auto &p : config.price)
    {
        if (p.contains(offer.price,med) && !config.usePrice)
        {
            priceScore += p.points;
            offer.priceScore += QString("Pkt odjęte od ceny: %1<br> (z mediany)").arg(p.points);
            break;
        }
        if (p.containsPrice(offer.price) && config.usePrice)
        {
            priceScore += p.points;
            offer.priceScore += QString("Pkt odjęte od ceny: %1<br> (z ceny)").arg(p.points);
            break;
        }
    }

    totalScore += priceScore;









    offer.priceScore += QString("Mediana cen: %1<br>").arg(med);
    offer.priceScore += QString("Punkty za cene: %1<br>").arg(priceScore);

    offer.score = totalScore;

    client.sendOffer(offer);

    const bool shouldNotifyByScore =
        totalScore > config.minPointsToNotifications
        && AppCore::instance().settings().data().discordEnabled;

    if (!shouldNotifyByScore) {
        return;
    }

    if (!offer.wasKnown) {
        sendToDiscord(offer);
        return;
    }

    const bool priceChanged = qAbs(offer.previousPrice - offer.price) > 0.01;
    if (priceChanged) {
        sendToDiscord(offer);
    }


}

void OlxScraper::sendToDiscord(const Offer &offer)
{
    if(config.Discordwebhook.isEmpty())
        return;

    QUrl url(config.Discordwebhook);

    QNetworkRequest request(url);

    request.setHeader(
        QNetworkRequest::ContentTypeHeader,
        "application/json"
        );



    QJsonObject embed;

    embed["title"] =
        offer.title;

    embed["url"] =
        offer.url;













    QString rawPoints = offer.descriptionPoints;


    rawPoints.replace(QRegularExpression("<br\\s*/?>"), "\n");


    rawPoints.remove(QRegularExpression("<[^>]*>"));

    QString dt;

    if (offer.adDate.time() == QTime(0, 0)) {
        dt = offer.adDate.toString("dd.MM.yyyy");
    } else {
        dt = offer.adDate.toString("dd.MM.yyyy HH:mm");
    }


    QString descriptionText = QString(
                                  "💰 **Cena:** %1 zł\n"
                                  "📍 **Lokalizacja:** %2\n"
                                  "⭐ **Score:** %3\n"
                                  "📅 **Konto:** %4 mies.\n"
                                  "📅 **Oferta dodana/odświeżona:** %6.\n"
                                  "\n"
                                  "📝 **Opis:**\n%5"
                                  )
                                  .arg(offer.price)
                                  .arg(offer.location)
                                  .arg(offer.score)
                                  .arg(offer.sellerAccountAgeMonths)
                                  .arg(rawPoints.trimmed())
                                    .arg(dt);

    embed["description"] = descriptionText;

    embed["color"] =
        5763719;

    QJsonArray embeds;
    embeds.append(embed);

    QJsonObject payload;
    payload["embeds"] = embeds;

    QJsonDocument doc(payload);

    QByteArray data =
        doc.toJson();

    manager->post(
        request,
        data
        );

    qDebug()
        << "Sent to Discord:"
        << offer.title;
}

double OlxScraper::getDistanceInKm(double lat1, double lon1, double lat2, double lon2)
{
    double dLat = lat1 - lat2;
    double dLon = lon1 - lon2;



    double distance = qSqrt(dLat * dLat + dLon * dLon) * 111.12;

    return distance;
}

QDateTime OlxScraper::parsePolishDate(QString rawDate)
{

    rawDate = rawDate.toLower().trimmed();



    rawDate.remove("odświeżono");
    rawDate.remove("dodane");
    rawDate.remove("dnia");
    rawDate = rawDate.trimmed();

    QDate today = QDate::currentDate();


    if (rawDate.contains("dzisiaj")) {
        QString timeStr = rawDate.split("o").last().trimmed();
        return QDateTime(today, QTime::fromString(timeStr, "H:mm"));
    }


    if (rawDate.contains("wczoraj")) {
        QString timeStr = rawDate.split("o").last().trimmed();
        return QDateTime(today.addDays(-1), QTime::fromString(timeStr, "H:mm"));
    }


    static QMap<QString, int> months = {
        {"stycznia", 1}, {"lutego", 2}, {"marca", 3}, {"kwietnia", 4},
        {"maja", 5}, {"czerwca", 6}, {"lipca", 7}, {"sierpnia", 8},
        {"września", 9}, {"października", 10}, {"listopada", 11}, {"grudnia", 12}
    };


    QStringList parts = rawDate.split(" ", Qt::SkipEmptyParts);

    if (parts.size() >= 2) {
        bool ok;
        int day = parts[0].toInt(&ok);
        if (!ok) return QDateTime();

        int month = months.value(parts[1], 1);
        int year = (parts.size() >= 3) ? parts[2].toInt() : today.year();

        return QDateTime(QDate(year, month, day), QTime(0, 0));
    }

    return QDateTime();
}

bool OlxScraper::isOfferInactive(const QString &url)
{
    QNetworkRequest request((QUrl(url)));
    request.setRawHeader(
        "User-Agent",
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64)"
        );

    QNetworkReply *reply = manager->get(request);

    QEventLoop loop;
    QTimer timeout;
    timeout.setSingleShot(true);

    connect(&timeout, &QTimer::timeout, &loop, [&]() {
        if (reply->isRunning()) {
            reply->abort();
        }
        loop.quit();
    });

    connect(reply, &QNetworkReply::finished,
            &loop, &QEventLoop::quit);

    timeout.start(10000);
    loop.exec();

    int status =
        reply->attribute(
                 QNetworkRequest::HttpStatusCodeAttribute
                 ).toInt();


    if (status == 404 || status == 410) {
        reply->deleteLater();
        return true;
    }

    if (reply->error() != QNetworkReply::NoError) {
        reply->deleteLater();
        return false;
    }

    QString html = reply->readAll();
    reply->deleteLater();


    QRegularExpression descRegex(
        "<div[^>]*data-testid=\"ad_description\"[^>]*>",
        QRegularExpression::DotMatchesEverythingOption
        );

    if (!descRegex.match(html).hasMatch()) {
        return true;
    }

    return false;
}




































void OlxScraper::checkForOldOffers()
{
    qDebug() << "MANAGER: sprawdzam czy stare";

    status = "Running";
    emit statusChanged(status);

    running = true;

    QVector<Offer> offers = AppCore::instance().offers().getOffers();

    QVector<Offer> filteredOffers;
    QVector<Offer> toRemove;

    QDate today = QDate::currentDate();


    for (const auto &o : offers)
    {
        if (o.date.daysTo(today) >= 1)
        {
            filteredOffers.append(o);
        }
    }

    qDebug()<< "MANAGER: do sprawdzenia:"<< filteredOffers.size();


    for (auto &o : filteredOffers)
    {
        if(abortRequested) break;
        if (isOfferInactive(o.url))
        {
            qDebug() << "MANAGER: [REMOVED]" << o.id << o.url;
            client.deleteOffer(o.id);

            toRemove.append(o);
        }
    }

    if (!toRemove.isEmpty())
    {
        AppCore::instance().offers().removeOffers(toRemove);
    }

    running = false;

    status = "Idle";
    emit statusChanged(status);
}


















































double OlxScraper::median(QVector<double> prices)
{
    if (prices.isEmpty()) {
        qWarning() << "OlxScraper: median() received empty vector.";
        return 0.0;
    }

    std::sort(prices.begin(), prices.end());

    int n = prices.size();

    if(n % 2 == 0)
        return (prices[n/2 - 1] + prices[n/2]) / 2.0;

    return prices[n/2];
}








