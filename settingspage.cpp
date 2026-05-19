#include "settingspage.h"
#include "ui_settingspage.h"

#include "appcore.h"
#include <QCompleter>

SettingsPage::SettingsPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SettingsPage)
{
    ui->setupUi(this);

    ui->smallInterval->setValue(3);
    ui->smallPages->setValue(2);

    ui->mediumInterval->setValue(10);
    ui->mediumPages->setValue(5);

    ui->deepInterval->setValue(30);
    ui->deepPages->setValue(15);

    ui->maxParallel->setValue(5);

    ui->smallInterval->setAlignment(Qt::AlignCenter);
    ui->mediumInterval->setAlignment(Qt::AlignCenter);
    ui->deepInterval->setAlignment(Qt::AlignCenter);

    ui->smallPages->setAlignment(Qt::AlignCenter);
    ui->mediumPages->setAlignment(Qt::AlignCenter);
    ui->deepPages->setAlignment(Qt::AlignCenter);

    ui->maxParallel->setAlignment(Qt::AlignCenter);



    ui->citiesCB->setEditable(true);
    ui->citiesCB->completer()->setCompletionMode(QCompleter::PopupCompletion);
    ui->citiesCB->completer()->setFilterMode(Qt::MatchContains);

    QMap<QString, QPointF> citiesMap = AppCore::instance().getCities();



    QStringList cityNames = citiesMap.keys();


    ui->citiesCB->addItems(cityNames);

    loadSettings();
}

SettingsPage::~SettingsPage()
{
    delete ui;
}

void SettingsPage::loadSettings()
{
    auto &s = AppCore::instance().settings().data();

    ui->smallInterval->setValue(s.smallInterval);
    ui->smallPages->setValue(s.smallPages);

    ui->mediumInterval->setValue(s.mediumInterval);
    ui->mediumPages->setValue(s.mediumPages);

    ui->deepInterval->setValue(s.deepInterval);
    ui->deepPages->setValue(s.deepPages);

    ui->discordEnabled->setChecked(s.discordEnabled);
    ui->soundEnabled->setChecked(s.soundEnabled);

    ui->maxParallel->setValue(s.maxParallel);

    ui->citiesCB->setCurrentText(s.location);
}

void SettingsPage::on_saveBtn_clicked()
{
    auto &s = AppCore::instance().settings().data();

    s.smallInterval = ui->smallInterval->value();
    s.smallPages = ui->smallPages->value();

    s.mediumInterval = ui->mediumInterval->value();
    s.mediumPages = ui->mediumPages->value();

    s.deepInterval = ui->deepInterval->value();
    s.deepPages = ui->deepPages->value();

    s.discordEnabled = ui->discordEnabled->isChecked();
    s.soundEnabled = ui->soundEnabled->isChecked();

    s.maxParallel = ui->maxParallel->value();

    s.location = ui->citiesCB->currentText();

    AppCore::instance().settings().save();
}


void SettingsPage::on_clearOffersButton_clicked()
{
    AppCore::instance().offers().clearOffers();
}

