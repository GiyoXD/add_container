#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QFrame>
#include <QGridLayout>
#include <QStackedWidget>
#include <QAction>
#include <QVector>
#include <QElapsedTimer>
#include <QMap>
#include "GeminiClient.h"
#include "GoogleSheetsClient.h"
#include "DatabaseManager.h"
#include "UiComponents.h"

struct SheetTabInfo {
    QString sheetName;          // "2026" or "LOCAL  SUPPLY"
    QString tabTitle;           // "2026" or "LOCAL SUPPLY"
    QString fetchRange;         // "2026!A:M" or "'LOCAL  SUPPLY'!A:J"
    QString lastColLetter;      // "M" for 2026, "J" for LOCAL SUPPLY
    int crossColumnIndex = 0;   // 8 for 2026, 5 for LOCAL SUPPLY
    QString crossColumnLetter;  // "G" for 2026, "J" for LOCAL SUPPLY
    QList<QList<CellData>> cachedRows;
    QList<int> pendingColorRows;
    QElapsedTimer fetchTimer;

    QPushButton *navBtn = nullptr;
    QPushButton *fetchBtn = nullptr;
    QLineEdit *filterEdit = nullptr;
    QAction *searchAction = nullptr;
    QLabel *rowCountLabel = nullptr;
    HoverTableView *tableView = nullptr;
    LogisticsTableDelegate *tableDelegate = nullptr;
    QStandardItemModel *tableModel = nullptr;
    QSortFilterProxyModel *proxyModel = nullptr;

    // KPI Summary Cards
    KpiCard *totalCard = nullptr;
    KpiCard *redCard = nullptr;
    KpiCard *undecidedCard = nullptr;
    KpiCard *todayCard = nullptr;

    // Active badge tray state: 0=none, 1=red, 2=undecided, 3=today
    int activeDrawer = 0;

    // Red Invoice Alert Tray
    QFrame *redInvoiceFrame = nullptr;
    QLabel *redInvoiceCountLabel = nullptr;
    QWidget *redBadgesWidget = nullptr;
    QGridLayout *redBadgesLayout = nullptr;

    // Yellow (Undecided Date) Invoice Alert Tray
    QFrame *undecidedDateFrame = nullptr;
    QLabel *undecidedDateCountLabel = nullptr;
    QWidget *undecidedDateBadgesWidget = nullptr;
    QGridLayout *undecidedDateBadgesLayout = nullptr;

    // Green Invoice Alert Tray
    QFrame *crossTodayFrame = nullptr;
    QLabel *crossTodayCountLabel = nullptr;
    QWidget *crossTodayBadgesWidget = nullptr;
    QGridLayout *crossTodayBadgesLayout = nullptr;
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void browseImage();
    void startProcessing();
    void fetchSheetData(const QString& sheetName);
    void onDataFetched(const QString& sheetName, const QList<QList<CellData>>& rows);
    void onValuesFetched(const QString& sheetName, const QList<QStringList>& valueRows);
    void onColorsFetched(const QString& sheetName, const QMap<int, QList<QColor>>& rowColors);
    void onGeminiFinished(const QList<DataRow>& rows);
    void onGeminiError(const QString& message);
    void onGoogleFinished();
    void onGoogleError(const QString& message);
    void log(const QString& message);
    void saveConfig();
    void toggleConfig();
    void toggleLog();
    void toggleAiInput();
    void toggleEditMode();
    void toggleTheme();
    void switchTab(int tabIdx);
    void updateActionButtons();
    void handleCrossAction(int tabIdx, int originalRowIndex, const QString& invoiceId, const QString& currentVal);
    void handleClearAction(int tabIdx, const QString& invoiceId);
    void onRedBadgeClicked();
    void onCrossTodayBadgeClicked();
    void onUndecidedDateBadgeClicked();

private:
    bool isRedColor(const QColor& color);
    bool isGreenColor(const QColor& color);
    bool isRowActiveForColorCheck(int tabIdx, const QList<CellData>& row, const QString& todayStr);
    QStringList coalesceRowRanges(const QString& sheetName, const QString& lastColLetter, const QList<int>& rows, int maxGap = 5);
    void formatDateIfSerial(QString& val);
    QWidget* createSheetTabWidget(int tabIdx, const QStringList& headers, const QString& fetchBtnText);
    void populateSheetData(int tabIdx, const QList<QList<CellData>>& rows);
    void updateTabActionButtons(int tabIdx);
    void updateRowCountLabel(int tabIdx);
    void setAlertDrawer(int tabIdx, int drawerType);
    void applyAppTheme();
    void refreshHeaderIcons();
    void refreshWidgetStyle(QWidget *w);

    QLineEdit *m_imgPathEdit = nullptr;
    QLineEdit *m_idsEdit = nullptr;
    QPlainTextEdit *m_logEdit = nullptr;
    QPushButton *m_processBtn = nullptr;
    QPushButton *m_browseBtn = nullptr;

    QStackedWidget *m_stackWidget = nullptr;
    QVector<SheetTabInfo> m_tabs;
    int m_currentTabIdx = 0;

    // Config UI
    QFrame *m_configGroup = nullptr;
    QLineEdit *m_geminiKeyEdit = nullptr;
    QLineEdit *m_aiModelEdit = nullptr;
    QLineEdit *m_spreadsheetIdEdit = nullptr;
    QPlainTextEdit *m_googleSecretEdit = nullptr;
    QPushButton *m_saveConfigBtn = nullptr;
    QPushButton *m_toggleConfigBtn = nullptr;

    // Log UI
    QFrame *m_logGroup = nullptr;
    QPushButton *m_toggleLogBtn = nullptr;

    // AI Input UI
    QFrame *m_aiInputGroup = nullptr;
    QPushButton *m_toggleAiInputBtn = nullptr;
    QPushButton *m_toggleEditModeBtn = nullptr;
    QPushButton *m_themeToggleBtn = nullptr;
    QPushButton *m_shortcutsBtn = nullptr;
    QLabel *m_statusMessageLabel = nullptr;
    QLabel *m_shortcutHintLabel = nullptr;

    GeminiClient *m_geminiClient = nullptr;
    GoogleSheetsClient *m_sheetsClient = nullptr;
    DatabaseManager *m_dbManager = nullptr;

    void setupUi();
    void setupShortcuts();
    void showShortcutsHelp();
    void loadConfig();

    QString m_geminiApiKey;
    QString m_aiModelName;
    QString m_spreadsheetId;
    QString m_googleSecretData; // Can be path or raw JSON
    bool m_isEditMode = false;
    bool m_isDarkMode = false;
};

#endif // MAINWINDOW_H
