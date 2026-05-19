QT       += core gui sql network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17


SOURCES += \
    addscraperdialog.cpp \
    appcore.cpp \
    dashboardpage.cpp \
    database.cpp \
    googlesheetsclient.cpp \
    imageviewer.cpp \
    loginpage.cpp \
    main.cpp \
    mainwindow.cpp \
    offer.cpp \
    offersmanager.cpp \
    offerspage.cpp \
    olxscraper.cpp \
    scheduler.cpp \
    scraper.cpp \
    scrapercard.cpp \
    scraperconfig.cpp \
    scraperpage.cpp \
    scrapersmanager.cpp \
    settingsmanager.cpp \
    settingspage.cpp

HEADERS += \
    addscraperdialog.h \
    appcore.h \
    dashboardpage.h \
    database.h \
    googlesheetsclient.h \
    imageviewer.h \
    loginpage.h \
    mainwindow.h \
    offer.h \
    offersmanager.h \
    offerspage.h \
    olxscraper.h \
    scheduler.h \
    scraper.h \
    scrapercard.h \
    scraperconfig.h \
    scraperpage.h \
    scrapersmanager.h \
    settingsmanager.h \
    settingspage.h \
    structs.h

FORMS += \
    addscraperdialog.ui \
    dashboardpage.ui \
    loginpage.ui \
    mainwindow.ui \
    offerspage.ui \
    scrapercard.ui \
    scraperpage.ui \
    settingspage.ui

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
