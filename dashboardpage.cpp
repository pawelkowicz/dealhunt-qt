#include "dashboardpage.h"
#include "qpainter.h"
#include "ui_dashboardpage.h"
#include <QGraphicsDropShadowEffect>
#include <QDate>

void DashboardPage::applyFloatingEffect(QWidget *widget)
{
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);

    shadow->setBlurRadius(30);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(0, 0, 0, 120));

    widget->setGraphicsEffect(shadow);
}




DashboardPage::DashboardPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DashboardPage)
{
    ui->setupUi(this);

    QColor iconColor("#D0D0E8");


    applyFloatingEffect(ui->statCardDeals);
    applyFloatingEffect(ui->statCardScrapers);
    applyFloatingEffect(ui->statCardTotal);
    applyFloatingEffect(ui->dealsCard);





    ui->latestDealsTable->setColumnCount(4);
    ui->latestDealsTable->setHorizontalHeaderLabels({"Wynik", "Tytuł", "Cena", "Akcja"});
    ui->latestDealsTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);


    ui->latestDealsTable->verticalHeader()->setVisible(false);

    QPixmap pix(":/icons/user-shape.png");

    QPixmap colored(pix.size());
    colored.fill(Qt::transparent);

    QPainter painter(&colored);
    painter.setCompositionMode(QPainter::CompositionMode_Source);
    painter.drawPixmap(0, 0, pix);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(colored.rect(), QColor("#D0D0E8"));
    painter.end();

    QPixmap scaled = colored.scaled(18, 18, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->userico->setPixmap(scaled);

    connect(&AppCore::instance().offers(),&OffersManager::offersUpdated,this,&DashboardPage::displayRecentHotDeals);
    connect(&AppCore::instance().offers(), &OffersManager::offersUpdated, this, [this](const QVector<Offer>&) {
        updateStats();
    });

    connect(&AppCore::instance().scrapers(), &ScrapersManager::scraperAdded, this, [this](Scraper*) {
        updateStats();
    });
    connect(&AppCore::instance().scrapers(), &ScrapersManager::scraperRemoved, this, [this](Scraper*) {
        updateStats();
    });
    connect(&AppCore::instance().scrapers(), &ScrapersManager::scraperUpdated, this, [this](Scraper*) {
        updateStats();
    });

    connect(ui->latestDealsTable, &QTableWidget::cellClicked, this, [this](int row, int col) {
        if(col == 3) {
            QString id = ui->latestDealsTable->item(row, col)->data(Qt::UserRole).toString();
            emit requestOfferDetails(id);
        }
    });

    displayRecentHotDeals(AppCore::instance().offers().getOffers());
    updateStats();

}

DashboardPage::~DashboardPage()
{
    delete ui;
}

void DashboardPage::displayRecentHotDeals(QVector<Offer> allOffers)
{

    ui->latestDealsTable->setRowCount(0);



        allOffers = AppCore::instance().offers().getOffers();



    QVector<Offer> hotDeals;
    for(const auto& o : allOffers) {
        if(o.score > 30 && !o.isIgnored) {
            hotDeals.append(o);
        }
    }


    std::sort(hotDeals.begin(), hotDeals.end(), [](const Offer& a, const Offer& b) {
        return a.date > b.date;
    });


    int limit = qMin(hotDeals.size(), 8);
    for(int i = 0; i < limit; ++i) {
        int row = ui->latestDealsTable->rowCount();
        ui->latestDealsTable->insertRow(row);


        QTableWidgetItem *scoreItem = new QTableWidgetItem(QString::number(hotDeals[i].score));
        scoreItem->setTextAlignment(Qt::AlignCenter);

        if(hotDeals[i].score >= 70) scoreItem->setForeground(QColor("#00FF7F"));
        else scoreItem->setForeground(QColor("#00A8FF"));
        ui->latestDealsTable->setItem(row, 0, scoreItem);


        ui->latestDealsTable->setItem(row, 1, new QTableWidgetItem(hotDeals[i].title));


        QTableWidgetItem *priceItem = new QTableWidgetItem(QString::number(hotDeals[i].price, 'f', 2) + " zł");
        priceItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        ui->latestDealsTable->setItem(row, 2, priceItem);


        QTableWidgetItem *linkItem = new QTableWidgetItem("Pokaż →");
        linkItem->setTextAlignment(Qt::AlignCenter);
        linkItem->setForeground(QColor("#00A8FF"));
        linkItem->setData(Qt::UserRole, hotDeals[i].id);


        QFont font = linkItem->font();
        font.setBold(true);
        linkItem->setFont(font);

        ui->latestDealsTable->setItem(row, 3, linkItem);
    }


    ui->latestDealsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->latestDealsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->latestDealsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    ui->latestDealsTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
}

void DashboardPage::updateStats()
{
    const QVector<Offer> allOffers = AppCore::instance().offers().getOffers();
    const QVector<Scraper*> allScrapers = AppCore::instance().scrapers().getScrapers();
    const QDate today = QDate::currentDate();

    int activeScrapers = 0;
    for (Scraper* scraper : allScrapers) {
        if (scraper && scraper->getConfig().enabled) {
            activeScrapers++;
        }
    }

    int todayOffers = 0;
    for (const Offer& offer : allOffers) {
        if (offer.date == today) {
            todayOffers++;
        }
    }

    ui->statCardScrapersNumber->setText(QString::number(activeScrapers));
    ui->statCardDealsNumber->setText(QString::number(todayOffers));
    ui->statCardTotalNumber->setText(QString::number(allOffers.size()));
}

void DashboardPage::setUserName(QString user)
{
    ui->user->setText(user);
}
