#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QString>

class Database : public QObject
{
    Q_OBJECT
public:
    Database(QObject *parent = nullptr);
    ~Database();

    bool openConnection(const QString &dbName);
    bool checkUserCredentials(const QString &username, const QString &password);

private:
    QSqlDatabase m_db;
};

#endif
