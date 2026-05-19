#include "scraperconfig.h"
#include "qdir.h"
#include "qjsonarray.h"
#include "qjsondocument.h"
#include "qjsonobject.h"
#include "QFile"
#include "qfileinfo.h"
#include "qregularexpression.h"

ScraperConfig::ScraperConfig() {}

QJsonObject ScraperConfig::toJson() const
{
    QJsonObject obj;
    obj["name"] = name;
    obj["URL"] = URL;
    obj["discordWebHookUrl"] = Discordwebhook;
    obj["minPointsToNotifications"] = minPointsToNotifications;
    obj["priceMaxPoints"] = priceMaxPoints;
    obj["enabled"] = enabled;

    QJsonArray negWords;
    for (const auto &w : negativeKeywords) negWords.append(w);
    obj["negativeKeywords"] = negWords;

    QJsonArray posWords;
    for (const auto &w : positiveKeywords) posWords.append(w);
    obj["positiveKeywords"] = posWords;

    QJsonArray priceArray;
    for (const auto &p : price) {
        QJsonObject pObj;
        pObj["min"] = p.min;
        pObj["max"] = p.max;
        pObj["points"] = p.points;
        priceArray.append(pObj);
    }
    obj["price"] = priceArray;

    QJsonArray detailsArray;
    for (const auto &d : details) {
        QJsonObject dObj;
        dObj["key"] = d.key;
        dObj["value"] = d.value;
        dObj["points"] = d.points;
        detailsArray.append(dObj);
    }
    obj["details"] = detailsArray;

    QJsonObject accScoreObj;
    for (auto it = accountScore.begin(); it != accountScore.end(); ++it)
        accScoreObj[QString::number(it.key())] = it.value();
    obj["accountScore"] = accScoreObj;

    QJsonObject negDescObj;
    for (auto it = negativeDesc.begin(); it != negativeDesc.end(); ++it)
        negDescObj[it.key()] = it.value();
    obj["negativeDesc"] = negDescObj;

    QJsonObject posDescObj;
    for (auto it = positiveDesc.begin(); it != positiveDesc.end(); ++it)
        posDescObj[it.key()] = it.value();
    obj["positiveDesc"] = posDescObj;


    obj["locPenalty"] =  locPenalty;
    obj["locZeroPenalty"] = locZeroPenalty;

    obj["googleSheetsURL"] = Gsheets;

    obj["usePrice"] = usePrice;

    return obj;
}

bool ScraperConfig::saveToJson(const QString &filePath) const
{
    QDir().mkpath(QFileInfo(filePath).absolutePath());

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QJsonDocument doc(toJson());
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

bool ScraperConfig::save() const
{
    return saveToJson(filePathForName(name));
}

ScraperConfig ScraperConfig::fromJson(const QJsonObject &obj)
{
    ScraperConfig config;

    config.name = obj["name"].toString();
    config.URL = obj["URL"].toString();
    config.Discordwebhook = obj["discordWebHookUrl"].toString();
    config.minPointsToNotifications = obj["minPointsToNotifications"].toInt();
    config.enabled = obj["enabled"].toBool(true);
    config.priceMaxPoints = obj["priceMaxPoints"].toInt();

    for (const auto &v : obj["negativeKeywords"].toArray())
        config.negativeKeywords.append(v.toString());

    for (const auto &v : obj["positiveKeywords"].toArray())
        config.positiveKeywords.append(v.toString());

    for (const auto &v : obj["price"].toArray()) {
        QJsonObject pObj = v.toObject();
        PricePoints p;
        p.min = pObj["min"].toInt();
        p.max = pObj["max"].toInt();
        p.points = pObj["points"].toInt();
        config.price.append(p);
    }

    for (const auto &v : obj["details"].toArray()) {
        QJsonObject dObj = v.toObject();
        Detail d;
        d.key = dObj["key"].toString();
        d.value = dObj["value"].toString();
        d.points = dObj["points"].toInt();
        config.details.append(d);
    }

    QJsonObject accScoreObj = obj["accountScore"].toObject();
    for (auto it = accScoreObj.begin(); it != accScoreObj.end(); ++it)
        config.accountScore[it.key().toInt()] = it.value().toInt();

    QJsonObject negDescObj = obj["negativeDesc"].toObject();
    for (auto it = negDescObj.begin(); it != negDescObj.end(); ++it)
        config.negativeDesc[it.key()] = it.value().toInt();

    QJsonObject posDescObj = obj["positiveDesc"].toObject();
    for (auto it = posDescObj.begin(); it != posDescObj.end(); ++it)
        config.positiveDesc[it.key()] = it.value().toInt();

    config.locPenalty = obj["locPenalty"].toDouble();
    config.locZeroPenalty = obj["locZeroPenalty"].toInt();

    config.Gsheets = obj["googleSheetsURL"].toString();

    config.usePrice = obj["usePrice"].toBool();

    return config;
}

bool ScraperConfig::loadFromJson(const QString &filePath, ScraperConfig &config)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;

    const QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return false;

    config = fromJson(doc.object());
    return true;
}

QString ScraperConfig::storageDir()
{
    return "scrapers";
}

QString ScraperConfig::filePathForName(const QString &name)
{
    QString safeName = name;
    safeName.replace(" ", "_");
    safeName.remove(QRegularExpression("[^\\w\\d_-]"));

    return QString("%1/%2.json").arg(storageDir(), safeName);
}

bool ScraperConfig::removeSaved(const QString &name)
{
    const QString filePath = filePathForName(name);
    if (!QFile::exists(filePath)) return true;

    return QFile::remove(filePath);
}
