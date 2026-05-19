#include "appcore.h"
#include "mainwindow.h"

#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QMutex>
#include <QMutexLocker>
#include <QStandardPaths>
#include <QTextStream>
#include <cstdio>
#include <cstdlib>
#include <exception>

namespace {

QFile *gLogFile = nullptr;
QMutex gLogMutex;

void fileMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Q_UNUSED(context);

    const char *level = "INFO";
    switch (type) {
    case QtDebugMsg: level = "DEBUG"; break;
    case QtInfoMsg: level = "INFO"; break;
    case QtWarningMsg: level = "WARN"; break;
    case QtCriticalMsg: level = "CRITICAL"; break;
    case QtFatalMsg: level = "FATAL"; break;
    }

    const QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    const QString line = QString("[%1] [%2] %3").arg(timestamp, level, msg);

    {
        QMutexLocker locker(&gLogMutex);
        if (gLogFile && gLogFile->isOpen()) {
            QTextStream stream(gLogFile);
            stream << line << Qt::endl;

            gLogFile->flush();
        }
    }

    fprintf(stderr, "%s\n", line.toLocal8Bit().constData());

    if (type == QtFatalMsg) {
        abort();
    }
}

void setupLogging()
{
    const QString logDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(logDir);
    const QString logPath = logDir + "/dealhunt.log";

    gLogFile = new QFile(logPath);
    if (!gLogFile->open(QIODevice::Append | QIODevice::Text)) {
        delete gLogFile;
        gLogFile = nullptr;
        return;
    }



}

}

int main(int argc, char *argv[])
{
    setupLogging();

    try {
        QApplication a(argc, argv);
        MainWindow w;
        w.show();

        AppCore &core = AppCore::instance();

        core.scrapers().loadAllScrapers();
        core.scheduler().init();

        return a.exec();
    } catch (const std::exception &e) {
        qCritical() << "Unhandled std::exception in main:" << e.what();
    } catch (...) {
        qCritical() << "Unhandled unknown exception in main.";
    }

    return EXIT_FAILURE;
}
