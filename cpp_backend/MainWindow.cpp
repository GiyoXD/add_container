#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QCoreApplication>
#include <QDir>
#include <QSettings>
#include <QFileInfo>
#include <QRegularExpression>
#include <QDialog>
#include <QDateEdit>
#include <QLocale>
#include <QShortcut>
#include <QHeaderView>
#include <QStatusBar>
#include <QAbstractItemView>
#include <QStyle>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_isEditMode(false), m_isDarkMode(false) {
    setupUi();
    loadConfig();
    applyAppTheme();

    QString baseDir = QCoreApplication::applicationDirPath();
    // In dev, it might be in the source dir
    #ifdef QT_DEBUG
    baseDir = QDir::currentPath();
    #endif

    m_dbManager = new DatabaseManager(baseDir + "/shipping_data.db", this);
    if (!m_dbManager->setupDatabase()) {
        log("CRITICAL: Failed to setup local database.");
    }

    // Load cached data for both sheets if available
    QList<QList<CellData>> cached2026 = m_dbManager->loadSheetCache("2026");
    if (!cached2026.isEmpty()) {
        m_tabs[0].cachedRows = cached2026;
        log(QString("Loaded %1 rows from local cache for '2026'.").arg(cached2026.size()));
        populateSheetData(0, m_tabs[0].cachedRows);
    }

    QList<QList<CellData>> cachedLocal = m_dbManager->loadSheetCache("LOCAL  SUPPLY");
    if (!cachedLocal.isEmpty()) {
        m_tabs[1].cachedRows = cachedLocal;
        log(QString("Loaded %1 rows from local cache for 'LOCAL  SUPPLY'.").arg(cachedLocal.size()));
        populateSheetData(1, m_tabs[1].cachedRows);
    }

    m_geminiClient = new GeminiClient(m_geminiApiKey, m_aiModelName, this);
    m_sheetsClient = new GoogleSheetsClient(m_googleSecretData, m_spreadsheetId, this);

    connect(m_geminiClient, &GeminiClient::statusUpdate, this, &MainWindow::log);
    connect(m_geminiClient, &GeminiClient::finished, this, &MainWindow::onGeminiFinished);
    connect(m_geminiClient, &GeminiClient::error, this, &MainWindow::onGeminiError);

    connect(m_sheetsClient, &GoogleSheetsClient::statusUpdate, this, &MainWindow::log);
    connect(m_sheetsClient, &GoogleSheetsClient::finished, this, &MainWindow::onGoogleFinished);
    connect(m_sheetsClient, &GoogleSheetsClient::error, this, &MainWindow::onGoogleError);
    connect(m_sheetsClient, static_cast<void (GoogleSheetsClient::*)(const QString&, const QList<QList<CellData>>&)>(&GoogleSheetsClient::dataFetched),
            this, &MainWindow::onDataFetched);
    connect(m_sheetsClient, &GoogleSheetsClient::valuesFetched, this, &MainWindow::onValuesFetched);
    connect(m_sheetsClient, &GoogleSheetsClient::colorsFetched, this, &MainWindow::onColorsFetched);
}

MainWindow::~MainWindow() {}

void MainWindow::refreshWidgetStyle(QWidget *w) {
    if (!w) return;
    w->style()->unpolish(w);
    w->style()->polish(w);
    w->update();
}

void MainWindow::applyAppTheme() {
    const bool d = m_isDarkMode;

    const QString canvasBg      = d ? "#0b1120" : "#f4f6fa";
    const QString surfaceBg     = d ? "#111827" : "#ffffff";
    const QString subtleBg      = d ? "#0f172a" : "#f8fafc";
    const QString trackBg       = d ? "#0b1120" : "#eef2f6";
    const QString border        = d ? "#1f2937" : "#e2e8f0";
    const QString borderStrong  = d ? "#334155" : "#cbd5e1";
    const QString textPrimary   = d ? "#f8fafc" : "#0f172a";
    const QString textSecondary = d ? "#cbd5e1" : "#334155";
    const QString textMuted     = d ? "#64748b" : "#64748b";
    const QString hoverBg       = d ? "#1e293b" : "#f1f5f9";
    const QString activeBg      = d ? "#172554" : "#eff6ff";
    const QString activeText    = d ? "#60a5fa" : "#2563eb";
    const QString activeBorder  = d ? "#2563eb" : "#93c5fd";
    const QString headerBg      = d ? "#0f172a" : "#f8fafc";
    const QString headerText    = d ? "#94a3b8" : "#475569";
    const QString inputBg       = d ? "#0f172a" : "#ffffff";
    const QString scrollTrack   = d ? "#0f172a" : "#f8fafc";
    const QString scrollHandle  = d ? "#334155" : "#cbd5e1";
    const QString scrollHover   = d ? "#475569" : "#94a3b8";

    const QString drawerRedBg     = d ? "#261217" : "#fef2f2";
    const QString drawerRedBorder = d ? "#7f1d1d" : "#fecaca";
    const QString drawerRedText   = d ? "#fca5a5" : "#991b1b";

    const QString drawerAmbBg     = d ? "#261e0d" : "#fffbeb";
    const QString drawerAmbBorder = d ? "#78350f" : "#fde68a";
    const QString drawerAmbText   = d ? "#fcd34d" : "#92400e";

    const QString drawerGrnBg     = d ? "#0d261d" : "#ecfdf5";
    const QString drawerGrnBorder = d ? "#065f46" : "#a7f3d0";
    const QString drawerGrnText   = d ? "#6ee7b7" : "#065f46";

    QString qss = QStringLiteral(R"(
        QMainWindow, QWidget#centralWidget, QDialog {
            background-color: {{canvasBg}};
            color: {{textPrimary}};
        }
        QLabel {
            color: {{textSecondary}};
            background: transparent;
        }
        QFrame#headerBar {
            background-color: {{surfaceBg}};
            border: 1px solid {{border}};
            border-radius: 12px;
        }
        QLabel#appTitle {
            font-size: 13.5pt;
            font-weight: 700;
            color: {{textPrimary}};
        }
        QLabel#appSubtitle {
            font-size: 8pt;
            color: {{textMuted}};
        }
        QFrame#segmentedTrack {
            background-color: {{trackBg}};
            border: 1px solid {{border}};
            border-radius: 9px;
        }
        QPushButton[segmented="true"] {
            background-color: transparent;
            color: {{textMuted}};
            border: none;
            border-radius: 7px;
            padding: 6px 16px;
            font-weight: 600;
            font-size: 9pt;
        }
        QPushButton[segmented="true"]:hover {
            color: {{textPrimary}};
        }
        QPushButton[segmented="true"][selected="true"] {
            background-color: {{surfaceBg}};
            color: {{activeText}};
            border: 1px solid {{border}};
        }
        QFrame#cardPanel, QFrame#tableCard {
            background-color: {{surfaceBg}};
            border: 1px solid {{border}};
            border-radius: 12px;
        }
        QLabel#cardTitle {
            font-size: 10pt;
            font-weight: 700;
            color: {{textPrimary}};
        }
        QLabel#fieldLabel {
            font-size: 8.5pt;
            font-weight: 600;
            color: {{textMuted}};
        }
        QPushButton {
            background-color: {{surfaceBg}};
            color: {{textSecondary}};
            border: 1px solid {{borderStrong}};
            border-radius: 8px;
            padding: 6px 12px;
            font-weight: 600;
            font-size: 8.8pt;
        }
        QPushButton:hover {
            background-color: {{hoverBg}};
            border-color: {{textMuted}};
            color: {{textPrimary}};
        }
        QPushButton:pressed {
            background-color: {{trackBg}};
        }
        QPushButton:disabled {
            background-color: {{subtleBg}};
            color: {{textMuted}};
            border-color: {{border}};
        }
        QPushButton[active="true"] {
            background-color: {{activeBg}};
            color: {{activeText}};
            border: 1px solid {{activeBorder}};
        }
        QPushButton[variant="primary"] {
            background-color: #2563eb;
            color: #ffffff;
            border: 1px solid #2563eb;
        }
        QPushButton[variant="primary"]:hover {
            background-color: #1d4ed8;
            border-color: #1d4ed8;
            color: #ffffff;
        }
        QPushButton[variant="primary"]:pressed {
            background-color: #1e40af;
        }
        QPushButton[variant="primary"]:disabled {
            background-color: #60a5fa;
            border-color: #60a5fa;
            color: #ffffff;
        }
        QPushButton[variant="success"] {
            background-color: #10b981;
            color: #ffffff;
            border: 1px solid #10b981;
        }
        QPushButton[variant="success"]:hover {
            background-color: #059669;
            border-color: #059669;
            color: #ffffff;
        }
        QPushButton[variant="success"]:disabled {
            background-color: #6ee7b7;
            border-color: #6ee7b7;
            color: #ffffff;
        }
        QPushButton[variant="warning"] {
            background-color: #f59e0b;
            color: #ffffff;
            border: 1px solid #d97706;
        }
        QPushButton[variant="warning"]:hover {
            background-color: #d97706;
            color: #ffffff;
        }
        QPushButton[variant="icon"] {
            padding: 6px 8px;
        }
        QPushButton[variant="subtle"] {
            background-color: {{subtleBg}};
            border: 1px solid {{border}};
            padding: 4px 10px;
            font-size: 8.3pt;
        }
        QPushButton[cellAction="cross"] {
            background-color: #2563eb;
            color: #ffffff;
            border: none;
            border-radius: 6px;
            padding: 4px 12px;
            font-weight: 600;
            font-size: 8.5pt;
        }
        QPushButton[cellAction="cross"]:hover {
            background-color: #1d4ed8;
            color: #ffffff;
        }
        QPushButton[cellAction="revise"] {
            background-color: #f59e0b;
            color: #ffffff;
            border: none;
            border-radius: 6px;
            padding: 4px 10px;
            font-weight: 600;
            font-size: 8.3pt;
        }
        QPushButton[cellAction="revise"]:hover {
            background-color: #d97706;
            color: #ffffff;
        }
        QPushButton[cellAction="clear"] {
            background-color: #ef4444;
            color: #ffffff;
            border: none;
            border-radius: 6px;
            padding: 4px 8px;
            font-weight: 600;
            font-size: 8.3pt;
        }
        QPushButton[cellAction="clear"]:hover {
            background-color: #dc2626;
            color: #ffffff;
        }
        QPushButton[badge="red"] {
            background-color: #ef4444;
            color: #ffffff;
            border: 1px solid #dc2626;
            border-radius: 12px;
            padding: 3px 11px;
            font-weight: 600;
            font-size: 8.3pt;
        }
        QPushButton[badge="red"]:hover {
            background-color: #dc2626;
        }
        QPushButton[badge="amber"] {
            background-color: #f59e0b;
            color: #ffffff;
            border: 1px solid #d97706;
            border-radius: 12px;
            padding: 3px 11px;
            font-weight: 600;
            font-size: 8.3pt;
        }
        QPushButton[badge="amber"]:hover {
            background-color: #d97706;
        }
        QPushButton[badge="green"] {
            background-color: #10b981;
            color: #ffffff;
            border: 1px solid #059669;
            border-radius: 12px;
            padding: 3px 11px;
            font-weight: 600;
            font-size: 8.3pt;
        }
        QPushButton[badge="green"]:hover {
            background-color: #059669;
        }
        QFrame#alertDrawerRed {
            background-color: {{drawerRedBg}};
            border: 1px solid {{drawerRedBorder}};
            border-radius: 10px;
        }
        QLabel#drawerLabelRed {
            color: {{drawerRedText}};
            font-weight: 600;
            font-size: 8.8pt;
        }
        QFrame#alertDrawerAmber {
            background-color: {{drawerAmbBg}};
            border: 1px solid {{drawerAmbBorder}};
            border-radius: 10px;
        }
        QLabel#drawerLabelAmber {
            color: {{drawerAmbText}};
            font-weight: 600;
            font-size: 8.8pt;
        }
        QFrame#alertDrawerGreen {
            background-color: {{drawerGrnBg}};
            border: 1px solid {{drawerGrnBorder}};
            border-radius: 10px;
        }
        QLabel#drawerLabelGreen {
            color: {{drawerGrnText}};
            font-weight: 600;
            font-size: 8.8pt;
        }
        QLineEdit, QPlainTextEdit, QDateEdit {
            background-color: {{inputBg}};
            color: {{textPrimary}};
            border: 1px solid {{borderStrong}};
            border-radius: 8px;
            padding: 6px 10px;
            selection-background-color: #3b82f6;
            selection-color: #ffffff;
        }
        QLineEdit:focus, QPlainTextEdit:focus, QDateEdit:focus {
            border: 1.5px solid #3b82f6;
        }
        QLineEdit#searchInput {
            padding: 7px 10px;
            font-size: 9pt;
            border-radius: 8px;
        }
        QPlainTextEdit#logConsole {
            background-color: #090e1a;
            color: #34d399;
            border: 1px solid #1e293b;
            border-radius: 8px;
            font-family: "Consolas", "Cascadia Mono", monospace;
            font-size: 8.8pt;
            padding: 8px;
        }
        QLabel#rowCountPill {
            background-color: {{subtleBg}};
            color: {{textMuted}};
            border: 1px solid {{border}};
            border-radius: 12px;
            padding: 4px 12px;
            font-size: 8.3pt;
            font-weight: 600;
        }
        QTableView {
            background-color: {{surfaceBg}};
            border: none;
            border-top: 1px solid {{border}};
            gridline-color: transparent;
            outline: 0;
        }
        QHeaderView {
            background-color: {{headerBg}};
            border: none;
        }
        QHeaderView::section {
            background-color: {{headerBg}};
            color: {{headerText}};
            padding: 10px 12px;
            border: none;
            border-bottom: 1px solid {{border}};
            font-weight: 700;
            font-size: 8.2pt;
        }
        QHeaderView::section:hover {
            background-color: {{hoverBg}};
            color: {{textPrimary}};
        }
        QScrollBar:vertical {
            background: {{scrollTrack}};
            width: 9px;
            margin: 2px;
            border-radius: 4px;
        }
        QScrollBar::handle:vertical {
            background: {{scrollHandle}};
            min-height: 28px;
            border-radius: 4px;
        }
        QScrollBar::handle:vertical:hover {
            background: {{scrollHover}};
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
        QScrollBar:horizontal {
            background: {{scrollTrack}};
            height: 9px;
            margin: 2px;
            border-radius: 4px;
        }
        QScrollBar::handle:horizontal {
            background: {{scrollHandle}};
            min-width: 28px;
            border-radius: 4px;
        }
        QScrollBar::handle:horizontal:hover {
            background: {{scrollHover}};
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
            width: 0px;
        }
        QStatusBar {
            background-color: {{surfaceBg}};
            border-top: 1px solid {{border}};
            color: {{textMuted}};
            font-size: 8.3pt;
        }
        QStatusBar::item {
            border: none;
        }
        QMessageBox {
            background-color: {{surfaceBg}};
            color: {{textPrimary}};
        }
    )");

    qss.replace("{{canvasBg}}", canvasBg)
       .replace("{{surfaceBg}}", surfaceBg)
       .replace("{{subtleBg}}", subtleBg)
       .replace("{{trackBg}}", trackBg)
       .replace("{{border}}", border)
       .replace("{{borderStrong}}", borderStrong)
       .replace("{{textPrimary}}", textPrimary)
       .replace("{{textSecondary}}", textSecondary)
       .replace("{{textMuted}}", textMuted)
       .replace("{{hoverBg}}", hoverBg)
       .replace("{{activeBg}}", activeBg)
       .replace("{{activeText}}", activeText)
       .replace("{{activeBorder}}", activeBorder)
       .replace("{{headerBg}}", headerBg)
       .replace("{{headerText}}", headerText)
       .replace("{{inputBg}}", inputBg)
       .replace("{{scrollTrack}}", scrollTrack)
       .replace("{{scrollHandle}}", scrollHandle)
       .replace("{{scrollHover}}", scrollHover)
       .replace("{{drawerRedBg}}", drawerRedBg)
       .replace("{{drawerRedBorder}}", drawerRedBorder)
       .replace("{{drawerRedText}}", drawerRedText)
       .replace("{{drawerAmbBg}}", drawerAmbBg)
       .replace("{{drawerAmbBorder}}", drawerAmbBorder)
       .replace("{{drawerAmbText}}", drawerAmbText)
       .replace("{{drawerGrnBg}}", drawerGrnBg)
       .replace("{{drawerGrnBorder}}", drawerGrnBorder)
       .replace("{{drawerGrnText}}", drawerGrnText);

    setStyleSheet(qss);

    // Propagate theme to custom painted components
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (m_tabs[i].totalCard) m_tabs[i].totalCard->setDarkMode(m_isDarkMode);
        if (m_tabs[i].redCard) m_tabs[i].redCard->setDarkMode(m_isDarkMode);
        if (m_tabs[i].undecidedCard) m_tabs[i].undecidedCard->setDarkMode(m_isDarkMode);
        if (m_tabs[i].todayCard) m_tabs[i].todayCard->setDarkMode(m_isDarkMode);
        if (m_tabs[i].tableDelegate) m_tabs[i].tableDelegate->setDarkMode(m_isDarkMode);
        if (m_tabs[i].tableView) m_tabs[i].tableView->viewport()->update();
        if (m_tabs[i].searchAction) {
            m_tabs[i].searchAction->setIcon(UiIcons::get(UiIcons::Type::Search, QColor(m_isDarkMode ? "#64748b" : "#94a3b8"), 15));
        }
        if (m_tabs[i].fetchBtn) {
            m_tabs[i].fetchBtn->setIcon(UiIcons::get(UiIcons::Type::Refresh, Qt::white, 14));
        }
    }

    refreshHeaderIcons();
}

void MainWindow::refreshHeaderIcons() {
    const QColor iconNormal(m_isDarkMode ? "#cbd5e1" : "#475569");
    const QColor iconActive(m_isDarkMode ? "#60a5fa" : "#2563eb");

    if (m_toggleAiInputBtn) {
        bool active = m_aiInputGroup && m_aiInputGroup->isVisible();
        m_toggleAiInputBtn->setIcon(UiIcons::get(UiIcons::Type::Sparkles, active ? iconActive : iconNormal, 15));
    }
    if (m_toggleEditModeBtn) {
        m_toggleEditModeBtn->setIcon(UiIcons::get(
            m_isEditMode ? UiIcons::Type::Edit : UiIcons::Type::Lock,
            m_isEditMode ? Qt::white : iconNormal, 15));
    }
    if (m_toggleLogBtn) {
        bool active = m_logGroup && m_logGroup->isVisible();
        m_toggleLogBtn->setIcon(UiIcons::get(UiIcons::Type::Terminal, active ? iconActive : iconNormal, 15));
    }
    if (m_toggleConfigBtn) {
        bool active = m_configGroup && m_configGroup->isVisible();
        m_toggleConfigBtn->setIcon(UiIcons::get(UiIcons::Type::Settings, active ? iconActive : iconNormal, 15));
    }
    if (m_themeToggleBtn) {
        m_themeToggleBtn->setIcon(UiIcons::get(m_isDarkMode ? UiIcons::Type::Sun : UiIcons::Type::Moon, iconNormal, 15));
        m_themeToggleBtn->setToolTip(m_isDarkMode ? "Switch to Light Theme" : "Switch to Dark Theme");
    }
    if (m_shortcutsBtn) {
        m_shortcutsBtn->setIcon(UiIcons::get(UiIcons::Type::Help, iconNormal, 15));
    }
    if (m_browseBtn) {
        m_browseBtn->setIcon(UiIcons::get(UiIcons::Type::Folder, iconNormal, 14));
    }
    if (m_processBtn) {
        m_processBtn->setIcon(UiIcons::get(UiIcons::Type::Sparkles, Qt::white, 14));
    }
}

void MainWindow::setupUi() {
    QWidget *central = new QWidget(this);
    central->setObjectName("centralWidget");
    setCentralWidget(central);

    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->setContentsMargins(16, 14, 16, 10);
    layout->setSpacing(12);

    // =========================================================================
    // Top Navigation Bar (Brand | Segmented Sheet Switcher | Action Toolbar)
    // =========================================================================
    QFrame *headerBar = new QFrame(this);
    headerBar->setObjectName("headerBar");
    QHBoxLayout *headerLayout = new QHBoxLayout(headerBar);
    headerLayout->setContentsMargins(16, 10, 16, 10);
    headerLayout->setSpacing(12);

    // Left: Logo mark + Title
    QLabel *logoLabel = new QLabel(headerBar);
    logoLabel->setPixmap(UiIcons::logoPixmap(34));
    logoLabel->setFixedSize(34, 34);

    QVBoxLayout *brandLayout = new QVBoxLayout();
    brandLayout->setContentsMargins(0, 0, 0, 0);
    brandLayout->setSpacing(0);
    QLabel *title = new QLabel("Vision Logistics", headerBar);
    title->setObjectName("appTitle");
    QLabel *subtitle = new QLabel("Container & Border Control", headerBar);
    subtitle->setObjectName("appSubtitle");
    brandLayout->addWidget(title);
    brandLayout->addWidget(subtitle);

    headerLayout->addWidget(logoLabel);
    headerLayout->addLayout(brandLayout);
    headerLayout->addSpacing(12);

    // Center-Left: Segmented Pill Navigation for Sheets
    QFrame *segTrack = new QFrame(headerBar);
    segTrack->setObjectName("segmentedTrack");
    QHBoxLayout *segLayout = new QHBoxLayout(segTrack);
    segLayout->setContentsMargins(3, 3, 3, 3);
    segLayout->setSpacing(3);

    m_tabs.resize(2);
    m_tabs[0].sheetName = "2026";
    m_tabs[0].tabTitle = "2026";
    m_tabs[0].fetchRange = "2026!A:M";
    m_tabs[0].lastColLetter = "M";
    m_tabs[0].crossColumnIndex = 8;
    m_tabs[0].crossColumnLetter = "G";

    m_tabs[1].sheetName = "LOCAL  SUPPLY";
    m_tabs[1].tabTitle = "LOCAL SUPPLY";
    m_tabs[1].fetchRange = "'LOCAL  SUPPLY'!A:J";
    m_tabs[1].lastColLetter = "J";
    m_tabs[1].crossColumnIndex = 5;
    m_tabs[1].crossColumnLetter = "J";

    for (int i = 0; i < m_tabs.size(); ++i) {
        m_tabs[i].navBtn = new QPushButton(m_tabs[i].tabTitle, segTrack);
        m_tabs[i].navBtn->setProperty("segmented", true);
        m_tabs[i].navBtn->setProperty("selected", i == 0);
        m_tabs[i].navBtn->setCursor(Qt::PointingHandCursor);
        m_tabs[i].navBtn->setToolTip(QString("Switch to %1 (Ctrl+%2)").arg(m_tabs[i].tabTitle).arg(i + 1));
        segLayout->addWidget(m_tabs[i].navBtn);
        connect(m_tabs[i].navBtn, &QPushButton::clicked, this, [this, i]() { switchTab(i); });
    }
    headerLayout->addWidget(segTrack);
    headerLayout->addStretch(1);

    // Right: Crisp Vector Icon Action Controls
    m_toggleAiInputBtn = new QPushButton("AI Entry", headerBar);
    m_toggleAiInputBtn->setCursor(Qt::PointingHandCursor);
    m_toggleAiInputBtn->setToolTip("Toggle AI Data Entry / OCR (Ctrl+O)");

    m_toggleEditModeBtn = new QPushButton("Edit: OFF", headerBar);
    m_toggleEditModeBtn->setCursor(Qt::PointingHandCursor);
    m_toggleEditModeBtn->setToolTip("Toggle Edit Mode (Ctrl+E)");

    m_toggleLogBtn = new QPushButton("Log", headerBar);
    m_toggleLogBtn->setCursor(Qt::PointingHandCursor);
    m_toggleLogBtn->setToolTip("Toggle Activity Log (Ctrl+L)");

    m_toggleConfigBtn = new QPushButton("Settings", headerBar);
    m_toggleConfigBtn->setCursor(Qt::PointingHandCursor);
    m_toggleConfigBtn->setToolTip("Toggle Settings (Ctrl+,)");

    m_themeToggleBtn = new QPushButton(headerBar);
    m_themeToggleBtn->setProperty("variant", "icon");
    m_themeToggleBtn->setFixedSize(34, 32);
    m_themeToggleBtn->setCursor(Qt::PointingHandCursor);

    m_shortcutsBtn = new QPushButton(headerBar);
    m_shortcutsBtn->setProperty("variant", "icon");
    m_shortcutsBtn->setFixedSize(34, 32);
    m_shortcutsBtn->setCursor(Qt::PointingHandCursor);
    m_shortcutsBtn->setToolTip("Keyboard Shortcuts (F1)");

    headerLayout->addWidget(m_toggleAiInputBtn);
    headerLayout->addWidget(m_toggleEditModeBtn);
    headerLayout->addWidget(m_toggleLogBtn);
    headerLayout->addWidget(m_toggleConfigBtn);
    headerLayout->addWidget(m_themeToggleBtn);
    headerLayout->addWidget(m_shortcutsBtn);
    layout->addWidget(headerBar);

    // =========================================================================
    // Collapsible Settings Card (Hidden by default)
    // =========================================================================
    m_configGroup = new QFrame(this);
    m_configGroup->setObjectName("cardPanel");
    QVBoxLayout *vConfig = new QVBoxLayout(m_configGroup);
    vConfig->setContentsMargins(16, 14, 16, 14);
    vConfig->setSpacing(10);

    QLabel *cfgHeader = new QLabel("Configuration & Credentials", m_configGroup);
    cfgHeader->setObjectName("cardTitle");
    vConfig->addWidget(cfgHeader);

    QGridLayout *configGrid = new QGridLayout();
    configGrid->setHorizontalSpacing(14);
    configGrid->setVerticalSpacing(6);

    auto makeFieldLabel = [this](const QString& text) {
        QLabel *lbl = new QLabel(text, this);
        lbl->setObjectName("fieldLabel");
        return lbl;
    };

    m_geminiKeyEdit = new QLineEdit(m_configGroup);
    m_geminiKeyEdit->setPlaceholderText("Gemini API Key");
    m_geminiKeyEdit->setEchoMode(QLineEdit::PasswordEchoOnEdit);

    m_aiModelEdit = new QLineEdit(m_configGroup);
    m_aiModelEdit->setPlaceholderText("Gemini Model Name (e.g., gemini-1.5-flash)");

    m_spreadsheetIdEdit = new QLineEdit(m_configGroup);
    m_spreadsheetIdEdit->setPlaceholderText("Google Spreadsheet ID");

    m_googleSecretEdit = new QPlainTextEdit(m_configGroup);
    m_googleSecretEdit->setPlaceholderText("Google Service Account JSON (paste JSON content or file path)");
    m_googleSecretEdit->setMaximumHeight(80);

    configGrid->addWidget(makeFieldLabel("Gemini API Key"), 0, 0);
    configGrid->addWidget(makeFieldLabel("Gemini AI Model"), 0, 1);
    configGrid->addWidget(m_geminiKeyEdit, 1, 0);
    configGrid->addWidget(m_aiModelEdit, 1, 1);

    configGrid->addWidget(makeFieldLabel("Spreadsheet ID"), 2, 0, 1, 2);
    configGrid->addWidget(m_spreadsheetIdEdit, 3, 0, 1, 2);

    configGrid->addWidget(makeFieldLabel("Google Secret JSON"), 4, 0, 1, 2);
    configGrid->addWidget(m_googleSecretEdit, 5, 0, 1, 2);
    vConfig->addLayout(configGrid);

    QHBoxLayout *configActions = new QHBoxLayout();
    configActions->addStretch(1);
    QPushButton *cancelConfigBtn = new QPushButton("Close", m_configGroup);
    cancelConfigBtn->setCursor(Qt::PointingHandCursor);
    m_saveConfigBtn = new QPushButton("Save & Update Credentials", m_configGroup);
    m_saveConfigBtn->setProperty("variant", "primary");
    m_saveConfigBtn->setCursor(Qt::PointingHandCursor);
    configActions->addWidget(cancelConfigBtn);
    configActions->addWidget(m_saveConfigBtn);
    vConfig->addLayout(configActions);
    connect(cancelConfigBtn, &QPushButton::clicked, this, &MainWindow::toggleConfig);

    m_configGroup->setVisible(false);
    layout->addWidget(m_configGroup);

    // =========================================================================
    // Collapsible AI Data Entry Card (Hidden by default)
    // =========================================================================
    m_aiInputGroup = new QFrame(this);
    m_aiInputGroup->setObjectName("cardPanel");
    QVBoxLayout *vAiOuter = new QVBoxLayout(m_aiInputGroup);
    vAiOuter->setContentsMargins(16, 12, 16, 14);
    vAiOuter->setSpacing(8);

    QLabel *aiHeader = new QLabel("AI Manifest OCR Extraction", m_aiInputGroup);
    aiHeader->setObjectName("cardTitle");
    vAiOuter->addWidget(aiHeader);

    QHBoxLayout *hAi = new QHBoxLayout();
    hAi->setSpacing(12);

    QVBoxLayout *vImage = new QVBoxLayout();
    vImage->setSpacing(4);
    vImage->addWidget(makeFieldLabel("Manifest Image"));
    QHBoxLayout *hImageBrowse = new QHBoxLayout();
    hImageBrowse->setSpacing(6);
    m_imgPathEdit = new QLineEdit(m_aiInputGroup);
    m_imgPathEdit->setPlaceholderText("Select manifest image path...");
    m_imgPathEdit->setClearButtonEnabled(true);
    m_browseBtn = new QPushButton("Browse", m_aiInputGroup);
    m_browseBtn->setCursor(Qt::PointingHandCursor);
    m_browseBtn->setToolTip("Browse Manifest Image (Ctrl+B)");
    hImageBrowse->addWidget(m_imgPathEdit, 1);
    hImageBrowse->addWidget(m_browseBtn);
    vImage->addLayout(hImageBrowse);
    hAi->addLayout(vImage, 2);

    QVBoxLayout *vIds = new QVBoxLayout();
    vIds->setSpacing(4);
    vIds->addWidget(makeFieldLabel("Invoice IDs (comma-separated)"));
    m_idsEdit = new QLineEdit(m_aiInputGroup);
    m_idsEdit->setPlaceholderText("INV-2026-001, INV-2026-002 (Press Enter to Extract & Sync)");
    m_idsEdit->setClearButtonEnabled(true);
    vIds->addWidget(m_idsEdit);
    hAi->addLayout(vIds, 2);

    QVBoxLayout *vProcess = new QVBoxLayout();
    vProcess->setSpacing(4);
    vProcess->addWidget(makeFieldLabel(" "));
    m_processBtn = new QPushButton("Extract & Sync", m_aiInputGroup);
    m_processBtn->setProperty("variant", "success");
    m_processBtn->setCursor(Qt::PointingHandCursor);
    m_processBtn->setMinimumHeight(34);
    m_processBtn->setToolTip("Extract & Sync (Ctrl+Enter or Enter in Invoice IDs)");
    vProcess->addWidget(m_processBtn);
    hAi->addLayout(vProcess, 1);

    vAiOuter->addLayout(hAi);
    m_aiInputGroup->setVisible(false);
    layout->addWidget(m_aiInputGroup);

    // =========================================================================
    // Collapsible Activity Log Card (Hidden by default)
    // =========================================================================
    m_logGroup = new QFrame(this);
    m_logGroup->setObjectName("cardPanel");
    QVBoxLayout *vLog = new QVBoxLayout(m_logGroup);
    vLog->setContentsMargins(16, 12, 16, 14);
    vLog->setSpacing(8);

    QHBoxLayout *hLogHeader = new QHBoxLayout();
    QLabel *logTitle = new QLabel("Activity Console", m_logGroup);
    logTitle->setObjectName("cardTitle");
    QPushButton *clearLogBtn = new QPushButton("Clear", m_logGroup);
    clearLogBtn->setProperty("variant", "subtle");
    clearLogBtn->setCursor(Qt::PointingHandCursor);
    hLogHeader->addWidget(logTitle);
    hLogHeader->addStretch(1);
    hLogHeader->addWidget(clearLogBtn);
    vLog->addLayout(hLogHeader);

    m_logEdit = new QPlainTextEdit(m_logGroup);
    m_logEdit->setObjectName("logConsole");
    m_logEdit->setReadOnly(true);
    m_logEdit->setMaximumHeight(140);
    vLog->addWidget(m_logEdit);
    connect(clearLogBtn, &QPushButton::clicked, m_logEdit, &QPlainTextEdit::clear);

    m_logGroup->setVisible(false);
    layout->addWidget(m_logGroup);

    // =========================================================================
    // Main Stacked Workspace for "2026" and "LOCAL SUPPLY"
    // =========================================================================
    m_stackWidget = new QStackedWidget(this);

    QStringList headers2026 = {"CLIENT", "IFL-CLIENT", "INVOICE NO", "REF NO", "INVOICE DATE", "CONTAINER (2026)", "BILL (2026)", "GROSS / AMOUNT", "CROSS BORDER"};
    QStringList headersLocalSupply = {"N.O", "CLIENT NAME", "INVOICE NO", "REF NO", "INVOICE DATE", "CROSS BORDER"};

    m_stackWidget->addWidget(createSheetTabWidget(0, headers2026, "Sync 2026"));
    m_stackWidget->addWidget(createSheetTabWidget(1, headersLocalSupply, "Sync LOCAL SUPPLY"));
    m_stackWidget->setCurrentIndex(0);
    m_currentTabIdx = 0;

    layout->addWidget(m_stackWidget, 1);

    // =========================================================================
    // Bottom Status Bar
    // =========================================================================
    m_statusMessageLabel = new QLabel("Ready", this);
    m_statusMessageLabel->setStyleSheet("padding-left: 8px;");
    statusBar()->addWidget(m_statusMessageLabel, 1);

    m_shortcutHintLabel = new QLabel("F5 Sync   ·   Ctrl+F Search   ·   Ctrl+1/2 Switch Sheet   ·   Ctrl+E Edit Mode   ·   F1 Help", this);
    m_shortcutHintLabel->setStyleSheet("padding-right: 10px;");
    statusBar()->addPermanentWidget(m_shortcutHintLabel);

    setupShortcuts();

    connect(m_browseBtn, &QPushButton::clicked, this, &MainWindow::browseImage);
    connect(m_processBtn, &QPushButton::clicked, this, &MainWindow::startProcessing);
    connect(m_idsEdit, &QLineEdit::returnPressed, this, [this]() {
        if (m_processBtn && m_processBtn->isEnabled()) {
            startProcessing();
        }
    });

    connect(m_toggleConfigBtn, &QPushButton::clicked, this, &MainWindow::toggleConfig);
    connect(m_saveConfigBtn, &QPushButton::clicked, this, &MainWindow::saveConfig);
    connect(m_toggleLogBtn, &QPushButton::clicked, this, &MainWindow::toggleLog);
    connect(m_toggleAiInputBtn, &QPushButton::clicked, this, &MainWindow::toggleAiInput);
    connect(m_toggleEditModeBtn, &QPushButton::clicked, this, &MainWindow::toggleEditMode);
    connect(m_themeToggleBtn, &QPushButton::clicked, this, &MainWindow::toggleTheme);
    connect(m_shortcutsBtn, &QPushButton::clicked, this, &MainWindow::showShortcutsHelp);

    setMinimumSize(980, 640);
    resize(1280, 820);
    setWindowTitle("Vision Logistics Data Entry");
}

void MainWindow::switchTab(int tabIdx) {
    if (tabIdx < 0 || tabIdx >= m_tabs.size()) return;
    m_currentTabIdx = tabIdx;
    m_stackWidget->setCurrentIndex(tabIdx);
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (m_tabs[i].navBtn) {
            m_tabs[i].navBtn->setProperty("selected", i == tabIdx);
            refreshWidgetStyle(m_tabs[i].navBtn);
        }
    }
}

void MainWindow::toggleTheme() {
    m_isDarkMode = !m_isDarkMode;
    applyAppTheme();

    QString baseDir = QCoreApplication::applicationDirPath();
    #ifdef QT_DEBUG
    baseDir = QDir::currentPath();
    #endif
    QSettings settings(baseDir + "/config.ini", QSettings::IniFormat);
    settings.beginGroup("UI");
    settings.setValue("DarkMode", m_isDarkMode);
    settings.endGroup();
    settings.sync();
}

void MainWindow::setupShortcuts() {
    auto refreshActiveTab = [this]() {
        if (m_currentTabIdx >= 0 && m_currentTabIdx < m_tabs.size() &&
            m_tabs[m_currentTabIdx].fetchBtn && m_tabs[m_currentTabIdx].fetchBtn->isEnabled()) {
            fetchSheetData(m_tabs[m_currentTabIdx].sheetName);
        }
    };

    // Update / Sync: F5 or Ctrl+R (active tab), Ctrl+Shift+R (both tabs)
    connect(new QShortcut(QKeySequence(Qt::Key_F5), this), &QShortcut::activated, this, refreshActiveTab);
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_R), this), &QShortcut::activated, this, refreshActiveTab);
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_R), this), &QShortcut::activated, this, [this]() {
        for (int i = 0; i < m_tabs.size(); ++i) {
            if (m_tabs[i].fetchBtn && m_tabs[i].fetchBtn->isEnabled()) {
                fetchSheetData(m_tabs[i].sheetName);
            }
        }
    });

    // OCR (AI Data Entry): Ctrl+O (toggle), Ctrl+B (browse image), Ctrl+Enter (Extract & Sync)
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_O), this), &QShortcut::activated, this, &MainWindow::toggleAiInput);
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_B), this), &QShortcut::activated, this, [this]() {
        if (!m_aiInputGroup->isVisible()) {
            toggleAiInput();
        }
        browseImage();
    });
    auto triggerOcrExtract = [this]() {
        if (m_aiInputGroup->isVisible() && m_processBtn && m_processBtn->isEnabled()) {
            startProcessing();
        }
    };
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Return), this), &QShortcut::activated, this, triggerOcrExtract);
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Enter), this), &QShortcut::activated, this, triggerOcrExtract);

    // Tabs & Search: Ctrl+1 / Ctrl+2, Ctrl+F, Esc
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_1), this), &QShortcut::activated, this, [this]() {
        switchTab(0);
    });
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_2), this), &QShortcut::activated, this, [this]() {
        switchTab(1);
    });
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_F), this), &QShortcut::activated, this, [this]() {
        if (m_currentTabIdx >= 0 && m_currentTabIdx < m_tabs.size() && m_tabs[m_currentTabIdx].filterEdit) {
            m_tabs[m_currentTabIdx].filterEdit->setFocus();
            m_tabs[m_currentTabIdx].filterEdit->selectAll();
        }
    });
    connect(new QShortcut(QKeySequence(Qt::Key_Escape), this), &QShortcut::activated, this, [this]() {
        QLineEdit *activeFilter = (m_currentTabIdx >= 0 && m_currentTabIdx < m_tabs.size()) ? m_tabs[m_currentTabIdx].filterEdit : nullptr;

        if (activeFilter && activeFilter->hasFocus() && !activeFilter->text().isEmpty()) {
            activeFilter->clear();
            return;
        }
        if (m_configGroup && m_configGroup->isVisible()) {
            toggleConfig();
            return;
        }
        if (m_aiInputGroup && m_aiInputGroup->isVisible()) {
            toggleAiInput();
            return;
        }
        if (m_logGroup && m_logGroup->isVisible()) {
            toggleLog();
            return;
        }
        if (m_currentTabIdx >= 0 && m_currentTabIdx < m_tabs.size() && m_tabs[m_currentTabIdx].activeDrawer != 0) {
            setAlertDrawer(m_currentTabIdx, 0);
            return;
        }
        if (activeFilter && !activeFilter->text().isEmpty()) {
            activeFilter->clear();
        }
    });

    // Panels & Modes: Ctrl+E (Edit Mode), Ctrl+L (Log), Ctrl+, (Settings)
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_E), this), &QShortcut::activated, this, &MainWindow::toggleEditMode);
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_L), this), &QShortcut::activated, this, &MainWindow::toggleLog);
    connect(new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Comma), this), &QShortcut::activated, this, &MainWindow::toggleConfig);

    // Help: F1
    connect(new QShortcut(QKeySequence(Qt::Key_F1), this), &QShortcut::activated, this, &MainWindow::showShortcutsHelp);
}

void MainWindow::showShortcutsHelp() {
    const QString html =
        "<h3>Keyboard Shortcuts</h3>"
        "<table cellspacing='6' cellpadding='2'>"
        "<tr><td><b>F5 / Ctrl+R</b></td><td>Sync active sheet</td></tr>"
        "<tr><td><b>Ctrl+Shift+R</b></td><td>Sync both sheets</td></tr>"
        "<tr><td><b>Ctrl+O</b></td><td>Toggle AI Data Entry (OCR)</td></tr>"
        "<tr><td><b>Ctrl+B</b></td><td>Browse Manifest Image</td></tr>"
        "<tr><td><b>Ctrl+Enter</b></td><td>Extract &amp; Sync (or Enter in Invoice IDs)</td></tr>"
        "<tr><td><b>Ctrl+1 / Ctrl+2</b></td><td>Switch to 2026 / LOCAL SUPPLY</td></tr>"
        "<tr><td><b>Ctrl+F</b></td><td>Focus &amp; select search bar</td></tr>"
        "<tr><td><b>Esc</b></td><td>Clear filter or close open panel/drawer</td></tr>"
        "<tr><td><b>Ctrl+E</b></td><td>Toggle Edit Mode</td></tr>"
        "<tr><td><b>Ctrl+L</b></td><td>Toggle Activity Console</td></tr>"
        "<tr><td><b>Ctrl+,</b></td><td>Toggle Settings</td></tr>"
        "<tr><td><b>F1</b></td><td>Show this shortcuts reference</td></tr>"
        "</table>";
    QMessageBox::information(this, "Keyboard Shortcuts", html);
}

void MainWindow::setAlertDrawer(int tabIdx, int drawerType) {
    if (tabIdx < 0 || tabIdx >= m_tabs.size()) return;
    SheetTabInfo& tab = m_tabs[tabIdx];

    // Toggle off if clicking the same active card
    if (tab.activeDrawer == drawerType) {
        drawerType = 0;
    }

    // Don't open empty trays
    if (drawerType == 1 && tab.redCard && tab.redCard->count() == 0) drawerType = 0;
    if (drawerType == 2 && tab.undecidedCard && tab.undecidedCard->count() == 0) drawerType = 0;
    if (drawerType == 3 && tab.todayCard && tab.todayCard->count() == 0) drawerType = 0;

    tab.activeDrawer = drawerType;
    if (tab.redInvoiceFrame) tab.redInvoiceFrame->setVisible(drawerType == 1);
    if (tab.undecidedDateFrame) tab.undecidedDateFrame->setVisible(drawerType == 2);
    if (tab.crossTodayFrame) tab.crossTodayFrame->setVisible(drawerType == 3);

    if (tab.redCard) tab.redCard->setActive(drawerType == 1);
    if (tab.undecidedCard) tab.undecidedCard->setActive(drawerType == 2);
    if (tab.todayCard) tab.todayCard->setActive(drawerType == 3);
}

QWidget* MainWindow::createSheetTabWidget(int tabIdx, const QStringList& headers, const QString& fetchBtnText) {
    QWidget *container = new QWidget(this);
    QVBoxLayout *vTab = new QVBoxLayout(container);
    vTab->setContentsMargins(0, 0, 0, 0);
    vTab->setSpacing(12);

    // =========================================================================
    // 1. 4-Card KPI Summary Strip
    // =========================================================================
    QHBoxLayout *kpiRow = new QHBoxLayout();
    kpiRow->setSpacing(12);

    m_tabs[tabIdx].totalCard = new KpiCard("Total Shipments", "Click to show all", UiIcons::Type::Package, KpiCard::Accent::Slate, container);
    m_tabs[tabIdx].redCard = new KpiCard("Red Alerts", "Yet to cross", UiIcons::Type::AlertTriangle, KpiCard::Accent::Danger, container);
    m_tabs[tabIdx].undecidedCard = new KpiCard("Undecided Date", "Blank crossing date", UiIcons::Type::Clock, KpiCard::Accent::Warning, container);
    m_tabs[tabIdx].todayCard = new KpiCard("Crossing Today", "Scheduled today", UiIcons::Type::CheckCircle, KpiCard::Accent::Success, container);

    kpiRow->addWidget(m_tabs[tabIdx].totalCard, 1);
    kpiRow->addWidget(m_tabs[tabIdx].redCard, 1);
    kpiRow->addWidget(m_tabs[tabIdx].undecidedCard, 1);
    kpiRow->addWidget(m_tabs[tabIdx].todayCard, 1);
    vTab->addLayout(kpiRow);

    connect(m_tabs[tabIdx].totalCard, &KpiCard::clicked, this, [this, tabIdx]() {
        if (m_tabs[tabIdx].filterEdit) m_tabs[tabIdx].filterEdit->clear();
        setAlertDrawer(tabIdx, 0);
    });
    connect(m_tabs[tabIdx].redCard, &KpiCard::clicked, this, [this, tabIdx]() {
        setAlertDrawer(tabIdx, 1);
    });
    connect(m_tabs[tabIdx].undecidedCard, &KpiCard::clicked, this, [this, tabIdx]() {
        setAlertDrawer(tabIdx, 2);
    });
    connect(m_tabs[tabIdx].todayCard, &KpiCard::clicked, this, [this, tabIdx]() {
        setAlertDrawer(tabIdx, 3);
    });

    // =========================================================================
    // 2. Collapsible Invoice Pill Trays (Shown when a KPI card is clicked)
    // =========================================================================
    auto createDrawer = [&](const QString& frameObjName, const QString& labelObjName, const QString& defaultText,
                            QFrame*& frameOut, QLabel*& countOut, QWidget*& badgesOut, QGridLayout*& gridOut) {
        frameOut = new QFrame(container);
        frameOut->setObjectName(frameObjName);
        frameOut->setVisible(false);

        QVBoxLayout *vMain = new QVBoxLayout(frameOut);
        vMain->setContentsMargins(14, 10, 14, 12);
        vMain->setSpacing(8);

        QHBoxLayout *hTop = new QHBoxLayout();
        hTop->setContentsMargins(0, 0, 0, 0);
        countOut = new QLabel(defaultText, frameOut);
        countOut->setObjectName(labelObjName);

        QPushButton *closeBtn = new QPushButton("Hide", frameOut);
        closeBtn->setProperty("variant", "subtle");
        closeBtn->setCursor(Qt::PointingHandCursor);
        connect(closeBtn, &QPushButton::clicked, this, [this, tabIdx]() { setAlertDrawer(tabIdx, 0); });

        hTop->addWidget(countOut, 1);
        hTop->addWidget(closeBtn);
        vMain->addLayout(hTop);

        badgesOut = new QWidget(frameOut);
        gridOut = new QGridLayout(badgesOut);
        gridOut->setContentsMargins(0, 0, 0, 0);
        gridOut->setHorizontalSpacing(6);
        gridOut->setVerticalSpacing(6);
        vMain->addWidget(badgesOut);

        vTab->addWidget(frameOut);
    };

    createDrawer("alertDrawerRed", "drawerLabelRed", "Red invoices — click an invoice badge to filter table",
                 m_tabs[tabIdx].redInvoiceFrame, m_tabs[tabIdx].redInvoiceCountLabel,
                 m_tabs[tabIdx].redBadgesWidget, m_tabs[tabIdx].redBadgesLayout);

    createDrawer("alertDrawerAmber", "drawerLabelAmber", "Undecided shipping date — click an invoice badge to filter table",
                 m_tabs[tabIdx].undecidedDateFrame, m_tabs[tabIdx].undecidedDateCountLabel,
                 m_tabs[tabIdx].undecidedDateBadgesWidget, m_tabs[tabIdx].undecidedDateBadgesLayout);

    createDrawer("alertDrawerGreen", "drawerLabelGreen", "Crossing today — click an invoice badge to filter table",
                 m_tabs[tabIdx].crossTodayFrame, m_tabs[tabIdx].crossTodayCountLabel,
                 m_tabs[tabIdx].crossTodayBadgesWidget, m_tabs[tabIdx].crossTodayBadgesLayout);

    // =========================================================================
    // 3. Elevated Table Card (Integrated Toolbar + HoverTableView)
    // =========================================================================
    QFrame *tableCard = new QFrame(container);
    tableCard->setObjectName("tableCard");
    QVBoxLayout *vCard = new QVBoxLayout(tableCard);
    vCard->setContentsMargins(0, 0, 0, 0);
    vCard->setSpacing(0);

    // Toolbar inside the card
    QWidget *toolbarWrap = new QWidget(tableCard);
    QHBoxLayout *hToolbar = new QHBoxLayout(toolbarWrap);
    hToolbar->setContentsMargins(14, 12, 14, 12);
    hToolbar->setSpacing(10);

    m_tabs[tabIdx].filterEdit = new QLineEdit(toolbarWrap);
    m_tabs[tabIdx].filterEdit->setObjectName("searchInput");
    m_tabs[tabIdx].filterEdit->setClearButtonEnabled(true);
    m_tabs[tabIdx].filterEdit->setMinimumHeight(36);
    m_tabs[tabIdx].filterEdit->setPlaceholderText("Search client, invoice no, ref no, container... (Ctrl+F)");
    m_tabs[tabIdx].searchAction = m_tabs[tabIdx].filterEdit->addAction(
        UiIcons::get(UiIcons::Type::Search, QColor("#94a3b8"), 15), QLineEdit::LeadingPosition);

    m_tabs[tabIdx].rowCountLabel = new QLabel("0 rows", toolbarWrap);
    m_tabs[tabIdx].rowCountLabel->setObjectName("rowCountPill");
    m_tabs[tabIdx].rowCountLabel->setAlignment(Qt::AlignCenter);

    m_tabs[tabIdx].fetchBtn = new QPushButton(fetchBtnText, toolbarWrap);
    m_tabs[tabIdx].fetchBtn->setProperty("variant", "primary");
    m_tabs[tabIdx].fetchBtn->setCursor(Qt::PointingHandCursor);
    m_tabs[tabIdx].fetchBtn->setMinimumHeight(36);
    m_tabs[tabIdx].fetchBtn->setIcon(UiIcons::get(UiIcons::Type::Refresh, Qt::white, 14));
    m_tabs[tabIdx].fetchBtn->setToolTip("Sync active sheet (F5 / Ctrl+R) | Sync both sheets (Ctrl+Shift+R)");

    hToolbar->addWidget(m_tabs[tabIdx].filterEdit, 1);
    hToolbar->addWidget(m_tabs[tabIdx].rowCountLabel);
    hToolbar->addWidget(m_tabs[tabIdx].fetchBtn);
    vCard->addWidget(toolbarWrap);

    // Data Table View & Models
    m_tabs[tabIdx].tableView = new HoverTableView(tableCard);
    m_tabs[tabIdx].tableModel = new QStandardItemModel(0, headers.size(), tableCard);
    m_tabs[tabIdx].tableModel->setHorizontalHeaderLabels(headers);

    m_tabs[tabIdx].proxyModel = new QSortFilterProxyModel(tableCard);
    m_tabs[tabIdx].proxyModel->setSourceModel(m_tabs[tabIdx].tableModel);
    m_tabs[tabIdx].proxyModel->setFilterKeyColumn(-1);
    m_tabs[tabIdx].proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);

    m_tabs[tabIdx].tableDelegate = new LogisticsTableDelegate(tabIdx, tableCard);

    HoverTableView *tv = m_tabs[tabIdx].tableView;
    tv->setModel(m_tabs[tabIdx].proxyModel);
    tv->setLogisticsDelegate(m_tabs[tabIdx].tableDelegate);
    tv->setSelectionBehavior(QAbstractItemView::SelectRows);
    tv->setSelectionMode(QAbstractItemView::SingleSelection);
    tv->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tv->setSortingEnabled(true);
    tv->sortByColumn(-1, Qt::AscendingOrder); // Preserve natural sheet order (newest first) until user clicks a header
    tv->setShowGrid(false);
    tv->setWordWrap(false);
    tv->setFrameShape(QFrame::NoFrame);
    tv->verticalHeader()->setVisible(false);
    tv->verticalHeader()->setDefaultSectionSize(42);
    tv->horizontalHeader()->setHighlightSections(false);
    tv->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    tv->horizontalHeader()->setStretchLastSection(false);
    tv->horizontalHeader()->setMinimumSectionSize(64);

    connect(m_tabs[tabIdx].tableDelegate, &LogisticsTableDelegate::crossActionRequested,
            this, &MainWindow::handleCrossAction);
    connect(m_tabs[tabIdx].tableDelegate, &LogisticsTableDelegate::clearActionRequested,
            this, &MainWindow::handleClearAction);

    // Balanced column proportions — NEVER stretch the Cross action column!
    QHeaderView *hh = tv->horizontalHeader();
    if (tabIdx == 0) {
        // 0:Client, 1:IFL-CLIENT, 2:Invoice No, 3:Ref No, 4:Invoice Date, 5:Container, 6:Bill, 7:Gross, 8:Cross Border
        hh->setSectionResizeMode(0, QHeaderView::Stretch);
        hh->setSectionResizeMode(1, QHeaderView::Interactive);
        hh->setSectionResizeMode(2, QHeaderView::Interactive);
        hh->setSectionResizeMode(3, QHeaderView::Interactive);
        hh->setSectionResizeMode(4, QHeaderView::Interactive);
        hh->setSectionResizeMode(5, QHeaderView::Stretch);
        hh->setSectionResizeMode(6, QHeaderView::Interactive);
        hh->setSectionResizeMode(7, QHeaderView::Interactive);
        hh->setSectionResizeMode(8, QHeaderView::Fixed);

        tv->setColumnWidth(1, 115);
        tv->setColumnWidth(2, 125);
        tv->setColumnWidth(3, 115);
        tv->setColumnWidth(4, 110);
        tv->setColumnWidth(6, 130);
        tv->setColumnWidth(7, 115);
        tv->setColumnWidth(8, 152);
        if (auto *grossHdr = m_tabs[tabIdx].tableModel->horizontalHeaderItem(7)) {
            grossHdr->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        }
    } else {
        // 0:N.O, 1:Client Name, 2:Invoice No, 3:Ref No, 4:Invoice Date, 5:Cross Border
        hh->setSectionResizeMode(0, QHeaderView::Fixed);
        hh->setSectionResizeMode(1, QHeaderView::Stretch);
        hh->setSectionResizeMode(2, QHeaderView::Stretch);
        hh->setSectionResizeMode(3, QHeaderView::Stretch);
        hh->setSectionResizeMode(4, QHeaderView::Interactive);
        hh->setSectionResizeMode(5, QHeaderView::Fixed);

        tv->setColumnWidth(0, 72);
        tv->setColumnWidth(4, 150);
        tv->setColumnWidth(5, 160);
    }

    vCard->addWidget(tv, 1);
    vTab->addWidget(tableCard, 1);

    // Connections
    connect(m_tabs[tabIdx].fetchBtn, &QPushButton::clicked, this, [this, tabIdx]() {
        fetchSheetData(m_tabs[tabIdx].sheetName);
    });
    connect(m_tabs[tabIdx].filterEdit, &QLineEdit::textChanged, this, [this, tabIdx](const QString& text) {
        if (text.isEmpty()) {
            m_tabs[tabIdx].proxyModel->setFilterRegularExpression(QRegularExpression());
        } else {
            m_tabs[tabIdx].proxyModel->setFilterRegularExpression(
                QRegularExpression(QRegularExpression::escape(text), QRegularExpression::CaseInsensitiveOption));
        }
        updateRowCountLabel(tabIdx);
    });
    connect(m_tabs[tabIdx].proxyModel, &QSortFilterProxyModel::layoutChanged, this, [this, tabIdx]() {
        updateRowCountLabel(tabIdx);
    });
    connect(m_tabs[tabIdx].proxyModel, &QSortFilterProxyModel::modelReset, this, [this, tabIdx]() {
        updateRowCountLabel(tabIdx);
    });
    connect(m_tabs[tabIdx].proxyModel, &QSortFilterProxyModel::rowsInserted, this, [this, tabIdx]() {
        updateRowCountLabel(tabIdx);
    });
    connect(m_tabs[tabIdx].proxyModel, &QSortFilterProxyModel::rowsRemoved, this, [this, tabIdx]() {
        updateRowCountLabel(tabIdx);
    });

    return container;
}

void MainWindow::updateRowCountLabel(int tabIdx) {
    if (tabIdx < 0 || tabIdx >= m_tabs.size()) return;
    SheetTabInfo& tab = m_tabs[tabIdx];
    if (!tab.rowCountLabel || !tab.tableModel || !tab.proxyModel) return;

    int total = tab.tableModel->rowCount();
    int visible = tab.proxyModel->rowCount();
    if (visible == total) {
        tab.rowCountLabel->setText(QString("%1 rows").arg(total));
    } else {
        tab.rowCountLabel->setText(QString("%1 of %2 rows").arg(visible).arg(total));
    }

    if (tab.navBtn) {
        tab.navBtn->setText(total > 0 ? QString("%1  (%2)").arg(tab.tabTitle).arg(total) : tab.tabTitle);
    }
}

void MainWindow::browseImage() {
    QString fileName = QFileDialog::getOpenFileName(this, "Select Image", "", "Images (*.png *.jpg *.jpeg)");
    if (!fileName.isEmpty()) {
        m_imgPathEdit->setText(fileName);
        m_idsEdit->setFocus();
        m_idsEdit->selectAll();
    }
}

void MainWindow::startProcessing() {
    QString imgPath = m_imgPathEdit->text().trimmed();
    QString idsRaw = m_idsEdit->text().trimmed();

    if (imgPath.isEmpty() || idsRaw.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please select an image and enter at least one ID.");
        return;
    }

    if (imgPath.startsWith("file:///")) {
        imgPath = QUrl(imgPath).toLocalFile();
    }

    QStringList ids = idsRaw.split(QRegularExpression("[,\\n]+"), Qt::SkipEmptyParts);
    for (QString& id : ids) id = id.trimmed();

    m_processBtn->setEnabled(false);
    m_processBtn->setText("Processing...");
    log(QString("Starting process for %1 IDs...").arg(ids.size()));

    m_geminiClient->processImage(imgPath, ids);
}

void MainWindow::onGeminiFinished(const QList<DataRow>& rows) {
    if (rows.isEmpty()) {
        log("Error: Gemini could not extract any data.");
        m_processBtn->setEnabled(true);
        m_processBtn->setText("Extract & Sync");
        return;
    }

    QList<DataRow> newRows;
    int skipCount = 0;
    for (const auto& row : rows) {
        if (m_dbManager->existsLocally(row.bill, row.container_no, row.invoice_no)) {
            log(QString("Skipping: BILL '%1' already exists.").arg(row.bill));
            skipCount++;
        } else {
            newRows.append(row);
        }
    }

    if (!newRows.isEmpty()) {
        m_dbManager->saveBatch(newRows);
        m_sheetsClient->appendRows(newRows);
    } else {
        log(QString("Process complete. All %1 rows already exist.").arg(skipCount));
        m_processBtn->setEnabled(true);
        m_processBtn->setText("Extract & Sync");
    }
}

void MainWindow::onGeminiError(const QString& message) {
    log("GEMINI ERROR: " + message);
    m_processBtn->setEnabled(true);
    m_processBtn->setText("Extract & Sync");
}

void MainWindow::onGoogleFinished() {
    log("Process complete successfully.");
    m_processBtn->setEnabled(true);
    m_processBtn->setText("Extract & Sync");
    if (m_currentTabIdx >= 0 && m_currentTabIdx < m_tabs.size()) {
        fetchSheetData(m_tabs[m_currentTabIdx].sheetName);
    } else {
        fetchSheetData("2026");
    }
}

void MainWindow::onGoogleError(const QString& message) {
    log("GOOGLE ERROR: " + message);
    m_processBtn->setEnabled(true);
    m_processBtn->setText("Extract & Sync");
    for (int i = 0; i < m_tabs.size(); ++i) {
        m_tabs[i].pendingColorRows.clear();
        if (m_tabs[i].fetchBtn) {
            m_tabs[i].fetchBtn->setEnabled(true);
            m_tabs[i].fetchBtn->setText(QString("Sync %1").arg(m_tabs[i].tabTitle));
        }
    }
}

void MainWindow::log(const QString& message) {
    if (m_logEdit) {
        m_logEdit->appendPlainText("> " + message);
    }
    if (m_statusMessageLabel) {
        m_statusMessageLabel->setText(message);
    }
}

void MainWindow::fetchSheetData(const QString& sheetName) {
    int tabIdx = -1;
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (m_tabs[i].sheetName == sheetName || m_tabs[i].tabTitle == sheetName) {
            tabIdx = i;
            break;
        }
    }
    if (tabIdx == -1) tabIdx = 0;

    SheetTabInfo& tab = m_tabs[tabIdx];
    tab.fetchTimer.start();
    tab.fetchBtn->setEnabled(false);
    tab.fetchBtn->setText("Syncing...");

    if (tab.cachedRows.isEmpty()) {
        log(QString("Cold sync: fetching full '%1' sheet...").arg(tab.sheetName));
        m_sheetsClient->fetchSheetData(tab.sheetName, tab.fetchRange);
    } else {
        log(QString("Fast delta sync: scanning '%1' values...").arg(tab.sheetName));
        m_sheetsClient->fetchSheetValues(tab.sheetName, tab.fetchRange);
    }
}

bool MainWindow::isRowActiveForColorCheck(int tabIdx, const QList<CellData>& row, const QString& todayStr) {
    if (row.isEmpty()) return false;

    if (tabIdx == 0) {
        const QString client = row.size() > 1 ? row[1].value : QString();
        const QString invNo = row.size() > 2 ? row[2].value : QString();
        const QString refNo = row.size() > 3 ? row[3].value : QString();
        if (client.compare("client", Qt::CaseInsensitive) == 0 ||
            invNo.compare("invoice_no", Qt::CaseInsensitive) == 0 ||
            invNo.compare("invoice", Qt::CaseInsensitive) == 0 ||
            invNo.compare("invoice no", Qt::CaseInsensitive) == 0) {
            return false;
        }
        if (client.isEmpty() && invNo.isEmpty() && refNo.isEmpty()) return false;

        if (row.size() > 3 && isRedColor(row[3].bgColor)) return true;

        QString crossVal = row.size() > 6 ? row[6].value : QString();
        formatDateIfSerial(crossVal);
        if (crossVal.trimmed().isEmpty()) return true;
        if (crossVal.compare(todayStr, Qt::CaseInsensitive) == 0) return true;
        if (row.size() > 6 && isGreenColor(row[6].bgColor)) return true;

        const QString containerVal = row.size() > 8 ? row[8].value : QString();
        const QString billVal = row.size() > 9 ? row[9].value : QString();
        if (containerVal.trimmed().isEmpty() || billVal.trimmed().isEmpty()) return true;

        return false;
    } else {
        const QString noVal = row.size() > 0 ? row[0].value : QString();
        const QString clientName = row.size() > 1 ? row[1].value : QString();
        const QString invNo = row.size() > 5 ? row[5].value : QString();
        const QString refNo = row.size() > 6 ? row[6].value : QString();
        if (noVal.compare("n.o", Qt::CaseInsensitive) == 0 ||
            noVal.compare("no", Qt::CaseInsensitive) == 0 ||
            invNo.compare("invoice no", Qt::CaseInsensitive) == 0 ||
            invNo.compare("invoice_no", Qt::CaseInsensitive) == 0 ||
            clientName.compare("client name", Qt::CaseInsensitive) == 0) {
            return false;
        }
        if (invNo.isEmpty() && refNo.isEmpty()) return false;

        if (row.size() > 6 && isRedColor(row[6].bgColor)) return true;

        QString crossVal = row.size() > 9 ? row[9].value : QString();
        formatDateIfSerial(crossVal);
        if (crossVal.trimmed().isEmpty()) return true;
        if (crossVal.compare(todayStr, Qt::CaseInsensitive) == 0) return true;
        if (row.size() > 9 && isGreenColor(row[9].bgColor)) return true;

        return false;
    }
}

QStringList MainWindow::coalesceRowRanges(const QString& sheetName, const QString& lastColLetter, const QList<int>& rows, int maxGap) {
    QStringList ranges;
    if (rows.isEmpty()) return ranges;

    QString sheetRef = sheetName.contains(' ') ? QString("'%1'").arg(sheetName) : sheetName;
    int rangeStart = rows.first();
    int rangeEnd = rows.first();

    for (int i = 1; i < rows.size(); ++i) {
        int r = rows[i];
        if (r <= rangeEnd + maxGap) {
            rangeEnd = r;
        } else {
            ranges.append(QString("%1!A%2:%3%4").arg(sheetRef).arg(rangeStart + 1).arg(lastColLetter).arg(rangeEnd + 1));
            rangeStart = r;
            rangeEnd = r;
        }
    }
    ranges.append(QString("%1!A%2:%3%4").arg(sheetRef).arg(rangeStart + 1).arg(lastColLetter).arg(rangeEnd + 1));
    return ranges;
}

bool MainWindow::isRedColor(const QColor& color) {
    if (!color.isValid()) return false;
    int r = color.red();
    int g = color.green();
    int b = color.blue();
    return (r > g + 15 && r > b + 15);
}

bool MainWindow::isGreenColor(const QColor& color) {
    if (!color.isValid()) return false;
    int r = color.red();
    int g = color.green();
    int b = color.blue();
    return (g > r + 8 && g > b + 8);
}

void MainWindow::formatDateIfSerial(QString& val) {
    bool ok;
    double serial = val.toDouble(&ok);
    if (ok && serial > 30000 && serial < 60000) {
        QDate baseDate(1899, 12, 30);
        val = QLocale::c().toString(baseDate.addDays(static_cast<qint64>(serial)), "dd-MMM-yyyy");
    }
}

void MainWindow::onDataFetched(const QString& sheetName, const QList<QList<CellData>>& rows) {
    m_dbManager->saveSheetCache(sheetName, rows);

    int tabIdx = -1;
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (m_tabs[i].sheetName == sheetName || m_tabs[i].tabTitle == sheetName) {
            tabIdx = i;
            break;
        }
    }

    if (tabIdx != -1) {
        m_tabs[tabIdx].cachedRows = rows;
        populateSheetData(tabIdx, m_tabs[tabIdx].cachedRows);
        m_tabs[tabIdx].fetchBtn->setEnabled(true);
        m_tabs[tabIdx].fetchBtn->setText(QString("Sync %1").arg(m_tabs[tabIdx].tabTitle));
        log(QString("Full sync complete for '%1' in %2 ms (%3 rows).")
            .arg(m_tabs[tabIdx].tabTitle)
            .arg(m_tabs[tabIdx].fetchTimer.elapsed())
            .arg(rows.size()));
    }
}

void MainWindow::onValuesFetched(const QString& sheetName, const QList<QStringList>& valueRows) {
    int tabIdx = -1;
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (m_tabs[i].sheetName == sheetName || m_tabs[i].tabTitle == sheetName) {
            tabIdx = i;
            break;
        }
    }
    if (tabIdx == -1) return;

    SheetTabInfo& tab = m_tabs[tabIdx];
    const QList<QList<CellData>>& oldRows = tab.cachedRows;
    const int oldCount = oldRows.size();
    const int newCount = valueRows.size();
    const QString todayStr = QDate::currentDate().toString("dd-MMM-yyyy");
    const int recentTailWindow = 30;

    QList<QList<CellData>> mergedRows;
    mergedRows.reserve(newCount);

    QList<int> changedValueRows;
    QList<int> rowsNeedingColors;

    for (int r = 0; r < newCount; ++r) {
        const QStringList& newVals = valueRows[r];
        bool valuesIdentical = false;

        if (r < oldCount) {
            const QList<CellData>& oldRow = oldRows[r];
            const int maxCols = std::max(newVals.size(), oldRow.size());
            valuesIdentical = true;
            for (int c = 0; c < maxCols; ++c) {
                const QString newV = (c < newVals.size()) ? newVals[c] : QString();
                const QString oldV = (c < oldRow.size()) ? oldRow[c].value : QString();
                if (newV != oldV) {
                    valuesIdentical = false;
                    break;
                }
            }
        }

        if (valuesIdentical) {
            mergedRows.append(oldRows[r]);
            if (r >= newCount - recentTailWindow || isRowActiveForColorCheck(tabIdx, oldRows[r], todayStr)) {
                rowsNeedingColors.append(r);
            }
        } else {
            QList<CellData> newRow;
            newRow.reserve(newVals.size());
            for (int c = 0; c < newVals.size(); ++c) {
                QColor preservedColor = Qt::white;
                if (r < oldCount && c < oldRows[r].size()) {
                    preservedColor = oldRows[r][c].bgColor;
                }
                newRow.append(CellData{newVals[c], preservedColor});
            }
            mergedRows.append(std::move(newRow));
            changedValueRows.append(r);
            rowsNeedingColors.append(r);
        }
    }

    tab.cachedRows = std::move(mergedRows);
    const bool rowsTruncated = (newCount < oldCount);

    if (!changedValueRows.isEmpty() || rowsTruncated) {
        m_dbManager->patchSheetCache(tab.sheetName, changedValueRows, tab.cachedRows, rowsTruncated ? newCount : -1);
        populateSheetData(tabIdx, tab.cachedRows);
    }

    if (rowsNeedingColors.isEmpty()) {
        tab.fetchBtn->setEnabled(true);
        tab.fetchBtn->setText(QString("Sync %1").arg(tab.tabTitle));
        log(QString("Fast delta sync complete for '%1' in %2 ms (0 changes).")
            .arg(tab.tabTitle)
            .arg(tab.fetchTimer.elapsed()));
        return;
    }

    QStringList colorRanges;
    if (newCount > 50 && rowsNeedingColors.size() > (newCount * 6) / 10) {
        QString sheetRef = tab.sheetName.contains(' ') ? QString("'%1'").arg(tab.sheetName) : tab.sheetName;
        colorRanges.append(QString("%1!A1:%2%3").arg(sheetRef).arg(tab.lastColLetter).arg(newCount));
    } else {
        colorRanges = coalesceRowRanges(tab.sheetName, tab.lastColLetter, rowsNeedingColors, 5);
        if (colorRanges.size() > 35) {
            colorRanges = coalesceRowRanges(tab.sheetName, tab.lastColLetter, rowsNeedingColors, 20);
        }
    }

    tab.pendingColorRows = rowsNeedingColors;
    log(QString("Values diffed in %1 ms (%2 row(s) changed). Fetching colors for %3/%4 row(s) in %5 range(s)...")
        .arg(tab.fetchTimer.elapsed())
        .arg(changedValueRows.size())
        .arg(rowsNeedingColors.size())
        .arg(newCount)
        .arg(colorRanges.size()));
    m_sheetsClient->fetchRowColors(tab.sheetName, colorRanges);
}

void MainWindow::onColorsFetched(const QString& sheetName, const QMap<int, QList<QColor>>& rowColors) {
    int tabIdx = -1;
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (m_tabs[i].sheetName == sheetName || m_tabs[i].tabTitle == sheetName) {
            tabIdx = i;
            break;
        }
    }
    if (tabIdx == -1) return;

    SheetTabInfo& tab = m_tabs[tabIdx];
    QList<int> colorChangedRows;

    for (int r : tab.pendingColorRows) {
        if (r < 0 || r >= tab.cachedRows.size()) continue;

        const QList<QColor> newColors = rowColors.value(r);
        QList<CellData>& row = tab.cachedRows[r];
        const int maxCols = std::max(row.size(), newColors.size());
        bool rowModified = false;

        for (int c = 0; c < maxCols; ++c) {
            const QColor targetColor = (c < newColors.size()) ? newColors[c] : Qt::white;
            if (c < row.size()) {
                if (row[c].bgColor != targetColor) {
                    row[c].bgColor = targetColor;
                    rowModified = true;
                }
            } else if (targetColor != Qt::white) {
                while (row.size() < c) {
                    row.append(CellData{"", Qt::white});
                }
                row.append(CellData{"", targetColor});
                rowModified = true;
            }
        }

        if (rowModified) {
            colorChangedRows.append(r);
        }
    }

    tab.pendingColorRows.clear();

    if (!colorChangedRows.isEmpty()) {
        m_dbManager->patchSheetCache(tab.sheetName, colorChangedRows, tab.cachedRows, -1);
        populateSheetData(tabIdx, tab.cachedRows);
    }

    tab.fetchBtn->setEnabled(true);
    tab.fetchBtn->setText(QString("Sync %1").arg(tab.tabTitle));
    log(QString("Delta sync complete for '%1' in %2 ms (%3 color-updated row(s)).")
        .arg(tab.tabTitle)
        .arg(tab.fetchTimer.elapsed())
        .arg(colorChangedRows.size()));
}

void MainWindow::populateSheetData(int tabIdx, const QList<QList<CellData>>& rows) {
    if (tabIdx < 0 || tabIdx >= m_tabs.size()) return;
    SheetTabInfo& tab = m_tabs[tabIdx];
    if (tab.tableView) tab.tableView->setUpdatesEnabled(false);
    tab.tableModel->removeRows(0, tab.tableModel->rowCount());

    int totalRows = rows.size();
    const QString todayStr = QDate::currentDate().toString("dd-MMM-yyyy");
    QStringList redInvoices;
    QStringList crossTodayInvoices;
    QStringList undecidedInvoices;

    if (tabIdx == 0) {
        for (int i = totalRows - 1; i >= 0; --i) {
            const QList<CellData>& row = rows[i];
            if (row.isEmpty()) continue;
            int originalRowIndex = i + 1;

            CellData c_client = row.size() > 1 ? row[1] : CellData{"", Qt::white};
            CellData c_invNo = row.size() > 2 ? row[2] : CellData{"", Qt::white};
            CellData c_refNo = row.size() > 3 ? row[3] : CellData{"", Qt::white};
            CellData c_invDate = row.size() > 5 ? row[5] : CellData{"", Qt::white};
            formatDateIfSerial(c_invDate.value);

            CellData c_crossBorder = row.size() > 6 ? row[6] : CellData{"", Qt::white};
            formatDateIfSerial(c_crossBorder.value);

            CellData c_container2026 = row.size() > 8 ? row[8] : CellData{"", Qt::white};
            CellData c_bill2026 = row.size() > 9 ? row[9] : CellData{"", Qt::white};
            CellData c_iflClient2026 = row.size() > 10 ? row[10] : CellData{"", Qt::white};
            CellData c_grossAmount = row.size() > 12 ? row[12] : CellData{"", Qt::white};

            if (c_client.value.toLower() == "client" || c_invNo.value.toLower() == "invoice_no" || c_invNo.value.toLower() == "invoice") continue;
            if (c_client.value.isEmpty() && c_invNo.value.isEmpty() && c_refNo.value.isEmpty()) continue;

            QList<QStandardItem*> items;
            auto addItem = [&](const CellData& cell, bool isFirst = false, const QString& invoiceId = "") {
                QStandardItem* item = new QStandardItem(cell.value);
                if (cell.bgColor != Qt::white) {
                    item->setBackground(cell.bgColor);
                }
                if (isFirst) {
                    item->setData(originalRowIndex, Qt::UserRole + 1);
                    item->setData(invoiceId, Qt::UserRole + 2);
                }
                items.append(item);
            };

            addItem(c_client, true, c_invNo.value.trimmed());
            addItem(c_iflClient2026);
            addItem(c_invNo);
            addItem(c_refNo);
            addItem(c_invDate);
            addItem(c_container2026);
            addItem(c_bill2026);
            addItem(c_grossAmount);
            addItem(c_crossBorder);

            tab.tableModel->appendRow(items);
        }

        for (int i = 0; i < rows.size(); ++i) {
            const QList<CellData>& row = rows[i];
            if (row.isEmpty()) continue;

            CellData c_client = row.size() > 1 ? row[1] : CellData{"", Qt::white};
            CellData c_invNo = row.size() > 2 ? row[2] : CellData{"", Qt::white};
            CellData c_ref = row.size() > 3 ? row[3] : CellData{"", Qt::white};
            CellData c_crossBorder = row.size() > 6 ? row[6] : CellData{"", Qt::white};

            if (c_client.value.toLower() == "client" || c_invNo.value.toLower() == "invoice_no" || c_invNo.value.toLower() == "invoice" || c_invNo.value.toLower() == "invoice no") continue;
            if (c_client.value.isEmpty() && c_invNo.value.isEmpty() && c_ref.value.isEmpty()) continue;

            QString invoiceVal = c_invNo.value.trimmed();
            if (invoiceVal.isEmpty()) continue;

            if (isRedColor(c_ref.bgColor)) {
                redInvoices.append(invoiceVal);
            } else {
                QString crossVal = c_crossBorder.value;
                formatDateIfSerial(crossVal);
                bool isCrossingToday = (crossVal.compare(todayStr, Qt::CaseInsensitive) == 0) || isGreenColor(c_crossBorder.bgColor);

                if (isCrossingToday) {
                    crossTodayInvoices.append(invoiceVal);
                } else if (crossVal.trimmed().isEmpty()) {
                    undecidedInvoices.append(invoiceVal);
                }
            }
        }
    } else if (tabIdx == 1) {
        for (int i = totalRows - 1; i >= 0; --i) {
            const QList<CellData>& row = rows[i];
            if (row.isEmpty()) continue;
            int originalRowIndex = i + 1;

            CellData c_no = row.size() > 0 ? row[0] : CellData{"", Qt::white};
            CellData c_clientName = row.size() > 1 ? row[1] : CellData{"", Qt::white};
            CellData c_invoiceNo = row.size() > 5 ? row[5] : CellData{"", Qt::white};
            CellData c_refNo = row.size() > 6 ? row[6] : CellData{"", Qt::white};
            CellData c_invoiceDate = row.size() > 8 ? row[8] : CellData{"", Qt::white};
            formatDateIfSerial(c_invoiceDate.value);

            CellData c_cross = row.size() > 9 ? row[9] : CellData{"", Qt::white};
            formatDateIfSerial(c_cross.value);

            if (c_no.value.toLower() == "n.o" || c_no.value.toLower() == "no" || c_invoiceNo.value.toLower() == "invoice no" || c_invoiceNo.value.toLower() == "invoice_no" || c_clientName.value.toLower() == "client name") continue;
            if (c_clientName.value.isEmpty() && c_invoiceNo.value.isEmpty() && c_refNo.value.isEmpty()) continue;

            QList<QStandardItem*> items;
            auto addItem = [&](const CellData& cell, bool isFirst = false, const QString& invoiceId = "") {
                QStandardItem* item = new QStandardItem(cell.value);
                if (cell.bgColor != Qt::white) {
                    item->setBackground(cell.bgColor);
                }
                if (isFirst) {
                    item->setData(originalRowIndex, Qt::UserRole + 1);
                    item->setData(invoiceId, Qt::UserRole + 2);
                }
                items.append(item);
            };

            addItem(c_no, true, c_invoiceNo.value.trimmed());
            addItem(c_clientName);
            addItem(c_invoiceNo);
            addItem(c_refNo);
            addItem(c_invoiceDate);
            addItem(c_cross);

            tab.tableModel->appendRow(items);
        }

        for (int i = 0; i < rows.size(); ++i) {
            const QList<CellData>& row = rows[i];
            if (row.isEmpty()) continue;

            CellData c_no = row.size() > 0 ? row[0] : CellData{"", Qt::white};
            CellData c_clientName = row.size() > 1 ? row[1] : CellData{"", Qt::white};
            CellData c_invoiceNo = row.size() > 5 ? row[5] : CellData{"", Qt::white};
            CellData c_refNo = row.size() > 6 ? row[6] : CellData{"", Qt::white};
            CellData c_cross = row.size() > 9 ? row[9] : CellData{"", Qt::white};

            if (c_no.value.toLower() == "n.o" || c_no.value.toLower() == "no" || c_invoiceNo.value.toLower() == "invoice no" || c_invoiceNo.value.toLower() == "invoice_no" || c_clientName.value.toLower() == "client name") continue;
            if (c_invoiceNo.value.isEmpty() && c_refNo.value.isEmpty()) continue;

            QString invoiceVal = c_invoiceNo.value.trimmed();
            if (invoiceVal.isEmpty()) continue;

            if (isRedColor(c_refNo.bgColor)) {
                redInvoices.append(invoiceVal);
            } else {
                QString crossVal = c_cross.value;
                formatDateIfSerial(crossVal);
                bool isCrossingToday = (crossVal.compare(todayStr, Qt::CaseInsensitive) == 0) || isGreenColor(c_cross.bgColor);

                if (isCrossingToday) {
                    crossTodayInvoices.append(invoiceVal);
                } else if (crossVal.trimmed().isEmpty()) {
                    undecidedInvoices.append(invoiceVal);
                }
            }
        }
    }

    if (tab.tableView) tab.tableView->setUpdatesEnabled(true);
    log(QString("Loaded %1 rows for '%2'.").arg(tab.tableModel->rowCount()).arg(tab.tabTitle));

    // Deduplicate alert lists
    QStringList uniqueRedInvoices;
    for (const QString& inv : redInvoices) {
        if (!uniqueRedInvoices.contains(inv)) uniqueRedInvoices.append(inv);
    }

    QStringList uniqueUndecidedInvoices;
    for (const QString& inv : undecidedInvoices) {
        if (!uniqueUndecidedInvoices.contains(inv) && !uniqueRedInvoices.contains(inv)) {
            uniqueUndecidedInvoices.append(inv);
        }
    }

    QStringList uniqueCrossTodayInvoices;
    for (const QString& inv : crossTodayInvoices) {
        if (!uniqueCrossTodayInvoices.contains(inv)) uniqueCrossTodayInvoices.append(inv);
    }

    // Update KPI Cards
    if (tab.totalCard) tab.totalCard->setCount(tab.tableModel->rowCount());
    if (tab.redCard) tab.redCard->setCount(uniqueRedInvoices.size());
    if (tab.undecidedCard) tab.undecidedCard->setCount(uniqueUndecidedInvoices.size());
    if (tab.todayCard) tab.todayCard->setCount(uniqueCrossTodayInvoices.size());

    // Helper to populate a badge drawer grid
    auto populateBadges = [&](QFrame* frame, QGridLayout* grid, const QStringList& list, const QString& badgeType, auto slotFn) {
        QLayoutItem *child;
        while ((child = grid->takeAt(0)) != nullptr) {
            if (child->widget()) child->widget()->deleteLater();
            delete child;
        }
        const int colCount = 9;
        for (int idx = 0; idx < list.size(); ++idx) {
            const QString& invNo = list[idx];
            QPushButton *badge = new QPushButton(invNo, frame);
            badge->setCursor(Qt::PointingHandCursor);
            badge->setProperty("tabIdx", tabIdx);
            badge->setProperty("invoiceNo", invNo);
            badge->setProperty("badge", badgeType);
            connect(badge, &QPushButton::clicked, this, slotFn);
            grid->addWidget(badge, idx / colCount, idx % colCount, Qt::AlignLeft | Qt::AlignVCenter);
        }
        grid->setColumnStretch(colCount, 1);
    };

    tab.redInvoiceCountLabel->setText(QString("%1 red invoice(s) yet to cross border — click any invoice pill to filter").arg(uniqueRedInvoices.size()));
    populateBadges(tab.redInvoiceFrame, tab.redBadgesLayout, uniqueRedInvoices, "red", &MainWindow::onRedBadgeClicked);

    tab.undecidedDateCountLabel->setText(QString("%1 invoice(s) with blank crossing date — click any invoice pill to filter").arg(uniqueUndecidedInvoices.size()));
    populateBadges(tab.undecidedDateFrame, tab.undecidedDateBadgesLayout, uniqueUndecidedInvoices, "amber", &MainWindow::onUndecidedDateBadgeClicked);

    tab.crossTodayCountLabel->setText(QString("%1 invoice(s) crossing today — click any invoice pill to filter").arg(uniqueCrossTodayInvoices.size()));
    populateBadges(tab.crossTodayFrame, tab.crossTodayBadgesLayout, uniqueCrossTodayInvoices, "green", &MainWindow::onCrossTodayBadgeClicked);

    // If active drawer became empty after sync, auto-collapse it
    if ((tab.activeDrawer == 1 && uniqueRedInvoices.isEmpty()) ||
        (tab.activeDrawer == 2 && uniqueUndecidedInvoices.isEmpty()) ||
        (tab.activeDrawer == 3 && uniqueCrossTodayInvoices.isEmpty())) {
        setAlertDrawer(tabIdx, 0);
    }

    updateRowCountLabel(tabIdx);
    updateTabActionButtons(tabIdx);
}

void MainWindow::toggleConfig() {
    bool opening = !m_configGroup->isVisible();
    m_configGroup->setVisible(opening);
    m_toggleConfigBtn->setProperty("active", opening);
    refreshWidgetStyle(m_toggleConfigBtn);
    refreshHeaderIcons();
}

void MainWindow::toggleLog() {
    bool opening = !m_logGroup->isVisible();
    m_logGroup->setVisible(opening);
    m_toggleLogBtn->setProperty("active", opening);
    refreshWidgetStyle(m_toggleLogBtn);
    refreshHeaderIcons();
}

void MainWindow::toggleAiInput() {
    bool opening = !m_aiInputGroup->isVisible();
    m_aiInputGroup->setVisible(opening);
    m_toggleAiInputBtn->setProperty("active", opening);
    refreshWidgetStyle(m_toggleAiInputBtn);
    refreshHeaderIcons();
    if (opening) {
        if (m_imgPathEdit->text().trimmed().isEmpty()) {
            m_imgPathEdit->setFocus();
            m_imgPathEdit->selectAll();
        } else {
            m_idsEdit->setFocus();
            m_idsEdit->selectAll();
        }
    }
}

void MainWindow::toggleEditMode() {
    m_isEditMode = !m_isEditMode;
    if (m_isEditMode) {
        m_toggleEditModeBtn->setText("Edit: ON");
        m_toggleEditModeBtn->setProperty("variant", "warning");
        log("Edit mode enabled. Revision & clear controls are now visible.");
    } else {
        m_toggleEditModeBtn->setText("Edit: OFF");
        m_toggleEditModeBtn->setProperty("variant", "");
        log("Edit mode disabled.");
    }
    refreshWidgetStyle(m_toggleEditModeBtn);
    refreshHeaderIcons();
    updateActionButtons();
}

void MainWindow::saveConfig() {
    m_geminiApiKey = m_geminiKeyEdit->text().trimmed();
    m_aiModelName = m_aiModelEdit->text().trimmed();
    m_spreadsheetId = m_spreadsheetIdEdit->text().trimmed();
    m_googleSecretData = m_googleSecretEdit->toPlainText().trimmed();

    if (m_geminiApiKey.isEmpty() || m_aiModelName.isEmpty() || m_spreadsheetId.isEmpty() || m_googleSecretData.isEmpty()) {
        QMessageBox::warning(this, "Error", "All fields are required.");
        return;
    }

    QString baseDir = QCoreApplication::applicationDirPath();
    #ifdef QT_DEBUG
    baseDir = QDir::currentPath();
    #endif

    QSettings settings(baseDir + "/config.ini", QSettings::IniFormat);
    settings.beginGroup("Credentials");
    settings.setValue("GeminiApiKey", m_geminiApiKey);
    settings.setValue("AiModelName", m_aiModelName);
    settings.setValue("SpreadsheetId", m_spreadsheetId);

    if (m_googleSecretData.startsWith("{")) {
        settings.setValue("GoogleSecretJSON", m_googleSecretData);
        settings.remove("GoogleSecretFile");
    } else {
        settings.setValue("GoogleSecretFile", m_googleSecretData);
        settings.remove("GoogleSecretJSON");
    }
    settings.endGroup();
    settings.sync();

    m_geminiClient->setApiKey(m_geminiApiKey);
    m_geminiClient->setModelName(m_aiModelName);
    m_sheetsClient->setSpreadsheetId(m_spreadsheetId);
    m_sheetsClient->setServiceAccountData(m_googleSecretData);

    log("Configuration updated and saved.");
    toggleConfig();
}

void MainWindow::loadConfig() {
    QString baseDir = QCoreApplication::applicationDirPath();
    #ifdef QT_DEBUG
    baseDir = QDir::currentPath();
    #endif

    QString configPath = baseDir + "/config.ini";
    QSettings settings(configPath, QSettings::IniFormat);

    settings.beginGroup("UI");
    m_isDarkMode = settings.value("DarkMode", false).toBool();
    settings.endGroup();

    settings.beginGroup("Credentials");
    m_geminiApiKey = settings.value("GeminiApiKey", "AIzaSyB4HLZDCPhiQj0g3oAKOnIa13Bren9sIIk").toString();
    m_aiModelName = settings.value("AiModelName", "gemini-1.5-flash").toString();
    m_spreadsheetId = settings.value("SpreadsheetId", "1piQv1mpEWWBw3hUITAD2Q5ZHdvnqP38n0OLUbK5Y1Hk").toString();

    if (settings.contains("GoogleSecretJSON")) {
        m_googleSecretData = settings.value("GoogleSecretJSON").toString();
    } else {
        QString secretFile = settings.value("GoogleSecretFile", "secret.json").toString();
        QString fullPath;
        if (QFileInfo(secretFile).isRelative()) {
            fullPath = baseDir + "/" + secretFile;
        } else {
            fullPath = secretFile;
        }
        m_googleSecretData = fullPath;
    }
    settings.endGroup();

    m_geminiKeyEdit->setText(m_geminiApiKey);
    m_aiModelEdit->setText(m_aiModelName);
    m_spreadsheetIdEdit->setText(m_spreadsheetId);

    if (!m_googleSecretData.trimmed().startsWith("{")) {
        QFile file(m_googleSecretData);
        if (file.open(QIODevice::ReadOnly)) {
            m_googleSecretEdit->setPlainText(file.readAll());
        } else {
            m_googleSecretEdit->setPlainText(m_googleSecretData);
        }
    } else {
        m_googleSecretEdit->setPlainText(m_googleSecretData);
    }
}

void MainWindow::updateActionButtons() {
    for (int tabIdx = 0; tabIdx < m_tabs.size(); ++tabIdx) {
        updateTabActionButtons(tabIdx);
    }
}

void MainWindow::updateTabActionButtons(int tabIdx) {
    if (tabIdx < 0 || tabIdx >= m_tabs.size()) return;
    SheetTabInfo& tab = m_tabs[tabIdx];
    int crossCol = tab.crossColumnIndex;

    if (tab.tableDelegate) {
        tab.tableDelegate->setEditMode(m_isEditMode);
    }

    if (tab.tableView) {
        tab.tableView->showColumn(crossCol);
        if (m_isEditMode) {
            tab.tableView->setColumnWidth(crossCol, tabIdx == 0 ? 210 : 178);
        } else {
            tab.tableView->setColumnWidth(crossCol, tabIdx == 0 ? 152 : 160);
        }
        tab.tableView->viewport()->update();
    }
}

void MainWindow::handleCrossAction(int tabIdx, int originalRowIndex, const QString& invoiceId, const QString& currentVal) {
    if (tabIdx < 0 || tabIdx >= m_tabs.size() || originalRowIndex <= 0) return;
    const SheetTabInfo& tab = m_tabs[tabIdx];

    QDialog dialog(this);
    dialog.setWindowTitle(currentVal.isEmpty() ? "Commit Cross Border Date" : "Revise Cross Border Date");
    dialog.setModal(true);
    dialog.setMinimumWidth(400);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(22, 20, 22, 20);
    layout->setSpacing(14);

    QHBoxLayout *titleRow = new QHBoxLayout();
    titleRow->setSpacing(10);
    QLabel *iconLbl = new QLabel(&dialog);
    iconLbl->setFixedSize(36, 36);
    iconLbl->setAlignment(Qt::AlignCenter);
    iconLbl->setStyleSheet(QString("background-color: %1; border-radius: 9px;")
        .arg(m_isDarkMode ? "#172554" : "#eff6ff"));
    iconLbl->setPixmap(UiIcons::get(UiIcons::Type::Calendar, QColor(m_isDarkMode ? "#60a5fa" : "#2563eb"), 18).pixmap(18, 18));

    QVBoxLayout *titleText = new QVBoxLayout();
    titleText->setContentsMargins(0, 0, 0, 0);
    titleText->setSpacing(2);
    QLabel *headerLabel = new QLabel(currentVal.isEmpty()
        ? "Commit Border Crossing Date"
        : "Revise Border Crossing Date", &dialog);
    headerLabel->setObjectName("cardTitle");

    QLabel *subLabel = new QLabel(QString("Invoice <b>%1</b>  ·  %2")
        .arg(invoiceId.toHtmlEscaped(), tab.tabTitle.toHtmlEscaped()), &dialog);
    subLabel->setObjectName("appSubtitle");
    titleText->addWidget(headerLabel);
    titleText->addWidget(subLabel);

    titleRow->addWidget(iconLbl);
    titleRow->addLayout(titleText, 1);
    layout->addLayout(titleRow);

    QDate initialDate = QDate::currentDate();
    if (!currentVal.isEmpty()) {
        QDate parsed = QLocale::c().toDate(currentVal, "dd-MMM-yyyy");
        if (!parsed.isValid()) parsed = QDate::fromString(currentVal, "dd/MM/yyyy");
        if (!parsed.isValid()) parsed = QDate::fromString(currentVal, "dd-MM-yyyy");
        if (parsed.isValid()) initialDate = parsed;
    }

    QDateEdit *dateEdit = new QDateEdit(initialDate, &dialog);
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat("dd-MMM-yyyy");
    dateEdit->setMinimumHeight(38);
    layout->addWidget(dateEdit);

    // Quick-pick date shortcuts
    QHBoxLayout *quickDateLayout = new QHBoxLayout();
    quickDateLayout->setSpacing(8);
    QPushButton *yesterdayBtn = new QPushButton("Yesterday", &dialog);
    QPushButton *todayBtn = new QPushButton("Today", &dialog);
    QPushButton *tomorrowBtn = new QPushButton("Tomorrow", &dialog);
    yesterdayBtn->setProperty("variant", "subtle");
    todayBtn->setProperty("variant", "subtle");
    tomorrowBtn->setProperty("variant", "subtle");
    yesterdayBtn->setCursor(Qt::PointingHandCursor);
    todayBtn->setCursor(Qt::PointingHandCursor);
    tomorrowBtn->setCursor(Qt::PointingHandCursor);
    connect(yesterdayBtn, &QPushButton::clicked, dateEdit, [dateEdit]() { dateEdit->setDate(QDate::currentDate().addDays(-1)); });
    connect(todayBtn, &QPushButton::clicked, dateEdit, [dateEdit]() { dateEdit->setDate(QDate::currentDate()); });
    connect(tomorrowBtn, &QPushButton::clicked, dateEdit, [dateEdit]() { dateEdit->setDate(QDate::currentDate().addDays(1)); });
    quickDateLayout->addWidget(yesterdayBtn, 1);
    quickDateLayout->addWidget(todayBtn, 1);
    quickDateLayout->addWidget(tomorrowBtn, 1);
    layout->addLayout(quickDateLayout);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(8);
    btnLayout->addStretch(1);
    QPushButton *cancelBtn = new QPushButton("Cancel", &dialog);
    cancelBtn->setCursor(Qt::PointingHandCursor);
    QPushButton *okBtn = new QPushButton("Confirm Date", &dialog);
    okBtn->setProperty("variant", "success");
    okBtn->setCursor(Qt::PointingHandCursor);
    okBtn->setDefault(true);

    btnLayout->addWidget(cancelBtn);
    btnLayout->addWidget(okBtn);
    layout->addSpacing(4);
    layout->addLayout(btnLayout);

    connect(okBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QDate selectedDate = dateEdit->date();
        QString dateStr = QLocale::c().toString(selectedDate, "dd-MMM-yyyy");

        QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "Confirm",
            QString("Are you sure you want to mark Invoice \"%1\" as crossed border on %2?").arg(invoiceId).arg(dateStr),
            QMessageBox::Yes | QMessageBox::No
        );

        if (reply == QMessageBox::Yes) {
            QString updateRange;
            if (tab.sheetName.contains(" ")) {
                updateRange = QString("'%1'!%2%3").arg(tab.sheetName).arg(tab.crossColumnLetter).arg(originalRowIndex);
            } else {
                updateRange = QString("%1!%2%3").arg(tab.sheetName).arg(tab.crossColumnLetter).arg(originalRowIndex);
            }
            log(QString("Committing border crossing date %1 for Invoice %2 in %3 (Row %4)...")
                .arg(dateStr).arg(invoiceId).arg(tab.sheetName).arg(originalRowIndex));
            m_sheetsClient->updateCell(updateRange, dateStr);
        }
    }
}

void MainWindow::onRedBadgeClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    int tabIdx = btn->property("tabIdx").toInt();
    if (tabIdx < 0 || tabIdx >= m_tabs.size()) return;

    QString invNo = btn->property("invoiceNo").toString();
    if (m_tabs[tabIdx].filterEdit->text() == invNo) {
        m_tabs[tabIdx].filterEdit->clear();
    } else {
        m_tabs[tabIdx].filterEdit->setText(invNo);
    }
}

void MainWindow::onCrossTodayBadgeClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    int tabIdx = btn->property("tabIdx").toInt();
    if (tabIdx < 0 || tabIdx >= m_tabs.size()) return;

    QString invNo = btn->property("invoiceNo").toString();
    if (m_tabs[tabIdx].filterEdit->text() == invNo) {
        m_tabs[tabIdx].filterEdit->clear();
    } else {
        m_tabs[tabIdx].filterEdit->setText(invNo);
    }
}

void MainWindow::onUndecidedDateBadgeClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    int tabIdx = btn->property("tabIdx").toInt();
    if (tabIdx < 0 || tabIdx >= m_tabs.size()) return;

    QString invNo = btn->property("invoiceNo").toString();
    if (m_tabs[tabIdx].filterEdit->text() == invNo) {
        m_tabs[tabIdx].filterEdit->clear();
    } else {
        m_tabs[tabIdx].filterEdit->setText(invNo);
    }
}

void MainWindow::handleClearAction(int tabIdx, const QString& invoiceId) {
    Q_UNUSED(tabIdx);
    if (invoiceId.isEmpty()) return;

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Confirm Clear",
        QString("Are you sure you want to clear all container data for Invoice \"%1\"? "
                "This will delete matching rows from Google Sheets (CONTAINER sheet) and the local database cache.").arg(invoiceId),
        QMessageBox::Yes | QMessageBox::No
    );

    if (reply == QMessageBox::Yes) {
        log(QString("Clearing container entries locally for Invoice %1...").arg(invoiceId));
        m_dbManager->deleteLocally(invoiceId);

        log(QString("Requesting Google Sheets to clear rows for Invoice %1...").arg(invoiceId));
        m_sheetsClient->deleteContainerRow(invoiceId);
    }
}
