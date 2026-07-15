#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QString>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

class DatabaseManager
{
public:
    // 通过 QODBC 连接 MySQL，失败返回 false（需传入 6 个参数，与 QMYSQL 5 参数重载区分）
    // odbcDriver 示例：
    //   "MySQL ODBC 8.0 Unicode Driver"
    //   "MySQL ODBC 8.0 ANSI Driver"
    //   "MySQL ODBC 5.3 Unicode Driver"
    static bool connect(const QString& host,
                        int            port,
                        const QString& dbName,
                        const QString& user,
                        const QString& password,
                        const QString& odbcDriver);

    // 通过 QMYSQL 连接 MySQL（5 参数，与 ODBC 6 参数重载区分）
    static bool connect(const QString& host,
                        int            port,
                        const QString& dbName,
                        const QString& user,
                        const QString& password);

    static void close();
    static bool isConnected();
    static QString lastError();

    // 认证：成功返回 true
    static bool authenticatePartyA(const QString& username, const QString& password);
    static bool authenticatePartyB(const QString& username, const QString& password);

    // 获取命名连接，供各 Widget 直接使用 QSqlQuery
    static QSqlDatabase database();

    static constexpr const char* kConnName = "ias_main";
};

#endif // DATABASEMANAGER_H
