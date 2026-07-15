#include "databasemanager.h"
#include <QDebug>

bool DatabaseManager::connect(const QString& host, int port,
                               const QString& dbName,
                               const QString& user, const QString& password,
                               const QString& odbcDriver)
{
    if (QSqlDatabase::contains(kConnName)) {
        QSqlDatabase::database(kConnName).close();
        QSqlDatabase::removeDatabase(kConnName);
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC", kConnName);

    // 构造 ODBC 连接字符串
    QString connStr = QString(
        "DRIVER={%1};"
        "SERVER=%2;"
        "PORT=%3;"
        "DATABASE=%4;"
        "UID=%5;"
        "PWD=%6;"
        "CHARSET=utf8mb4;"
        "OPTION=3;"
    ).arg(odbcDriver, host, QString::number(port), dbName, user, password);

    db.setDatabaseName(connStr);

    if (!db.open()) {
        qWarning() << "[DB] ODBC 连接失败:" << db.lastError().text();
        return false;
    }
    qDebug() << "[DB] ODBC 连接成功，数据库:" << dbName;
    return true;
}

bool DatabaseManager::connect(const QString &host, int port,
                              const QString &dbName,
                              const QString &user, const QString &password)
{
    if (!QSqlDatabase::isDriverAvailable("QMYSQL")) {
        qWarning() << "[DB] QMYSQL 驱动不可用，可用驱动:" << QSqlDatabase::drivers();
        return false;
    }

    if (QSqlDatabase::contains(kConnName)) {
        QSqlDatabase::database(kConnName).close();
        QSqlDatabase::removeDatabase(kConnName);
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL", kConnName);
    db.setHostName(host);
    db.setPort(port);
    db.setDatabaseName(dbName);
    db.setUserName(user);
    db.setPassword(password);

    if (!db.open()) {
        qWarning() << "[DB] QMYSQL 连接失败:" << db.lastError().text();
        return false;
    }

    QSqlQuery q(db);
    if (!q.exec("SET NAMES utf8mb4")) {
        qWarning() << "[DB] 设置字符集失败:" << q.lastError().text();
    }

    qDebug() << "[DB] QMYSQL 连接成功，数据库:" << dbName;
    return true;
}

void DatabaseManager::close()
{
    QSqlDatabase db = QSqlDatabase::database(kConnName);
    if (db.isOpen())
    {
        db.close();
    }

    QSqlDatabase::removeDatabase(kConnName);
}

bool DatabaseManager::isConnected()
{
    QSqlDatabase db = QSqlDatabase::database(kConnName, false);
    return db.isValid() && db.isOpen();
}

QString DatabaseManager::lastError()
{
    return QSqlDatabase::database(kConnName, false).lastError().text();
}

QSqlDatabase DatabaseManager::database()
{
    return QSqlDatabase::database(kConnName);
}

bool DatabaseManager::authenticatePartyA(const QString& username, const QString& password)
{
    if (!isConnected()) return false;
    QSqlQuery q(database());
    q.prepare("SELECT id FROM party_a WHERE username = :u AND password = :p LIMIT 1");
    q.bindValue(":u", username);
    q.bindValue(":p", password);
    return q.exec() && q.next();
}

bool DatabaseManager::authenticatePartyB(const QString& username, const QString& password)
{
    if (!isConnected()) return false;
    QSqlQuery q(database());
    q.prepare("SELECT id FROM party_b WHERE username = :u AND password = :p LIMIT 1");
    q.bindValue(":u", username);
    q.bindValue(":p", password);
    return q.exec() && q.next();
}
