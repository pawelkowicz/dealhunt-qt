#ifndef STRUCTS_H
#define STRUCTS_H

#include "qdebug.h"
#include <QVector>
#include <QList>

struct PricePoints {
    int min;
    int max;
    int points = 0;








    bool contains(double wartosc, double mediana) const {
        double minCalc = min * mediana / 100.0;
        double maxCalc = max * mediana / 100.0;

        bool result = (wartosc >= minCalc && wartosc <= maxCalc);








        return result;
    }

    bool containsPrice(double wartosc) const {
        bool result = (wartosc >= min && wartosc <= max);







        return result;
    }
};

struct Detail {
    QString key;
    QString value;
    int points = 0;
};

struct Settings
{
    int smallInterval = 3;
    int smallPages = 2;

    int mediumInterval = 10;
    int mediumPages = 5;

    int deepInterval = 30;
    int deepPages = 15;

    int maxParallel = 5;

    bool discordEnabled = true;
    bool soundEnabled = true;

    QString location = "warszawa-mazowieckie";
};

#endif
