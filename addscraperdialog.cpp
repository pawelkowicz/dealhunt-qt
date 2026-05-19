#include "addscraperdialog.h"
#include "qgraphicseffect.h"
#include "ui_addscraperdialog.h"
#include <QMessageBox>
#include <QTimer>
#include <QUrl>

void applyFloatingEffect(QWidget *w)
{
    auto *effect = new QGraphicsDropShadowEffect;

    effect->setBlurRadius(40);
    effect->setOffset(0, 8);
    effect->setColor(QColor(0,0,0,120));

    w->setGraphicsEffect(effect);
}

AddScraperDialog::AddScraperDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddScraperDialog)
{
    ui->setupUi(this);

    ui->stackedWidget->setCurrentWidget(ui->OLX);


    ui->pricePenaltyTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->pricePenaltyTable->horizontalHeader()
        ->setSectionResizeMode(0, QHeaderView::Stretch);

    ui->pricePenaltyTable->horizontalHeader()
        ->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->pricePenaltyTable->horizontalHeader()
        ->setSectionResizeMode(2, QHeaderView::Stretch);


    ui->detailsTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->detailsTable->horizontalHeader()
        ->setSectionResizeMode(0, QHeaderView::Stretch);

    ui->detailsTable->horizontalHeader()
        ->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->detailsTable->horizontalHeader()
        ->setSectionResizeMode(2, QHeaderView::Stretch);

    ui->accountTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->accountTable->horizontalHeader()
        ->setSectionResizeMode(0, QHeaderView::Stretch);

    ui->accountTable->horizontalHeader()
        ->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->accountTable->horizontalHeader()
        ->setSectionResizeMode(2, QHeaderView::Stretch);

    applyFloatingEffect(ui->basic);
    applyFloatingEffect(ui->price);
    applyFloatingEffect(ui->details);
    applyFloatingEffect(ui->account);
    applyFloatingEffect(ui->description);

    ui->pricePenaltyTable->setMinimumHeight(200);
    ui->detailsTable->setMinimumHeight(200);
    ui->accountTable->setMinimumHeight(200);

    manager = new QNetworkAccessManager(this);

    mode = DialogMode::Add;

    setWindowTitle("Dodaj scraper");

}

AddScraperDialog::AddScraperDialog(const ScraperConfig &config, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddScraperDialog)
{
    ui->setupUi(this);

    ui->stackedWidget->setCurrentWidget(ui->OLX);


    ui->pricePenaltyTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->pricePenaltyTable->horizontalHeader()
        ->setSectionResizeMode(0, QHeaderView::Stretch);

    ui->pricePenaltyTable->horizontalHeader()
        ->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->pricePenaltyTable->horizontalHeader()
        ->setSectionResizeMode(2, QHeaderView::Stretch);


    ui->detailsTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->detailsTable->horizontalHeader()
        ->setSectionResizeMode(0, QHeaderView::Stretch);

    ui->detailsTable->horizontalHeader()
        ->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->detailsTable->horizontalHeader()
        ->setSectionResizeMode(2, QHeaderView::Stretch);

    ui->accountTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->accountTable->horizontalHeader()
        ->setSectionResizeMode(0, QHeaderView::Stretch);

    ui->accountTable->horizontalHeader()
        ->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->accountTable->horizontalHeader()
        ->setSectionResizeMode(2, QHeaderView::Stretch);

    applyFloatingEffect(ui->basic);
    applyFloatingEffect(ui->price);
    applyFloatingEffect(ui->details);
    applyFloatingEffect(ui->account);
    applyFloatingEffect(ui->description);

    ui->pricePenaltyTable->setMinimumHeight(200);
    ui->detailsTable->setMinimumHeight(200);
    ui->accountTable->setMinimumHeight(200);

    manager = new QNetworkAccessManager(this);

    mode = DialogMode::Edit;

    setWindowTitle("Edytuj scraper");

    ui->name->setEnabled(false);

    loadConfig(config);
}

void AddScraperDialog::loadConfig(const ScraperConfig &config)
{
    ui->name->setText(config.name);
    ui->URL->setText(config.URL);
    ui->Dwebhook->setText(config.Discordwebhook);
    ui->minPoints->setValue(config.minPointsToNotifications);

    ui->pricePoints->setValue(config.priceMaxPoints);

    ui->keyWords->setText(
        config.positiveKeywords.join(", ")
        );

    ui->negativeKeyWords->setText(
        config.negativeKeywords.join(", ")
        );



    ui->pricePenaltyTable->setRowCount(0);
    ui->detailsTable->setRowCount(0);
    ui->accountTable->setRowCount(0);
    for (const auto &p : config.price)
    {
        int newRow = ui->pricePenaltyTable->rowCount();
        ui->pricePenaltyTable->insertRow(newRow);
        ui->pricePenaltyTable->setItem(newRow, 0, new QTableWidgetItem(QString::number(p.min)));
        ui->pricePenaltyTable->setItem(newRow, 1, new QTableWidgetItem(QString::number(p.max)));
        ui->pricePenaltyTable->setItem(newRow, 2, new QTableWidgetItem(QString::number(p.points)));
    }


    for (const auto &d : config.details)
    {
        int newRow = ui->detailsTable->rowCount();
        ui->detailsTable->insertRow(newRow);
        ui->detailsTable->setItem(newRow, 0, new QTableWidgetItem(d.key));
        ui->detailsTable->setItem(newRow, 1, new QTableWidgetItem(d.value));
        ui->detailsTable->setItem(newRow, 2, new QTableWidgetItem(QString::number(d.points)));
    }


    QList<int> monthsList = config.accountScore.keys();
    std::sort(monthsList.begin(), monthsList.end());

    for (int months : monthsList) {
        int row = ui->accountTable->rowCount();
        ui->accountTable->insertRow(row);


        QTableWidgetItem *monthItem = new QTableWidgetItem(QString::number(months));
        monthItem->setTextAlignment(Qt::AlignCenter);
        ui->accountTable->setItem(row, 0, monthItem);


        int points = config.accountScore.value(months);
        QTableWidgetItem *pointsItem = new QTableWidgetItem(QString::number(points));
        pointsItem->setTextAlignment(Qt::AlignCenter);
        ui->accountTable->setItem(row, 1, pointsItem);
    }

    QStringList posLines;
    for (auto it = config.positiveDesc.begin(); it != config.positiveDesc.end(); ++it) {
        posLines << QString("%1=%2").arg(it.key()).arg(it.value());
    }
    ui->positiveDesc->setPlainText(posLines.join("\n"));


    QStringList negLines;
    for (auto it = config.negativeDesc.begin(); it != config.negativeDesc.end(); ++it) {
        negLines << QString("%1=%2").arg(it.key()).arg(it.value());
    }
    ui->negativeDesc->setPlainText(negLines.join("\n"));


    ui->locPenalty->setValue(config.locPenalty);
    ui->zeroPenalty->setValue(config.locZeroPenalty);

    ui->Gsheets->setText(config.Gsheets);

    ui->usePriceCheck->setChecked(config.usePrice);

    ui->setOff->setChecked(!config.enabled);
}


AddScraperDialog::~AddScraperDialog()
{
    delete ui;
}

#include <algorithm>
#include "appcore.h"

double getDistanceInKm(double lat1, double lon1, double lat2, double lon2)
{
    const double R = 6371.0;
    double dLat = qDegreesToRadians(lat2 - lat1);
    double dLon = qDegreesToRadians(lon2 - lon1);

    double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
               std::cos(qDegreesToRadians(lat1)) * std::cos(qDegreesToRadians(lat2)) *
                   std::sin(dLon / 2) * std::sin(dLon / 2);

    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));
    return R * c;
}


void AddScraperDialog::processDetails()
{
    output += QString("Link: %1<br>").arg(FUrl);
    output += QString("Tytuł oferty: %1<br>").arg(FTitle);
    output += QString("Cena oferty: %1<br>").arg(FPrice);
    QNetworkRequest detailRequest((QUrl(FUrl)));
    detailRequest.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64)");

    QNetworkReply *detailReply = manager->get(detailRequest);
    QTimer::singleShot(15000, detailReply, [detailReply]() {
        if (detailReply->isRunning()) {
            qWarning() << "AddScraperDialog: details request timeout. URL:" << detailReply->url();
            detailReply->abort();
        }
    });


    QObject::connect(detailReply, &QNetworkReply::finished, [detailReply, this]() {
        if (detailReply->error() != QNetworkReply::NoError) {
            qWarning() << "AddScraperDialog: details request failed:"
                       << detailReply->errorString()
                       << "| status:"
                       << detailReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt()
                       << "| url:"
                       << detailReply->url();
            detailReply->deleteLater();
            this->setEnabled(true);
            QMessageBox::warning(this, "Blad pobierania", "Nie udalo sie pobrac szczegolow oferty. Sprawdz URL i polaczenie internetowe.");
            return;
        }

        QString detailHtml = detailReply->readAll();

        for (const Detail &detail : details) {

            QString escapedKey =
                QRegularExpression::escape(detail.key);

            QString pattern =
                QString("%1:\\s*([A-Za-zĄ-Żą-ż0-9 ]+)")
                    .arg(escapedKey);

            QRegularExpression regex(pattern);

            QRegularExpressionMatch match =
                regex.match(detailHtml);

            if (match.hasMatch()) {

                QString foundValue =
                    match.captured(1).trimmed();


                if (foundValue.compare(
                        detail.value,
                        Qt::CaseInsensitive) == 0)
                {

                    qDebug()
                        << "Detail:"
                        << detail.key
                        << "| Value:"
                        << foundValue
                        << "| Points:"
                        << detail.points;

                    output += QString("Klucz: %1<br>").arg(detail.key);
                    output += QString("Wartość: %1<br>").arg(foundValue);
                    output += QString("Przyznane punkty: %1<br>").arg(detail.points);
                }
            }
        }

        QRegularExpression regex(
            "<div[^>]*data-testid=\"ad_description\"[^>]*>.*?<div[^>]*>(.*?)</div>\\s*</div>",
            QRegularExpression::DotMatchesEverythingOption
            );
        QRegularExpressionMatch descriptionRegex = regex.match(detailHtml);

        QString description;

        if(descriptionRegex.hasMatch())
        {
            description = descriptionRegex.captured(1);

            description.replace(QRegularExpression("<br\\s*/?>"), " ");

            description.remove(QRegularExpression("<[^>]+>"));

            description = description.simplified();
            description = description.toLower();


        }



        for (auto it = positiveDesc.begin();
             it != positiveDesc.end();
             ++it)
        {
            QString word = it.key();
            int points = it.value();


            QString pattern =
                QString("\\b%1\\b")
                    .arg(QRegularExpression::escape(word));

            QRegularExpression wordRegex(
                word,
                QRegularExpression::CaseInsensitiveOption
                );

            if (description.contains(wordRegex)) {



                qDebug()
                    << "[+]"
                    << word
                    << "->"
                    << points
                    << "pkt";

                output += QString("[+] %1 -> %2 pkt<br>").arg(word).arg(points);
            }
        }

        for (auto it = negativeDesc.begin();
             it != negativeDesc.end();
             ++it)
        {
            QString word = it.key();
            int points = it.value();

            QString pattern =
                QString("\\b%1\\b")
                    .arg(QRegularExpression::escape(word));

            QRegularExpression wordRegex(
                word,
                QRegularExpression::CaseInsensitiveOption
                );

            if (description.contains(wordRegex)) {



                qDebug()
                    << "[-]"
                    << word
                    << "->"
                    << points
                    << "pkt";

                output += QString("[-] %1 -> %2 pkt<br>").arg(word).arg(points);
            }
        }

        QRegularExpression accountRegex(
            "Na OLX od\\s*<span>([a-zA-Ząćęłńóśżź]+)\\s+(\\d{4})</span>",
            QRegularExpression::CaseInsensitiveOption
            );

        QRegularExpressionMatch userSince = accountRegex.match(detailHtml);

        QString month;
        int year = 0;

        if(userSince.hasMatch())
        {
            month = userSince.captured(1);
            year = userSince.captured(2).toInt();
        }


        QMap<QString,int> months = {
            {"styczen",1},{"luty",2},{"marzec",3},{"kwiecien",4},
            {"maj",5},{"czerwiec",6},{"lipiec",7},{"sierpien",8},
            {"wrzesien",9},{"pazdziernik",10},{"listopad",11},{"grudzien",12}
        };


        month = month.toLower()
                    .normalized(QString::NormalizationForm_D)
                    .remove(QRegularExpression("[\\x{0300}-\\x{036F}]"));

        QDate now = QDate::currentDate();

        int m = months.value(month,1);

        QDate accountDate(year, m, 1);

        int monthsOld = accountDate.daysTo(now) / 30;

        int score = 10;
        for (auto it = accountScore.constBegin(); it != accountScore.constEnd(); ++it) {
            if (monthsOld < it.key()) {
                score = it.value();
                break;
            }
        }

        qDebug() << "Konto ma" << monthsOld << "miesięcy i przyznano" << score << "pkt";

        output += QString("Konto założone: %1 %2<br>").arg(month).arg(year);
        output += QString("Konto ma %1 miesięcy<br>").arg(monthsOld);
        output += QString("Punkty za wiek konta: %1<br>").arg(score);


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


        auto normalizeLoc = [](QString t) {
            t = t.toLower().trimmed();
            t.replace("ą", "a").replace("ć", "c").replace("ę", "e").replace("ł", "l")
                .replace("ń", "n").replace("ó", "o").replace("ś", "s").replace("ź", "z").replace("ż", "z");
            t.remove(" ");
            return t;
        };

        QString cleanRegion = normalizeLoc(region);
        QString searchKey = normalizeLoc(city) + "-" + cleanRegion;

        double dist = 0;

        output += QString("Wykryte miasto: <b>%1</b> (%2)<br>").arg(city).arg(region);

        if (AppCore::instance().getCities().contains(searchKey)) {
            QPointF coords = AppCore::instance().getCities().value(searchKey);
            QPointF myLoc = AppCore::instance().getCities().value(AppCore::instance().settings().data().location);


            dist = getDistanceInKm(myLoc.x(), myLoc.y(), coords.x(), coords.y());
            qDebug() << myLoc.x() << myLoc.y() << "m" << coords.x() << coords.y();

            output += QString("Odległość liczona od (zmiana w ustawieniach): %1<br>").arg(AppCore::instance().settings().data().location);
            output += QString("Dystans: <b>%1 km</b><br>").arg(dist);
        } else {
            output += QString("<span style='color:red;'>Nie znaleziono miasta w bazie: %1</span><br>").arg(searchKey);
        }

        if (dist > locZeroPenalty) {

            double distancePenalty = (dist - locZeroPenalty) * locPenalty;
            output += QString("Punkty za lokalizajce: -%1<br>").arg(distancePenalty);
        }

        double med = median(prices);



        double priceScore = 0.0;
        if (med > 0.0001) {
            priceScore = std::max(0.0, (med - FPrice) / med * priceMaxPoints);
        } else {
            qWarning() << "AddScraperDialog: median is zero, dynamic price score skipped.";
        }

        bool usePrice = ui->usePriceCheck->isChecked();

        for (const auto &p : price) {
            if (p.contains(FPrice, med) && !usePrice) {
                priceScore += p.points;
                qDebug() << "korzystam z mediany";
                break;
            }

            if (p.containsPrice(FPrice) && usePrice) {
                priceScore += p.points;
                qDebug() << "korzystam z ceny";
                break;
            }
        }





        qDebug() << "Cena:" << FPrice << "| Mediana:" << med << "| Punkty:" << priceScore;




        output += QString("Mediana cen: %1<br>").arg(med);
        output += QString("Punkty za cene: %1<br>").arg(priceScore);

        ui->result->setText(output);
        ui->stackedWidget->setCurrentWidget(ui->page_3);
        this->setEnabled(true);
        detailReply->deleteLater();

    });


}

void AddScraperDialog::processOffers()
{

    this->setEnabled(false);
        QNetworkRequest request((QUrl(URL)));
        request.setRawHeader("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64)");

        QNetworkReply *reply = manager->get(request);
        QTimer::singleShot(15000, reply, [reply]() {
            if (reply->isRunning()) {
                qWarning() << "AddScraperDialog: offers request timeout. URL:" << reply->url();
                reply->abort();
            }
        });

        QObject::connect(reply, &QNetworkReply::finished, [reply, this]() {
            if (reply->error() != QNetworkReply::NoError) {
                qWarning() << "AddScraperDialog: offers request failed:"
                           << reply->errorString()
                           << "| status:"
                           << reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt()
                           << "| url:"
                           << reply->url();
                this->setEnabled(true);
                reply->deleteLater();
                QMessageBox::warning(this, "Blad pobierania", "Nie udalo sie pobrac listy ofert. Sprawdz URL i polaczenie internetowe.");
                return;
            }

            QString html = reply->readAll();


            QRegularExpression cardRegex(
                "<div data-cy=\"ad-card-title\"[^>]*>(.*?)</div>",
                QRegularExpression::DotMatchesEverythingOption);
            auto cards = cardRegex.globalMatch(html);

            while (cards.hasNext()) {

                QString card = cards.next().captured(1);


                QRegularExpression linkTitleRegex("<a[^>]*href=\"(/d/oferta/[^\"]+)\"[^>]*>\\s*<h4[^>]*>(.*?)</h4>");
                auto match = linkTitleRegex.match(card);
                if (!match.hasMatch()) continue;

                QString link = "https://www.olx.pl" + match.captured(1);
                QString title = match.captured(2);
                title.remove(QRegularExpression("<.*?>")).trimmed();

                QRegularExpression idUrlRegex("-ID([a-zA-Z0-9]+)\\.html");
                QRegularExpressionMatch matchid = idUrlRegex.match(link);

                QString id;
                if (matchid.hasMatch()) {
                    id = matchid.captured(1);
                }




                QRegularExpression priceRegex("data-testid=\"ad-price\"[^>]*>(.*?)</p>");
                auto priceMatch = priceRegex.match(card);
                if (!priceMatch.hasMatch()) continue;
                QString price = priceMatch.captured(1).remove(QRegularExpression("<.*?>")).trimmed();


                QString priceText = price;


                priceText = priceText.remove(QRegularExpression("[^0-9]"));


                int priceInt = priceText.toInt();

                bool allKeywords = true;
                for(const QString &word : positiveKeywords)
                {
                    if(!title.contains(word, Qt::CaseInsensitive))
                    {
                        allKeywords = false;
                        break;
                    }
                }

                bool antiKeywords = false;

                for(const QString &word : negativeKeywords)
                {
                    if(title.contains(word, Qt::CaseInsensitive))
                    {
                        antiKeywords = true;
                        break;
                    }
                }


                if(!allKeywords || antiKeywords)
                    continue;

                if(!price.contains(QRegularExpression("\\d")))
                    continue;

                prices.push_back(priceInt);
                FUrl = link;
                FTitle = title;
                FPrice = priceInt;




                qDebug() << title;
                qDebug() << price;
                qDebug() << link;
                qDebug() << "----------------";
            }

            processDetails();
            reply->deleteLater();
        });


}

double AddScraperDialog::median(QVector<double> prices) {
    if (prices.isEmpty()) {
        qWarning() << "AddScraperDialog: median() received empty vector.";
        return 0.0;
    }

    std::sort(prices.begin(), prices.end());
    int n = prices.size();
    if(n % 2 == 0) return (prices[n/2 - 1] + prices[n/2]) / 2.0;
    else return prices[n/2];
}

bool AddScraperDialog::validateInput(QStringList &errors) const
{
    if (name.trimmed().isEmpty()) {
        errors << "Nazwa scrapera nie moze byc pusta.";
    }

    if(AppCore::instance().scrapers().containsScraper(name.trimmed()) && mode == DialogMode::Add){
        errors << "Nazwa scrapera już istnieje.";
    }

    const QUrl parsedUrl(URL.trimmed());
    if (URL.trimmed().isEmpty() || !parsedUrl.isValid() || (parsedUrl.scheme() != "http" && parsedUrl.scheme() != "https")) {
        errors << "URL musi byc poprawnym adresem http/https.";
    }

    if (priceMaxPoints < 0) {
        errors << "Price Max Points nie moze byc ujemne.";
    }

    if (locZeroPenalty < 0) {
        errors << "Zero penalty nie moze byc ujemne.";
    }

    if (locPenalty < 0.0) {
        errors << "Wspolczynnik kary lokalizacji nie moze byc ujemny.";
    }

    if (price.isEmpty()) {
        errors << "Tabela progow cenowych nie moze byc pusta.";
    }

    for (int i = 0; i < price.size(); ++i) {
        if (price[i].min > price[i].max) {
            errors << QString("Wiersz progow cenowych %1 ma min > max.").arg(i + 1);
        }
    }

    if (accountScore.isEmpty()) {
        errors << "Tabela punktow za wiek konta nie moze byc pusta.";
    }

    if (details.isEmpty()) {
        errors << "Tabela szczegolow nie moze byc pusta.";
    }

    for (int i = 0; i < details.size(); ++i) {
        if (details[i].key.trimmed().isEmpty() || details[i].value.trimmed().isEmpty()) {
            errors << QString("Wiersz szczegolow %1 ma puste pole key/value.").arg(i + 1);
        }
    }





    return errors.isEmpty();
}


void AddScraperDialog::on_addDetailsRow_clicked()
{
    int row = ui->detailsTable->rowCount();
    ui->detailsTable->insertRow(row);
    ui->detailsTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);


}


void AddScraperDialog::on_removeDetailsRow_clicked()
{
    int rowCount = ui->detailsTable->rowCount();

    if (rowCount > 0) {
        ui->detailsTable->removeRow(rowCount - 1);
    }
    ui->detailsTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);


}


void AddScraperDialog::on_add_clicked()
{
    name = ui->name->text().trimmed();
    URL = ui->URL->text().trimmed();

    positiveKeywords.clear();

    QStringList posList =
        ui->keyWords->text()
            .split(",", Qt::SkipEmptyParts);

    for (QString s : posList) {
        positiveKeywords.append(
            s.trimmed().toLower()
            );
    }

    negativeKeywords.clear();

    QStringList negList =
        ui->negativeKeyWords->text()
            .split(",", Qt::SkipEmptyParts);

    for (QString s : negList) {
        negativeKeywords.append(
            s.trimmed().toLower()
            );
    }

    priceMaxPoints =
        ui->pricePoints->value();

    price.clear();

    int rows = ui->pricePenaltyTable->rowCount();

    for (int r = 0; r < rows; r++) {

        QTableWidgetItem *minItem =
            ui->pricePenaltyTable->item(r, 0);

        QTableWidgetItem *maxItem =
            ui->pricePenaltyTable->item(r, 1);

        QTableWidgetItem *pointsItem =
            ui->pricePenaltyTable->item(r, 2);

        if (!minItem || !maxItem || !pointsItem)
            continue;

        bool ok1, ok2, ok3;

        int min =
            minItem->text().toInt(&ok1);

        int max =
            maxItem->text().toInt(&ok2);

        int points =
            pointsItem->text().toInt(&ok3);

        if (ok1 && ok2 && ok3) {

            PricePoints p;

            p.min = min;
            p.max = max;
            p.points = points;

            price.append(p);
        }
    }

    details.clear();

    int dRows =
        ui->detailsTable->rowCount();

    for (int r = 0; r < dRows; r++) {

        auto keyItem =
            ui->detailsTable->item(r, 0);

        auto valueItem =
            ui->detailsTable->item(r, 1);

        auto pointsItem =
            ui->detailsTable->item(r, 2);

        if (!keyItem ||
            !valueItem ||
            !pointsItem)
            continue;

        bool ok;

        int points =
            pointsItem->text().toInt(&ok);

        if (!ok)
            continue;

        Detail d;

        d.key =
            keyItem->text().trimmed();

        d.value =
            valueItem->text().trimmed();

        d.points =
            points;

        details.append(d);
    }

    accountScore.clear();

    int aRows =
        ui->accountTable->rowCount();

    for (int r = 0; r < aRows; r++) {

        auto keyItem =
            ui->accountTable->item(r, 0);

        auto valueItem =
            ui->accountTable->item(r, 1);

        if (!keyItem || !valueItem)
            continue;

        bool ok1, ok2;

        int key =
            keyItem->text().toInt(&ok1);

        int points =
            valueItem->text().toInt(&ok2);

        if (ok1 && ok2) {

            accountScore.insert(
                key,
                points
                );
        }
    }

    positiveDesc.clear();

    QString posText =
        ui->positiveDesc
            ->toPlainText();

    QStringList lines =
        posText.split("\n",
                      Qt::SkipEmptyParts);

    for (QString line : lines) {

        QStringList parts =
            line.split("=");

        if (parts.size() != 2)
            continue;

        QStringList words =
            parts[0].split(",",
                           Qt::SkipEmptyParts);

        bool ok;

        int points =
            parts[1]
                .trimmed()
                .toInt(&ok);

        if (!ok)
            continue;

        for (QString w : words) {

            positiveDesc.insert(
                w.trimmed()
                    .toLower(),
                points
                );
        }
    }

    negativeDesc.clear();

    QString negText =
        ui->negativeDesc
            ->toPlainText();

    QStringList linesN =
        negText.split("\n",
                      Qt::SkipEmptyParts);

    for (QString line : linesN) {

        QStringList parts =
            line.split("=");

        if (parts.size() != 2)
            continue;

        QStringList words =
            parts[0].split(",",
                           Qt::SkipEmptyParts);

        bool ok;

        int points =
            parts[1]
                .trimmed()
                .toInt(&ok);

        if (!ok)
            continue;

        for (QString w : words) {

            negativeDesc.insert(
                w.trimmed()
                    .toLower(),
                points
                );
        }
    }

    locPenalty = ui->locPenalty->value();
    locZeroPenalty = ui->zeroPenalty->value();

    QStringList validationErrors;
    if (!validateInput(validationErrors)) {
        qWarning() << "AddScraperDialog: validation failed:" << validationErrors;
        QMessageBox::warning(
            this,
            "Niepoprawne dane",
            "Popraw dane formularza:\n- " + validationErrors.join("\n- ")
            );
        return;
    }


    processOffers();
}


void AddScraperDialog::on_pushButton_2_clicked()
{
    ui->stackedWidget->setCurrentWidget(ui->OLX);
}



ScraperConfig AddScraperDialog::getConfig()
{
    ScraperConfig config;

    config.name = name;
    config.URL = URL;
    config.enabled = true;
    config.Discordwebhook = ui->Dwebhook->text();
    config.minPointsToNotifications = ui->minPoints->text().toInt();
    config.negativeKeywords = negativeKeywords;
    config.positiveKeywords = positiveKeywords;
    config.priceMaxPoints = priceMaxPoints;
    config.price = price;
    config.details = details;
    config.accountScore = accountScore;
    config.negativeDesc = negativeDesc;
    config.positiveDesc = positiveDesc;
    config.locZeroPenalty = ui->zeroPenalty->value();
    config.locPenalty = ui->locPenalty->value();
    config.Gsheets = ui->Gsheets->text();
    config.usePrice = ui->usePriceCheck->isChecked();

    config.enabled = !ui->setOff->isChecked();

    return config;

}


void AddScraperDialog::on_accept_clicked()
{
    if (name.trimmed().isEmpty() || URL.trimmed().isEmpty()) {
        QMessageBox::warning(
            this,
            "Brak danych",
            "Najpierw kliknij 'Dodaj/Testuj', aby zweryfikowac dane scrapera."
            );
        qWarning() << "AddScraperDialog: reject accept() because required data is missing.";
        return;
    }

    this->accept();
}

void AddScraperDialog::clearAll()
{



    ui->name->clear();
    ui->URL->clear();
    ui->Dwebhook->clear();
    ui->keyWords->clear();
    ui->negativeKeyWords->clear();
    ui->Gsheets->clear();


    ui->minPoints->setValue(0);
    ui->pricePoints->setValue(0);

    ui->locPenalty->setValue(0.0);
    ui->zeroPenalty->setValue(0);


    ui->positiveDesc->clear();
    ui->negativeDesc->clear();


    ui->result->clear();


    ui->pricePenaltyTable->setRowCount(0);
    ui->detailsTable->setRowCount(0);
    ui->accountTable->setRowCount(0);


    ui->stackedWidget->setCurrentWidget(ui->OLX);

    ui->usePriceCheck->setCheckState(Qt::Unchecked);



    name.clear();
    URL.clear();

    positiveKeywords.clear();
    negativeKeywords.clear();

    positiveDesc.clear();
    negativeDesc.clear();

    price.clear();
    details.clear();
    accountScore.clear();

    prices.clear();

    output.clear();

    FUrl.clear();
    FTitle.clear();

    FPrice = 0;

    priceMaxPoints = 0;

    locPenalty = 0.0;
    locZeroPenalty = 0;



    this->setEnabled(true);

}


void AddScraperDialog::on_cancel_clicked()
{
    this->close();
}

