#include "UiComponents.h"
#include <QPainter>
#include <QPainterPath>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDate>
#include <QLocale>
#include <QStyle>

namespace UiIcons {

QPixmap logoPixmap(int size) {
    const int dpr = 2;
    QPixmap pm(size * dpr, size * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);

    QLinearGradient grad(0, 0, size, size);
    grad.setColorAt(0.0, QColor("#2563eb"));
    grad.setColorAt(1.0, QColor("#4f46e5"));

    QPainterPath bg;
    bg.addRoundedRect(QRectF(0.5, 0.5, size - 1.0, size - 1.0), 9.0, 9.0);
    p.fillPath(bg, grad);

    // Draw crisp isometric container cube
    p.translate(size / 2.0, size / 2.0);
    const qreal r = size * 0.28;
    QPen pen(Qt::white, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    QPolygonF hex;
    hex << QPointF(0, -r)
        << QPointF(r * 0.88, -r * 0.48)
        << QPointF(r * 0.88, r * 0.48)
        << QPointF(0, r)
        << QPointF(-r * 0.88, r * 0.48)
        << QPointF(-r * 0.88, -r * 0.48);
    p.drawPolygon(hex);

    p.drawLine(QPointF(-r * 0.88, -r * 0.48), QPointF(0, 0));
    p.drawLine(QPointF(r * 0.88, -r * 0.48), QPointF(0, 0));
    p.drawLine(QPointF(0, 0), QPointF(0, r));

    return pm;
}

QIcon get(Type type, const QColor& color, int size) {
    const int dpr = 2;
    QPixmap pm(size * dpr, size * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.scale(size / 24.0, size / 24.0);

    QPen pen(color, 1.9, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    switch (type) {
    case Type::Logo:
        return QIcon(logoPixmap(size));

    case Type::Refresh: {
        p.drawArc(QRectF(4, 4, 16, 16), 35 * 16, 280 * 16);
        QPainterPath arrow;
        arrow.moveTo(19.5, 4.5);
        arrow.lineTo(19.5, 9.5);
        arrow.lineTo(14.5, 9.5);
        p.drawPath(arrow);
        break;
    }
    case Type::Search: {
        p.drawEllipse(QPointF(10.5, 10.5), 6.5, 6.5);
        p.drawLine(QPointF(15.5, 15.5), QPointF(20.5, 20.5));
        break;
    }
    case Type::Sparkles: {
        QPainterPath star;
        star.moveTo(12, 2.5);
        star.quadTo(12, 10.5, 20, 12);
        star.quadTo(12, 13.5, 12, 21.5);
        star.quadTo(12, 13.5, 4, 12);
        star.quadTo(12, 10.5, 12, 2.5);
        p.drawPath(star);
        p.drawLine(QPointF(19, 3.5), QPointF(19, 6.5));
        p.drawLine(QPointF(17.5, 5), QPointF(20.5, 5));
        break;
    }
    case Type::Lock: {
        p.drawRoundedRect(QRectF(5, 11, 14, 10), 2.5, 2.5);
        QPainterPath shackle;
        shackle.moveTo(8, 11);
        shackle.lineTo(8, 8);
        shackle.arcTo(QRectF(8, 4, 8, 8), 180, -180);
        shackle.lineTo(16, 11);
        p.drawPath(shackle);
        break;
    }
    case Type::Edit: {
        QPainterPath penPath;
        penPath.moveTo(16.5, 3.5);
        penPath.lineTo(20.5, 7.5);
        penPath.lineTo(8.5, 19.5);
        penPath.lineTo(4, 20.5);
        penPath.lineTo(5, 16);
        penPath.closeSubpath();
        p.drawPath(penPath);
        p.drawLine(QPointF(13.5, 6.5), QPointF(17.5, 10.5));
        break;
    }
    case Type::Terminal: {
        p.drawRoundedRect(QRectF(3, 4.5, 18, 15), 2.5, 2.5);
        QPainterPath prompt;
        prompt.moveTo(7.5, 9.5);
        prompt.lineTo(10.5, 12);
        prompt.lineTo(7.5, 14.5);
        p.drawPath(prompt);
        p.drawLine(QPointF(12.5, 14.5), QPointF(16.5, 14.5));
        break;
    }
    case Type::Settings: {
        p.drawEllipse(QPointF(12, 12), 3.2, 3.2);
        p.drawEllipse(QPointF(12, 12), 7.5, 7.5);
        for (int i = 0; i < 8; ++i) {
            p.save();
            p.translate(12, 12);
            p.rotate(i * 45.0);
            p.drawLine(QPointF(0, -7.5), QPointF(0, -10.2));
            p.restore();
        }
        break;
    }
    case Type::Help: {
        p.drawEllipse(QPointF(12, 12), 9, 9);
        QPainterPath q;
        q.moveTo(9.4, 9.4);
        q.cubicTo(9.8, 7.2, 14.2, 7.2, 14.4, 9.6);
        q.cubicTo(14.5, 11.4, 12, 11.8, 12, 13.8);
        p.drawPath(q);
        p.setBrush(color);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(12, 16.8), 1.1, 1.1);
        break;
    }
    case Type::Sun: {
        p.drawEllipse(QPointF(12, 12), 4.2, 4.2);
        for (int i = 0; i < 8; ++i) {
            p.save();
            p.translate(12, 12);
            p.rotate(i * 45.0);
            p.drawLine(QPointF(0, -7.2), QPointF(0, -9.8));
            p.restore();
        }
        break;
    }
    case Type::Moon: {
        QPainterPath moon;
        moon.moveTo(19.5, 14.5);
        moon.cubicTo(17.5, 15.8, 14.2, 15.6, 11.6, 13.0);
        moon.cubicTo(9.0, 10.4, 8.8, 7.1, 10.1, 5.1);
        moon.cubicTo(6.2, 5.8, 3.8, 9.7, 4.7, 13.8);
        moon.cubicTo(5.6, 17.9, 9.7, 20.5, 13.9, 19.6);
        moon.cubicTo(16.6, 19.0, 18.6, 17.0, 19.5, 14.5);
        p.drawPath(moon);
        break;
    }
    case Type::AlertTriangle: {
        QPainterPath tri;
        tri.moveTo(12, 3.5);
        tri.lineTo(21, 19.5);
        tri.lineTo(3, 19.5);
        tri.closeSubpath();
        p.drawPath(tri);
        p.drawLine(QPointF(12, 9.5), QPointF(12, 13.8));
        p.setBrush(color);
        p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(12, 16.6), 1.05, 1.05);
        break;
    }
    case Type::Clock: {
        p.drawEllipse(QPointF(12, 12), 8.8, 8.8);
        p.drawLine(QPointF(12, 7.2), QPointF(12, 12));
        p.drawLine(QPointF(12, 12), QPointF(15.6, 14.2));
        break;
    }
    case Type::CheckCircle: {
        p.drawEllipse(QPointF(12, 12), 8.8, 8.8);
        QPainterPath chk;
        chk.moveTo(8.2, 12.2);
        chk.lineTo(10.8, 14.8);
        chk.lineTo(16.0, 9.2);
        p.drawPath(chk);
        break;
    }
    case Type::Package: {
        QPainterPath box;
        box.moveTo(12, 3);
        box.lineTo(20.2, 7.5);
        box.lineTo(20.2, 16.5);
        box.lineTo(12, 21);
        box.lineTo(3.8, 16.5);
        box.lineTo(3.8, 7.5);
        box.closeSubpath();
        p.drawPath(box);
        p.drawLine(QPointF(3.8, 7.5), QPointF(12, 12));
        p.drawLine(QPointF(20.2, 7.5), QPointF(12, 12));
        p.drawLine(QPointF(12, 12), QPointF(12, 21));
        break;
    }
    case Type::Calendar: {
        p.drawRoundedRect(QRectF(3.5, 5, 17, 15.5), 2.5, 2.5);
        p.drawLine(QPointF(3.5, 10), QPointF(20.5, 10));
        p.drawLine(QPointF(8, 3), QPointF(8, 6.5));
        p.drawLine(QPointF(16, 3), QPointF(16, 6.5));
        break;
    }
    case Type::Trash: {
        p.drawLine(QPointF(4.5, 6.5), QPointF(19.5, 6.5));
        p.drawLine(QPointF(9, 6.5), QPointF(9, 4.5));
        p.drawLine(QPointF(9, 4.5), QPointF(15, 4.5));
        p.drawLine(QPointF(15, 4.5), QPointF(15, 6.5));
        QPainterPath bin;
        bin.moveTo(6.5, 6.5);
        bin.lineTo(7.5, 19.5);
        bin.lineTo(16.5, 19.5);
        bin.lineTo(17.5, 6.5);
        p.drawPath(bin);
        p.drawLine(QPointF(10.2, 10.5), QPointF(10.2, 16));
        p.drawLine(QPointF(13.8, 10.5), QPointF(13.8, 16));
        break;
    }
    case Type::Folder: {
        QPainterPath fld;
        fld.moveTo(3.5, 6.5);
        fld.lineTo(9.5, 6.5);
        fld.lineTo(11.5, 8.8);
        fld.lineTo(20.5, 8.8);
        fld.lineTo(20.5, 18.5);
        fld.lineTo(3.5, 18.5);
        fld.closeSubpath();
        p.drawPath(fld);
        break;
    }
    case Type::ChevronDown: {
        QPainterPath c;
        c.moveTo(6.5, 9.5);
        c.lineTo(12, 15);
        c.lineTo(17.5, 9.5);
        p.drawPath(c);
        break;
    }
    case Type::ChevronUp: {
        QPainterPath c;
        c.moveTo(6.5, 14.5);
        c.lineTo(12, 9);
        c.lineTo(17.5, 14.5);
        p.drawPath(c);
        break;
    }
    }

    return QIcon(pm);
}

} // namespace UiIcons

// ============================================================================
// KpiCard
// ============================================================================

KpiCard::KpiCard(const QString& title, const QString& subtitle, UiIcons::Type iconType, Accent accent, QWidget *parent)
    : QFrame(parent), m_iconType(iconType), m_accent(accent) {
    setObjectName("kpiCard");
    setCursor(Qt::PointingHandCursor);
    setMinimumHeight(74);
    setMaximumHeight(82);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(14, 11, 14, 11);
    mainLayout->setSpacing(12);

    m_iconBadge = new QLabel(this);
    m_iconBadge->setFixedSize(38, 38);
    m_iconBadge->setAlignment(Qt::AlignCenter);

    QVBoxLayout *textLayout = new QVBoxLayout();
    textLayout->setContentsMargins(0, 0, 0, 0);
    textLayout->setSpacing(1);

    QHBoxLayout *topRow = new QHBoxLayout();
    topRow->setContentsMargins(0, 0, 0, 0);
    topRow->setSpacing(6);

    m_titleLabel = new QLabel(title, this);
    m_chevronLabel = new QLabel(this);
    m_chevronLabel->setFixedSize(16, 16);
    m_chevronLabel->setAlignment(Qt::AlignCenter);

    topRow->addWidget(m_titleLabel, 1);
    topRow->addWidget(m_chevronLabel);

    QHBoxLayout *valRow = new QHBoxLayout();
    valRow->setContentsMargins(0, 0, 0, 0);
    valRow->setSpacing(8);

    m_valueLabel = new QLabel("0", this);
    m_subLabel = new QLabel(subtitle, this);

    valRow->addWidget(m_valueLabel);
    valRow->addWidget(m_subLabel, 1, Qt::AlignBottom);

    textLayout->addLayout(topRow);
    textLayout->addLayout(valRow);

    mainLayout->addWidget(m_iconBadge);
    mainLayout->addLayout(textLayout, 1);

    refreshStyle();
}

void KpiCard::setCount(int count) {
    m_count = count;
    m_valueLabel->setText(QString::number(count));
    refreshStyle();
}

void KpiCard::setActive(bool active) {
    m_active = active;
    refreshStyle();
}

void KpiCard::setClickable(bool clickable) {
    m_clickable = clickable;
    setCursor(clickable ? Qt::PointingHandCursor : Qt::ArrowCursor);
    m_chevronLabel->setVisible(clickable);
    refreshStyle();
}

void KpiCard::setDarkMode(bool dark) {
    m_darkMode = dark;
    refreshStyle();
}

void KpiCard::mousePressEvent(QMouseEvent *event) {
    if (m_clickable && event->button() == Qt::LeftButton) {
        emit clicked();
    }
    QFrame::mousePressEvent(event);
}

void KpiCard::refreshStyle() {
    QColor accentColor, iconBg, activeBorder, activeBg;

    switch (m_accent) {
    case Accent::Danger:
        accentColor = QColor(m_darkMode ? "#f87171" : "#dc2626");
        iconBg = QColor(m_darkMode ? "#3b171b" : "#fef2f2");
        activeBorder = QColor("#ef4444");
        activeBg = QColor(m_darkMode ? "#2a1419" : "#fff5f5");
        break;
    case Accent::Warning:
        accentColor = QColor(m_darkMode ? "#fbbf24" : "#d97706");
        iconBg = QColor(m_darkMode ? "#36270e" : "#fffbeb");
        activeBorder = QColor("#f59e0b");
        activeBg = QColor(m_darkMode ? "#281f0d" : "#fffbeb");
        break;
    case Accent::Success:
        accentColor = QColor(m_darkMode ? "#34d399" : "#059669");
        iconBg = QColor(m_darkMode ? "#0e2f24" : "#ecfdf5");
        activeBorder = QColor("#10b981");
        activeBg = QColor(m_darkMode ? "#0d261f" : "#f0fdf4");
        break;
    case Accent::Slate:
    default:
        accentColor = QColor(m_darkMode ? "#60a5fa" : "#2563eb");
        iconBg = QColor(m_darkMode ? "#172554" : "#eff6ff");
        activeBorder = QColor("#3b82f6");
        activeBg = QColor(m_darkMode ? "#172033" : "#f8fafc");
        break;
    }

    const bool muted = (m_count == 0 && m_accent != Accent::Slate);
    QColor effectiveIconColor = muted ? QColor(m_darkMode ? "#475569" : "#94a3b8") : accentColor;
    QColor effectiveIconBg = muted ? QColor(m_darkMode ? "#1e293b" : "#f1f5f9") : iconBg;

    QString cardBg = m_active ? activeBg.name() : (m_darkMode ? "#111827" : "#ffffff");
    QString cardBorder = m_active ? activeBorder.name() : (m_darkMode ? "#1f2937" : "#e2e8f0");
    QString hoverBorder = m_clickable ? accentColor.name() : cardBorder;
    QString titleColor = m_darkMode ? "#94a3b8" : "#64748b";
    QString valColor = muted ? (m_darkMode ? "#475569" : "#94a3b8") : (m_darkMode ? "#f8fafc" : "#0f172a");
    QString subColor = m_darkMode ? "#64748b" : "#94a3b8";

    setStyleSheet(QString(
        "QFrame#kpiCard { "
        "  background-color: %1; "
        "  border: 1.5px solid %2; "
        "  border-radius: 10px; "
        "} "
        "QFrame#kpiCard:hover { "
        "  border: 1.5px solid %3; "
        "}"
    ).arg(cardBg, cardBorder, hoverBorder));

    m_iconBadge->setStyleSheet(QString(
        "background-color: %1; border-radius: 9px; border: none;"
    ).arg(effectiveIconBg.name()));
    m_iconBadge->setPixmap(UiIcons::get(m_iconType, effectiveIconColor, 18).pixmap(18, 18));

    m_titleLabel->setStyleSheet(QString("color: %1; font-size: 8.5pt; font-weight: 600; background: transparent;").arg(titleColor));
    m_valueLabel->setStyleSheet(QString("color: %1; font-size: 16pt; font-weight: 700; background: transparent;").arg(valColor));
    m_subLabel->setStyleSheet(QString("color: %1; font-size: 8pt; padding-bottom: 2px; background: transparent;").arg(subColor));

    if (m_clickable && m_count > 0) {
        m_chevronLabel->setVisible(true);
        m_chevronLabel->setPixmap(
            UiIcons::get(m_active ? UiIcons::Type::ChevronUp : UiIcons::Type::ChevronDown,
                         m_active ? accentColor : QColor(titleColor), 14).pixmap(14, 14)
        );
    } else {
        m_chevronLabel->setVisible(false);
    }
}

// ============================================================================
// LogisticsTableDelegate
// ============================================================================

LogisticsTableDelegate::LogisticsTableDelegate(int tabIdx, QObject *parent)
    : QStyledItemDelegate(parent), m_tabIdx(tabIdx) {}

void LogisticsTableDelegate::setHoveredState(int row, const QPoint& viewportPos) {
    m_hoveredRow = row;
    m_mousePos = viewportPos;
}

void LogisticsTableDelegate::setDarkMode(bool dark) {
    m_darkMode = dark;
}

void LogisticsTableDelegate::setEditMode(bool editMode) {
    m_editMode = editMode;
}

bool LogisticsTableDelegate::isRedTint(const QColor& c) const {
    return c.isValid() && (c.red() > c.green() + 15 && c.red() > c.blue() + 15);
}

bool LogisticsTableDelegate::isGreenTint(const QColor& c) const {
    return c.isValid() && (c.green() > c.red() + 8 && c.green() > c.blue() + 8);
}

bool LogisticsTableDelegate::isYellowTint(const QColor& c) const {
    return c.isValid() && (c.red() > 180 && c.green() > 160 && c.blue() < 140);
}

LogisticsTableDelegate::ActionButtonsLayout LogisticsTableDelegate::computeActionButtons(const QRect& cellRect, const QModelIndex& index) const {
    ActionButtonsLayout out;
    const int crossCol = (m_tabIdx == 0) ? 8 : 5;
    if (!index.isValid() || index.column() != crossCol) return out;

    const QModelIndex firstCol = index.siblingAtColumn(0);
    const int originalRowIndex = firstCol.data(Qt::UserRole + 1).toInt();
    if (originalRowIndex <= 0) return out;

    const QString val = index.data(Qt::DisplayRole).toString().trimmed();
    const int btnH = 26;
    const int y = cellRect.top() + (cellRect.height() - btnH) / 2;
    const int leftX = cellRect.left() + 10;

    if (m_editMode) {
        out.hasPrimary = true;
        out.isRevise = !val.isEmpty();
        out.primaryText = val.isEmpty() ? QStringLiteral("Cross") : (QStringLiteral("Revise ") + val);

        const int clearW = (m_tabIdx == 0) ? 30 : 0;
        const int gap = (m_tabIdx == 0) ? 6 : 0;
        const int maxPrimaryW = qMax(72, cellRect.width() - 18 - clearW - gap);
        const int desiredW = val.isEmpty() ? 84 : qMin(maxPrimaryW, 152);

        out.primaryRect = QRect(leftX, y, desiredW, btnH);

        if (m_tabIdx == 0) {
            out.hasClear = true;
            out.clearRect = QRect(out.primaryRect.right() + 1 + gap, y, clearW, btnH);
        }
    } else if (val.isEmpty()) {
        out.hasPrimary = true;
        out.isRevise = false;
        out.primaryText = QStringLiteral("Cross");
        out.primaryRect = QRect(leftX, y, qMin(88, qMax(64, cellRect.width() - 20)), btnH);
    }

    return out;
}

bool LogisticsTableDelegate::isPointOverActionButton(const QModelIndex &index, const QRect &cellRect, const QPoint &pos) const {
    const ActionButtonsLayout layout = computeActionButtons(cellRect, index);
    if (layout.hasPrimary && layout.primaryRect.contains(pos)) return true;
    if (layout.hasClear && layout.clearRect.contains(pos)) return true;
    return false;
}

QSize LogisticsTableDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const {
    QSize s = QStyledItemDelegate::sizeHint(option, index);
    s.setHeight(qMax(s.height(), 42));
    return s;
}

bool LogisticsTableDelegate::editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) {
    Q_UNUSED(model);
    if (event->type() == QEvent::MouseButtonRelease) {
        auto *me = static_cast<QMouseEvent*>(event);
        if (me->button() == Qt::LeftButton) {
            const ActionButtonsLayout layout = computeActionButtons(option.rect, index);
            const QModelIndex firstCol = index.siblingAtColumn(0);
            const int originalRowIndex = firstCol.data(Qt::UserRole + 1).toInt();
            QString invoiceId = firstCol.data(Qt::UserRole + 2).toString();
            if (invoiceId.isEmpty()) {
                invoiceId = index.siblingAtColumn(2).data(Qt::DisplayRole).toString().trimmed();
            }

            if (layout.hasPrimary && layout.primaryRect.contains(me->pos())) {
                const QString currentVal = index.data(Qt::DisplayRole).toString().trimmed();
                emit crossActionRequested(m_tabIdx, originalRowIndex, invoiceId, currentVal);
                return true;
            }
            if (layout.hasClear && layout.clearRect.contains(me->pos())) {
                emit clearActionRequested(m_tabIdx, invoiceId);
                return true;
            }
        }
    }
    return QStyledItemDelegate::editorEvent(event, model, option, index);
}

void LogisticsTableDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const {
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    const QRect rect = option.rect;
    const bool selected = (option.state & QStyle::State_Selected);
    const bool hovered = (index.row() == m_hoveredRow);
    const bool altRow = (index.row() % 2 == 1);

    // 1. Row background
    QColor rowBg;
    if (selected) {
        rowBg = m_darkMode ? QColor("#1e3a5f") : QColor("#eff6ff");
    } else if (hovered) {
        rowBg = m_darkMode ? QColor("#1a2438") : QColor("#f8fafc");
    } else if (altRow) {
        rowBg = m_darkMode ? QColor("#0f172a") : QColor("#fcfdfe");
    } else {
        rowBg = m_darkMode ? QColor("#111827") : QColor("#ffffff");
    }
    painter->fillRect(rect, rowBg);

    // Subtle bottom row separator
    painter->setPen(QPen(m_darkMode ? QColor("#1e293b") : QColor("#f1f5f9"), 1));
    painter->drawLine(rect.bottomLeft(), rect.bottomRight());

    // Left accent bar on selected row col 0
    if (selected && index.column() == 0) {
        painter->fillRect(QRect(rect.left(), rect.top() + 2, 3, rect.height() - 4), QColor("#3b82f6"));
    }

    // 2. Action buttons in Cross Border column (painted directly — NEVER disappears on filter/sort!)
    const ActionButtonsLayout actions = computeActionButtons(rect, index);
    if (actions.hasPrimary) {
        const bool primaryHover = hovered && actions.primaryRect.contains(m_mousePos);
        QColor btnBg;
        if (actions.isRevise) {
            btnBg = primaryHover ? QColor("#d97706") : QColor("#f59e0b");
        } else {
            btnBg = primaryHover ? QColor("#1d4ed8") : QColor("#2563eb");
        }

        QPainterPath pPath;
        pPath.addRoundedRect(QRectF(actions.primaryRect), 6.0, 6.0);
        painter->fillPath(pPath, btnBg);

        QFont btnFont = option.font;
        btnFont.setPointSizeF(8.4);
        btnFont.setWeight(QFont::DemiBold);
        painter->setFont(btnFont);
        painter->setPen(Qt::white);

        QFontMetrics fm(btnFont);
        const QString elidedBtn = fm.elidedText(actions.primaryText, Qt::ElideRight, actions.primaryRect.width() - 12);
        painter->drawText(actions.primaryRect, Qt::AlignCenter, elidedBtn);

        if (actions.hasClear) {
            const bool clearHover = hovered && actions.clearRect.contains(m_mousePos);
            QColor clearBg = clearHover ? QColor("#dc2626") : QColor("#ef4444");
            QPainterPath cPath;
            cPath.addRoundedRect(QRectF(actions.clearRect), 6.0, 6.0);
            painter->fillPath(cPath, clearBg);

            const QPixmap trashPm = UiIcons::get(UiIcons::Type::Trash, Qt::white, 13).pixmap(13, 13);
            const int ix = actions.clearRect.left() + (actions.clearRect.width() - 13) / 2;
            const int iy = actions.clearRect.top() + (actions.clearRect.height() - 13) / 2;
            painter->drawPixmap(ix, iy, trashPm);
        }

        painter->restore();
        return;
    }

    const QString text = index.data(Qt::DisplayRole).toString().trimmed();
    const QVariant bgVar = index.data(Qt::BackgroundRole);
    QColor cellSheetColor;
    if (bgVar.canConvert<QBrush>()) {
        QBrush b = qvariant_cast<QBrush>(bgVar);
        if (b.style() != Qt::NoBrush) {
            cellSheetColor = b.color();
        }
    }

    const int col = index.column();
    const int crossCol = (m_tabIdx == 0) ? 8 : 5;
    const int refCol = 3;
    const int invCol = 2;
    const int clientCol = (m_tabIdx == 0) ? 0 : 1;

    // 3. Status pill rendering for highlighted cells & completed cross dates
    const bool hasRed = isRedTint(cellSheetColor);
    const bool hasGreen = isGreenTint(cellSheetColor);
    const bool hasYellow = isYellowTint(cellSheetColor);
    const QString todayStr = QDate::currentDate().toString("dd-MMM-yyyy");
    const bool isToday = (col == crossCol && !text.isEmpty() && text.compare(todayStr, Qt::CaseInsensitive) == 0);

    bool drawPill = false;
    QColor pillBg, pillBorder, pillText, dotColor;

    if (!text.isEmpty()) {
        if (hasRed) {
            drawPill = true;
            pillBg = m_darkMode ? QColor("#3f151b") : QColor("#fef2f2");
            pillBorder = m_darkMode ? QColor("#7f1d1d") : QColor("#fecaca");
            pillText = m_darkMode ? QColor("#fca5a5") : QColor("#b91c1c");
            dotColor = QColor("#ef4444");
        } else if (hasGreen || isToday) {
            drawPill = true;
            pillBg = m_darkMode ? QColor("#0d3326") : QColor("#ecfdf5");
            pillBorder = m_darkMode ? QColor("#065f46") : QColor("#a7f3d0");
            pillText = m_darkMode ? QColor("#6ee7b7") : QColor("#047857");
            dotColor = QColor("#10b981");
        } else if (hasYellow) {
            drawPill = true;
            pillBg = m_darkMode ? QColor("#38280d") : QColor("#fffbeb");
            pillBorder = m_darkMode ? QColor("#78350f") : QColor("#fde68a");
            pillText = m_darkMode ? QColor("#fcd34d") : QColor("#b45309");
            dotColor = QColor("#f59e0b");
        } else if (col == crossCol) {
            drawPill = true;
            pillBg = m_darkMode ? QColor("#1e293b") : QColor("#f1f5f9");
            pillBorder = m_darkMode ? QColor("#334155") : QColor("#e2e8f0");
            pillText = m_darkMode ? QColor("#cbd5e1") : QColor("#334155");
            dotColor = QColor("#64748b");
        }
    }

    if (drawPill) {
        QFont pillFont = option.font;
        pillFont.setPointSizeF(8.5);
        pillFont.setWeight(QFont::DemiBold);
        painter->setFont(pillFont);

        QFontMetrics fm(pillFont);
        const int dotSpace = 12;
        const int horizPad = 10;
        const int maxPillW = rect.width() - 16;
        const QString elided = fm.elidedText(text, Qt::ElideRight, qMax(24, maxPillW - dotSpace - horizPad * 2));
        const int pillW = qMin(maxPillW, fm.horizontalAdvance(elided) + dotSpace + horizPad * 2);
        const int pillH = 24;
        const int pillX = rect.left() + 10;
        const int pillY = rect.top() + (rect.height() - pillH) / 2;

        QRectF pillRect(pillX, pillY, pillW, pillH);
        QPainterPath path;
        path.addRoundedRect(pillRect, 12.0, 12.0);
        painter->fillPath(path, pillBg);
        painter->setPen(QPen(pillBorder, 1.0));
        painter->drawPath(path);

        painter->setPen(Qt::NoPen);
        painter->setBrush(dotColor);
        painter->drawEllipse(QPointF(pillX + 10, pillY + pillH / 2.0), 3.0, 3.0);

        painter->setPen(pillText);
        QRect textRect(pillX + 18, pillY, pillW - 24, pillH);
        painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, elided);

        painter->restore();
        return;
    }

    // 4. Regular text with typographic hierarchy
    QFont font = option.font;
    QColor textColor = m_darkMode ? QColor("#cbd5e1") : QColor("#334155");
    Qt::Alignment align = Qt::AlignVCenter | Qt::AlignLeft;

    if (col == clientCol) {
        font.setWeight(QFont::DemiBold);
        textColor = m_darkMode ? QColor("#f8fafc") : QColor("#0f172a");
    } else if (col == invCol || col == refCol) {
        font.setWeight(QFont::Medium);
        textColor = m_darkMode ? QColor("#e2e8f0") : QColor("#1e293b");
    } else if (m_tabIdx == 1 && col == 0) {
        font.setWeight(QFont::Medium);
        textColor = QColor("#64748b");
        align = Qt::AlignVCenter | Qt::AlignLeft;
    } else if (m_tabIdx == 0 && col == 7) {
        font.setWeight(QFont::Medium);
        align = Qt::AlignVCenter | Qt::AlignRight;
    } else if ((m_tabIdx == 0 && col == 4) || (m_tabIdx == 1 && col == 4)) {
        textColor = m_darkMode ? QColor("#94a3b8") : QColor("#64748b");
    }

    if (cellSheetColor.isValid() && cellSheetColor != Qt::white && !hasRed && !hasGreen && !hasYellow && !selected) {
        QColor softTint = cellSheetColor;
        softTint.setAlpha(m_darkMode ? 65 : 110);
        painter->fillRect(rect.adjusted(2, 2, -2, -3), softTint);
    }

    painter->setFont(font);
    painter->setPen(textColor);
    QRect textRect = rect.adjusted(12, 0, -12, 0);
    QFontMetrics fm(font);
    QString elided = fm.elidedText(text, Qt::ElideRight, qMax(10, textRect.width()));
    painter->drawText(textRect, align, elided);

    painter->restore();
}

// ============================================================================
// HoverTableView
// ============================================================================

HoverTableView::HoverTableView(QWidget *parent) : QTableView(parent) {
    setMouseTracking(true);
    viewport()->setMouseTracking(true);
}

void HoverTableView::setLogisticsDelegate(LogisticsTableDelegate *delegate) {
    m_delegate = delegate;
    setItemDelegate(delegate);
}

void HoverTableView::mouseMoveEvent(QMouseEvent *event) {
    const QModelIndex idx = indexAt(event->pos());
    const int row = idx.row();
    if (m_delegate) {
        m_delegate->setHoveredState(row, event->pos());
        const bool overBtn = idx.isValid() && m_delegate->isPointOverActionButton(idx, visualRect(idx), event->pos());
        viewport()->setCursor(overBtn ? Qt::PointingHandCursor : Qt::ArrowCursor);
        if (row != m_lastHoveredRow || overBtn) {
            viewport()->update();
        } else if (idx.isValid()) {
            viewport()->update(visualRect(idx));
        }
        m_lastHoveredRow = row;
    }
    QTableView::mouseMoveEvent(event);
}

void HoverTableView::leaveEvent(QEvent *event) {
    if (m_lastHoveredRow != -1) {
        m_lastHoveredRow = -1;
        if (m_delegate) {
            m_delegate->setHoveredState(-1, QPoint(-1, -1));
            viewport()->setCursor(Qt::ArrowCursor);
            viewport()->update();
        }
    }
    QTableView::leaveEvent(event);
}
