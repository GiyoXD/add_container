#ifndef GOOGLESHEETSCLIENT_H
#define GOOGLESHEETSCLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QStringList>
#include <QColor>
#include <QMap>
#include "DataRow.h"

class GoogleSheetsClient : public QObject {
    Q_OBJECT
public:
    enum class PendingAction { None, Append, Fetch, FetchValues, FetchRowColors, UpdateCell, DeleteContainerRow };

    explicit GoogleSheetsClient(const QString& serviceAccountData, const QString& spreadsheetId, QObject *parent = nullptr);
    void setSpreadsheetId(const QString& id) { m_spreadsheetId = id; }
    void setServiceAccountData(const QString& data) { m_serviceAccountData = data; m_accessToken.clear(); }
    void appendRows(const QList<DataRow>& rows);
    void fetchSheetData(const QString& range);
    void fetchSheetData(const QString& sheetName, const QString& range);
    void fetchSheetValues(const QString& sheetName, const QString& range);
    void fetchRowColors(const QString& sheetName, const QStringList& ranges);
    void updateCell(const QString& range, const QString& value);
    void deleteContainerRow(const QString& invoiceId);

signals:
    void finished();
    void dataFetched(const QString& sheetName, const QList<QList<CellData>>& rows);
    void dataFetched(const QList<QList<CellData>>& rows);
    void valuesFetched(const QString& sheetName, const QList<QStringList>& valueRows);
    void colorsFetched(const QString& sheetName, const QMap<int, QList<QColor>>& rowColors);
    void error(const QString& message);
    void statusUpdate(const QString& status);

private slots:
    void onTokenReceived();
    void onAppendFinished();
    void onFetchFinished();
    void onValuesFetchFinished();
    void onRowColorsFetchFinished();
    void onDeleteMetadataReceived();
    void onDeleteRowsFetched();
    void onDeleteFinished();

private:
    QString m_serviceAccountData;
    QString m_spreadsheetId;
    QString m_accessToken;
    QNetworkAccessManager *m_networkManager;
    QList<DataRow> m_pendingRows;
    QString m_pendingFetchSheetName;
    QString m_pendingFetchRange;
    QStringList m_pendingColorRanges;
    QString m_pendingUpdateRange;
    QString m_pendingUpdateValue;
    QString m_pendingDeleteInvoiceId;
    int m_deleteContainerSheetId;
    PendingAction m_pendingAction = PendingAction::None;

    void requestAccessToken();
    QString createJwt();
    QString base64UrlEncode(const QByteArray& data);
    void executePendingAction();
};

#endif // GOOGLESHEETSCLIENT_H
