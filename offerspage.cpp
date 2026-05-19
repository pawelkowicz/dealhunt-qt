#include "offerspage.h"
#include "imageviewer.h"
#include "qdialog.h"
#include "qnetworkreply.h"
#include "qspinbox.h"
#include "ui_offerspage.h"
#include "appcore.h"
#include "scrapersmanager.h"
#include <QStyledItemDelegate>




class PriceDelegate : public QStyledItemDelegate
{
public:
    explicit PriceDelegate(QObject *parent = nullptr)
        : QStyledItemDelegate(parent) {}

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override
    {

        double currentPrice = index.data(Qt::EditRole).toDouble();
        QVariant oldPriceVar = index.data(Qt::UserRole + 1);

        QString text = QString::number(currentPrice, 'f', 2) + " zł";
        QStyleOptionViewItem opt = option;
        initStyleOption(&opt, index);

        if (oldPriceVar.isValid()) {
            double oldPrice = oldPriceVar.toDouble();
            if (qAbs(currentPrice - oldPrice) > 0.01) {
                if (currentPrice < oldPrice) {
                    text += " ↓";
                    opt.palette.setColor(QPalette::Text, QColor("#00FF7F"));
                    opt.palette.setColor(QPalette::HighlightedText, QColor("#00FF7F"));
                } else {
                    text += " ↑";
                    opt.palette.setColor(QPalette::Text, QColor("#E94560"));
                    opt.palette.setColor(QPalette::HighlightedText, QColor("#E94560"));
                }
            }
        }


        opt.text = text;
        QApplication::style()->drawControl(QStyle::CE_ItemViewItem, &opt, painter);
    }


    bool helpEvent(QHelpEvent *event, QAbstractItemView *view,
                   const QStyleOptionViewItem &option, const QModelIndex &index) override
    {
        QVariant oldPriceVar = index.data(Qt::UserRole + 1);
        if (oldPriceVar.isValid()) {
            double oldPrice = oldPriceVar.toDouble();
            double currentPrice = index.data(Qt::EditRole).toDouble();
            view->setToolTip(QString("Poprzednia cena: %1 zł\nZmiana: %2 zł")
                                 .arg(oldPrice, 0, 'f', 2)
                                 .arg(currentPrice - oldPrice, 0, 'f', 2));
        }
        return QStyledItemDelegate::helpEvent(event, view, option, index);
    }
};

OffersPage::OffersPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::OffersPage)
{
    ui->setupUi(this);

    ui->dealsTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->dealsTable->horizontalHeader()
        ->setSectionResizeMode(0, QHeaderView::Stretch);

    ui->dealsTable->horizontalHeader()
        ->setSectionResizeMode(1, QHeaderView::Stretch);

    ui->dealsTable->horizontalHeader()
        ->setSectionResizeMode(2, QHeaderView::Stretch);

    ui->dealsTable->horizontalHeader()
        ->setSectionResizeMode(3, QHeaderView::Stretch);
    ui->dealsTable->horizontalHeader()
        ->setSectionResizeMode(4, QHeaderView::Stretch);


    ui->dealsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);


    ui->dealsTable->setSelectionBehavior(QAbstractItemView::SelectRows);


    ui->dealsTable->setSelectionMode(QAbstractItemView::SingleSelection);


    ui->dealsTable->setFocusPolicy(Qt::NoFocus);

    ui->detailsPanel->hide();
    connect(ui->dealsTable, &QTableWidget::itemClicked, this, &OffersPage::on_dealsTable_itemClicked);

    connect(&AppCore::instance().offers(),&OffersManager::offersUpdated,this,&OffersPage::addOffers);

    connect(&AppCore::instance().offers(),&OffersManager::offerCleard,this,&OffersPage::clearOffers);

    AppCore::instance().offers().loadOffers();

    ui->dealsTable->verticalHeader()
        ->setSectionResizeMode(QHeaderView::ResizeToContents);

    ui->dealsTable->setWordWrap(true);



    connect(ui->searchInput, &QLineEdit::textChanged, this, &OffersPage::filterTable);

    connect(ui->dealsTable, &QTableWidget::cellClicked, this, [this](int row, int column) {
        if (column == 6) {

            QString offerId = ui->dealsTable->item(row, 0)->data(Qt::UserRole + 5).toString();


            AppCore::instance().offers().toggleFavorite(offerId);


            QTableWidgetItem *favItem = ui->dealsTable->item(row, 6);
            bool nowFav = favItem->data(Qt::UserRole + 6).toBool();

            favItem->setData(Qt::UserRole + 6, !nowFav);
            favItem->setText(!nowFav ? "★" : "☆");
            favItem->setForeground(!nowFav ? Qt::yellow : Qt::gray);
        }
    });


    ui->dealsTable->setAlternatingRowColors(true);

    ui->dealsTable->setItemDelegateForColumn(2, new PriceDelegate(this));


}

bool OffersPage::eventFilter(QObject *obj, QEvent *event)
{

    if (event->type() == QEvent::MouseButtonPress) {


        QLabel *clickedLabel = qobject_cast<QLabel*>(obj);


        if (clickedLabel) {
            QString url = clickedLabel->property("imageUrl").toString();

            if (!url.isEmpty()) {

                ImageViewer *viewer = new ImageViewer(this);
                viewer->setAttribute(Qt::WA_DeleteOnClose);
                viewer->showImageFromUrl(QUrl(url));

                return true;
            }
        }
    }

    return QWidget::eventFilter(obj, event);
}

void OffersPage::filterTable(const QString &text) {

    for (int i = 0; i < ui->dealsTable->rowCount(); ++i) {
        bool match = false;


        QString title = ui->dealsTable->item(i, 1)->text().toLower();
        QString seller = ui->dealsTable->item(i, 3)->text().toLower();
        QString searchPhrase = text.toLower();

        QString id = ui->dealsTable->item(i, 0)->data(Qt::UserRole + 5).toString().toLower();

        if (title.contains(searchPhrase) || seller.contains(searchPhrase) || id.contains(searchPhrase)) {
            match = true;
        }

        QString scraper =
            ui->dealsTable->item(i, 0)
                ->data(Qt::UserRole + 6)
                .toString();

        bool scraperVisible = true;

        if (scraperBoxes.contains(scraper)) {

            scraperVisible =
                scraperBoxes[scraper]->isChecked();
        }

        if (!scraperVisible)
            match = false;



        ui->dealsTable->setRowHidden(i, !match);
    }
}

void OffersPage::addScraperFilter(const QString &scraperName)
{
    if (scraperBoxes.contains(scraperName))
        return;

    QCheckBox *box = new QCheckBox(scraperName);

    box->setChecked(true);

    ui->filtersWidget->addWidget(box);

    scraperBoxes[scraperName] = box;

    connect(box, &QCheckBox::toggled,
            this, [this]() {
                filterTable(ui->searchInput->text());
            });
}

void OffersPage::refreshScraperFilters()
{
    QSet<QString> existingScrapers;


    for (int i = 0; i < ui->dealsTable->rowCount(); ++i) {

        QString scraper =
            ui->dealsTable->item(i, 0)
                ->data(Qt::UserRole + 6)
                .toString();

        existingScrapers.insert(scraper);
    }



    QList<QString> toRemove;

    for (auto it = scraperBoxes.begin();
         it != scraperBoxes.end(); ++it)
    {
        if (!existingScrapers.contains(it.key())) {

            delete it.value();

            toRemove.append(it.key());
        }
    }

    for (const QString &key : toRemove) {
        scraperBoxes.remove(key);
    }



    for (const QString &scraper : existingScrapers) {

        if (!scraperBoxes.contains(scraper)) {

            QCheckBox *box =
                new QCheckBox(scraper);

            box->setChecked(true);

            ui->filtersWidget->addWidget(box);

            scraperBoxes[scraper] = box;

            connect(box, &QCheckBox::toggled,
                    this, [this]() {
                        filterTable(ui->searchInput->text());
                    });
        }
    }
}
#include <QScrollBar>

void OffersPage::adjustScrollAreaHeight()
{
    QLayout *layout = ui->imagesScroll->widget()->layout();
    if (!layout || layout->count() == 0) {
        ui->imagesScroll->setFixedHeight(0);
        return;
    }



    int contentHeight = 150 + layout->contentsMargins().top() + layout->contentsMargins().bottom();



    int totalWidth = 0;
    for (int i = 0; i < layout->count(); ++i) {
        if (layout->itemAt(i)->widget() && layout->itemAt(i)->widget()->isVisible()) {
            totalWidth += layout->itemAt(i)->widget()->width() + layout->spacing();
        }
    }

    if (totalWidth > ui->imagesScroll->width()) {
        contentHeight += ui->imagesScroll->horizontalScrollBar()->height() + 5;
    }


    ui->imagesScroll->setFixedHeight(contentHeight);
}



























void OffersPage::on_dealsTable_itemClicked(QTableWidgetItem *item)
{

    int row = item->row();

    int totalWidth = ui->splitter->width();


    int tableWidth = (totalWidth * 2) / 3;
    int detailsWidth = totalWidth - tableWidth;


    QList<int> sizes;
    sizes << tableWidth;
    sizes << detailsWidth;
    ui->splitter->setSizes(sizes);


    QTableWidgetItem *firstItem = ui->dealsTable->item(row, 0);

    if (!firstItem) return;


    QString url = firstItem->data(Qt::UserRole).toString();
    QString desc = firstItem->data(Qt::UserRole + 1).toString();
    QString detPts = firstItem->data(Qt::UserRole + 2).toString();
    QString descPts = firstItem->data(Qt::UserRole + 3).toString();
    QString accPts = firstItem->data(Qt::UserRole + 4).toString();
    QString id = firstItem->data(Qt::UserRole + 5).toString();
    QString scNam = firstItem->data(Qt::UserRole + 6).toString();
    QString dist = firstItem->data(Qt::UserRole + 8).toString();



    ui->detailsTitle->setText("Szczegółowa Analiza");


    QString html = QString(
                       "<div style='background-color: rgba(0, 168, 255, 0.1); padding: 10px; border-radius: 5px;'>"
                       "<b style='color:#00A8FF;'>PUNKTACJA:</b><br>"
                       "• ID: %5 z scrapera: %6<br><br>"
                       "• Parametry:<br>%1<br>"
                       "• Opis:<br>%2<br>"
                       "• Konto:<br>%3<br>"
                       "• Dystans:<br>%7"

                       "<br>"
                       "</div>"
                       "<div>"
                       "<b style='color:#00A8FF;'>PEŁNY OPIS:</b><br>"
                       "<div style='color:#A0A0C0; font-size:12px;'>%4</div></div>"
                       ).arg(detPts.isEmpty() ? "0" : detPts,
                            descPts.isEmpty() ? "0" : descPts,
                            accPts.isEmpty() ? "0" : accPts,
                            desc.isEmpty() ? "Brak opisu" : desc,
                            id.isEmpty() ? "Brak ID" : id,
                            scNam.isEmpty() ? "Brak nazwy" : scNam,
                            dist);

    ui->scoreBreakdown->setHtml(html);


    ui->openLinkBtn->setProperty("url_to_open", url);
    ui->ignore->setProperty("id", id);
    ui->ignore->setProperty("row", row);



    QVector <QString> images = firstItem->data(Qt::UserRole + 10).toStringList();





























    QLayout *layout = ui->imagesScroll->widget()->layout();
    QLayoutItem *child;
    while ((child = layout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            child->widget()->deleteLater();
        }
        delete child;
    }

    for (const QString &imageUrl : images) {
        if (imageUrl.isEmpty()) continue;


        QLabel *imgLabel = new QLabel(this);
        imgLabel->setFixedSize(150, 150);
        imgLabel->setScaledContents(false);
        imgLabel->setAlignment(Qt::AlignCenter);
        imgLabel->setStyleSheet("border: 1px solid #333; background: #222;");
        imgLabel->setText("...");
        imgLabel->setCursor(Qt::PointingHandCursor);


        imgLabel->setProperty("imageUrl", imageUrl);
        imgLabel->installEventFilter(this);


        layout->addWidget(imgLabel);


        QNetworkAccessManager* manager = new QNetworkAccessManager(imgLabel);

        connect(manager, &QNetworkAccessManager::finished, this, [imgLabel, imageUrl](QNetworkReply* reply) {
            if (reply->error() == QNetworkReply::NoError) {
                QPixmap pix;
                if (pix.loadFromData(reply->readAll())) {
                    imgLabel->setPixmap(pix.scaled(imgLabel->size(),
                                                   Qt::KeepAspectRatio,
                                                   Qt::SmoothTransformation));
                }
            } else {
                imgLabel->setText("Błąd");
            }
            reply->deleteLater();
        });

        manager->get(QNetworkRequest(QUrl(imageUrl)));
    }


    if (ui->detailsPanel->isHidden()) {
        ui->detailsPanel->show();
    }

    ui->imagesScroll->widget()->updateGeometry();


    adjustScrollAreaHeight();
}




void OffersPage::addOfferToTable(const Offer& offer) {



    int row = ui->dealsTable->rowCount();
    ui->dealsTable->insertRow(row);


    QTableWidgetItem *scoreItem = new QTableWidgetItem();
    scoreItem->setData(Qt::EditRole, offer.score);
    scoreItem->setTextAlignment(Qt::AlignCenter);

    if (offer.score >= 80) scoreItem->setForeground(QColor("#00FF7F"));
    else if (offer.score >= 50) scoreItem->setForeground(QColor("#00A8FF"));

    QString tooltip = QString("Cena: %1\nOpis: %2\nKonto: %3")
                          .arg(offer.priceScore)
                          .arg(offer.descriptionPoints)
                          .arg(offer.accountPoints);
    scoreItem->setToolTip(tooltip);


    scoreItem->setData(Qt::UserRole, offer.url);
    scoreItem->setData(Qt::UserRole + 1, offer.description);
    scoreItem->setData(Qt::UserRole + 2, offer.detailsPoints);
    scoreItem->setData(Qt::UserRole + 3, offer.descriptionPoints);
    scoreItem->setData(Qt::UserRole + 4, offer.accountPoints);

    scoreItem->setData(Qt::UserRole + 5, offer.id);
    scoreItem->setData(Qt::UserRole + 6, offer.scraperName);

    scoreItem->setData(Qt::UserRole + 8, offer.distPoints);
    scoreItem->setData(Qt::UserRole + 9, offer.date);
    scoreItem->setData(Qt::UserRole + 10, offer.imageUrls);

    ui->dealsTable->setItem(row, 0, scoreItem);


    ui->dealsTable->setItem(row, 1, new QTableWidgetItem(offer.title));













    QTableWidgetItem *priceItem = new QTableWidgetItem();


    priceItem->setData(Qt::EditRole, offer.price);


    if (!offer.priceHistory.isEmpty()) {
        priceItem->setData(Qt::UserRole + 1, offer.priceHistory.last());
    }

    ui->dealsTable->setItem(row, 2, priceItem);




    QTableWidgetItem *accountItem = new QTableWidgetItem();
    int months = offer.sellerAccountAgeMonths;
    accountItem->setData(Qt::EditRole, months);

    QString display = (months <= 0) ? "Nowe" : QString("%1 msc").arg(months);
    if (months <= 0) accountItem->setForeground(QColor("#E94560"));
    else accountItem->setForeground(QColor("#D0D0E8"));


    accountItem->setTextAlignment(Qt::AlignCenter);
    ui->dealsTable->setItem(row, 3, accountItem);


    ui->dealsTable->setItem(row, 4, new QTableWidgetItem(offer.location));

    ui->dealsTable->setItem(row, 5, new QTableWidgetItem(offer.adDate.toString("dd.MM.yyyy")));



    QString starIcon = offer.isFav ? "★" : "☆";
    QColor starColor = offer.isFav ? Qt::yellow : Qt::gray;

    QTableWidgetItem *favItem = new QTableWidgetItem(starIcon);
    favItem->setTextAlignment(Qt::AlignCenter);
    favItem->setForeground(starColor);


    favItem->setData(Qt::UserRole + 7, offer.isFav);

    ui->dealsTable->setItem(row, 6, favItem);
}

void OffersPage::addOffers(QVector<Offer> offers)
{
    ui->dealsTable->setSortingEnabled(false);
    ui->dealsTable->model()->layoutChanged();
    qDebug() << offers.size();

    for(auto e: offers){
        if (e.isIgnored) continue;
        addOfferToTable(e);
    }

    ui->dealsTable->model()->layoutChanged();
    ui->dealsTable->setSortingEnabled(true);




    ui->dealsTable->sortItems(0, Qt::DescendingOrder);

    refreshScraperFilters();
}

void OffersPage::clearOffers(){
    ui->dealsTable->setRowCount(0);

    refreshScraperFilters();
}

#include <QDesktopServices>

OffersPage::~OffersPage()
{
    delete ui;
}

void OffersPage::on_openLinkBtn_clicked()
{
    QString url = ui->openLinkBtn->property("url_to_open").toString();

    if (!url.isEmpty()) {
        QDesktopServices::openUrl(QUrl(url));
    }
}


void OffersPage::on_refreshBtn_clicked()
{



    AppCore::instance().scrapers().runAll();

}


void OffersPage::on_ignore_clicked()
{
    QString id = ui->ignore->property("id").toString();

    if (!id.isEmpty()) {
        AppCore::instance().offers().ignoreOffer(id);
    }

    for (int i = 0; i < ui->dealsTable->rowCount(); ++i) {
        if (ui->dealsTable->item(i, 0)->data(Qt::UserRole + 5).toString() == id) {
            ui->dealsTable->setRowHidden(i, true);
            break;
        }
    }

    ui->detailsPanel->hide();
}

void OffersPage::setSearchTerm(const QString &id)
{
    ui->searchInput->setText(id);


    for(int i = 0; i < ui->dealsTable->rowCount(); ++i) {
        if(ui->dealsTable->item(i, 0)->data(Qt::UserRole + 5).toString() == id) {
            ui->dealsTable->selectRow(i);


            on_dealsTable_itemClicked(ui->dealsTable->item(i, 0));
            break;
        }
    }
}











































