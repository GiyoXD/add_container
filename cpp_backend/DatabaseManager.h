#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include "DataRow.h"

class DatabaseManager : public QObject {
    Q_OBJECT
public:
    explicit DatabaseManager(const QString& dbPath, QObject *parent = nullptr);
    ~DatabaseManager();

    bool setupDatabase();
    bool existsLocally(const QString& bill, const QString& container, const QString& invoice);
    bool saveBatch(const QList<DataRow>& rows);
    bool deleteLocally(const QString& invoiceId);

    // Cache fetched sheet data
    bool saveSheetCache(const QString& sheetName, const QList<QList<CellData>>& rows);
    bool saveSheetCache(const QList<QList<CellData>>& rows);
    bool patchSheetCache(const QString& sheetName, const QList<int>& changedRows, const QList<QList<CellData>>& allRows, int newTotalRows);
    QList<QList<CellData>> loadSheetCache(const QString& sheetName = "2026");

private:
    QSqlDatabase m_db;
    QString m_dbPath;
};

#endif // DATABASEMANAGER_H
