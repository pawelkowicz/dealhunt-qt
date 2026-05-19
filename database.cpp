#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>

Database::Database(QObject *parent) : QObject(parent)
{
    m_db = QSqlDatabase::addDatabase("QMYSQL");
    m_db.setHostName("localhost");
    m_db.setPort(3306);
    m_db.setDatabaseName("voting_system");
    m_db.setUserName("root");
    m_db.setPassword("");

    m_db.open();
}

Database::~Database()
{
    if(m_db.isOpen())
        m_db.close();
}

bool Database::openConnection(const QString &dbName)
{
    m_db.setDatabaseName(dbName);
    if(!m_db.open()){
        qDebug() << "Nie udało się otworzyć bazy:" << m_db.lastError().text();
        QMessageBox::critical(
            nullptr,
            "Błąd bazy danych",
            "Nie udało się otworzyć bazy:\n" + m_db.lastError().text()
            );
        return false;
    }
    return true;
}

bool Database::checkUserCredentials(const QString &username, const QString &password)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM admins WHERE username = :u AND password = :p");
    query.bindValue(":u", username);
    query.bindValue(":p", password);

    if(!query.exec()){
        qDebug() << "Błąd SQL:" << query.lastError().text();
        return false;
    }

    if(query.next() && query.value(0).toInt() > 0)
        return true;

    return false;
}
