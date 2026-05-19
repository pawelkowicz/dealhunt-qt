#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include "qobject.h"
#include "structs.h"

class SettingsManager: QObject
{
    Q_OBJECT
public:

    SettingsManager();

    Settings& data();

    void load();
    void save();

private:

    Settings settings;

signals:


};
#endif
