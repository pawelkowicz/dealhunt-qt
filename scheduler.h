#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <QObject>
#include <QTimer>

class Scheduler : public QObject
{
    Q_OBJECT

public:

    explicit Scheduler(
        QObject *parent = nullptr
        );

    void setIntervalSeconds(
        int seconds
        );

    void start();

    void stop();

    void init();

    QTimer *smallTimer;
    QTimer *mediumTimer;
    QTimer *deepTimer;


    QTimer *checkForOldTimer;

signals:

    void trigger();

private:

    QTimer timer;

};

#endif
