#ifndef ADDSCRAPERDIALOG_H
#define ADDSCRAPERDIALOG_H

#include "scraperconfig.h"
#include <QDialog>
#include <QDate>
#include <QNetworkRequest>
#include <QNetworkReply>
#include "structs.h"

namespace Ui {
class AddScraperDialog;
}

enum class DialogMode {
    Add,
    Edit
};

class AddScraperDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddScraperDialog(QWidget *parent = nullptr);
    explicit AddScraperDialog(const ScraperConfig &config, QWidget *parent = nullptr);
    ~AddScraperDialog();

    QString name;
    QString URL;
    QVector<QString> negativeKeywords;
    QVector<QString> positiveKeywords;

    int priceMaxPoints;

    int locZeroPenalty;
    double locPenalty;


    QVector <PricePoints> price;


    QVector <Detail> details;

    QMap<int, int> accountScore;

    QHash<QString, int> negativeDesc;
    QHash<QString, int> positiveDesc;

    void processDetails();

    void processOffers();

    QVector <double> prices;
    QString FUrl;
    double FPrice;
    QString FTitle;

    QNetworkAccessManager *manager;

    double median(QVector<double> prices);

    QString output;

    ScraperConfig getConfig();

    void clearAll();



private slots:
    void on_addDetailsRow_clicked();

    void on_removeDetailsRow_clicked();

    void on_add_clicked();



    void on_pushButton_2_clicked();

    void on_accept_clicked();




    void on_cancel_clicked();

private:

    void loadConfig(const ScraperConfig &config);
    bool validateInput(QStringList &errors) const;

    DialogMode mode = DialogMode::Add;
    Ui::AddScraperDialog *ui;
};

#endif
