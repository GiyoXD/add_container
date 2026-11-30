#ifndef UICOMPONENTS_H
#define UICOMPONENTS_H

#include <QIcon>
#include <QColor>
#include <QFrame>
#include <QLabel>
#include <QTableView>
#include <QStyledItemDelegate>
#include <QMouseEvent>
#include <QPoint>
#include <QRect>

namespace UiIcons {
    enum class Type {
        Logo,
        Refresh,
        Search,
        Sparkles,
        Lock,
        Edit,
        Terminal,
        Settings,
        Help,
        Sun,
        Moon,
        AlertTriangle,
        Clock,
        CheckCircle,
        Package,
        Calendar,
        Trash,
        Folder,
        ChevronDown,
        ChevronUp
    };

    QIcon get(Type type, const QColor& color, int size = 16);
    QPixmap logoPixmap(int size = 34);
}

class KpiCard : public QFrame {
    Q_OBJECT
public:
    enum class Accent {
        Slate,
        Danger,
        Warning,
        Success
    };

    KpiCard(const QString& title, const QString& subtitle, UiIcons::Type iconType, Accent accent, QWidget *parent = nullptr);

    void setCount(int count);
    void setActive(bool active);
    void setClickable(bool clickable);
    void setDarkMode(bool dark);
    int count() const { return m_count; }

signals:
    void clicked();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    void refreshStyle();

    QLabel *m_iconBadge = nullptr;
    QLabel *m_titleLabel = nullptr;
    QLabel *m_valueLabel = nullptr;
    QLabel *m_subLabel = nullptr;
    QLabel *m_chevronLabel = nullptr;

    UiIcons::Type m_iconType;
    Accent m_accent;
    int m_count = 0;
    bool m_active = false;
    bool m_clickable = true;
    bool m_darkMode = false;
};

class LogisticsTableDelegate : public QStyledItemDelegate {
    Q_OBJECT
public:
    explicit LogisticsTableDelegate(int tabIdx, QObject *parent = nullptr);

    void setHoveredState(int row, const QPoint& viewportPos);
    void setDarkMode(bool dark);
    void setEditMode(bool editMode);
    bool isPointOverActionButton(const QModelIndex &index, const QRect &cellRect, const QPoint &pos) const;

    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) override;

signals:
    void crossActionRequested(int tabIdx, int originalRowIndex, const QString& invoiceId, const QString& currentVal);
    void clearActionRequested(int tabIdx, const QString& invoiceId);

private:
    struct ActionButtonsLayout {
        bool hasPrimary = false;
        bool isRevise = false;
        QString primaryText;
        QRect primaryRect;

        bool hasClear = false;
        QRect clearRect;
    };

    ActionButtonsLayout computeActionButtons(const QRect& cellRect, const QModelIndex& index) const;
    bool isRedTint(const QColor& c) const;
    bool isGreenTint(const QColor& c) const;
    bool isYellowTint(const QColor& c) const;

    int m_tabIdx = 0;
    int m_hoveredRow = -1;
    QPoint m_mousePos = QPoint(-1, -1);
    bool m_darkMode = false;
    bool m_editMode = false;
};

class HoverTableView : public QTableView {
    Q_OBJECT
public:
    explicit HoverTableView(QWidget *parent = nullptr);
    void setLogisticsDelegate(LogisticsTableDelegate *delegate);

protected:
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    LogisticsTableDelegate *m_delegate = nullptr;
    int m_lastHoveredRow = -1;
};

#endif // UICOMPONENTS_H
