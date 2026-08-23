#pragma once

#include <QEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QTabBar>
#include <QTabWidget>

// Tab bar drawn from scratch to control the layout exactly like the original
// Notepad++: small left margin, disk icon immediately followed by the text,
// then the close button near the right edge. The disk and text are packed
// together (N++ uses a single space between them).
class NppTabBar : public QTabBar {
public:
    explicit NppTabBar(QWidget *parent = nullptr)
        : QTabBar(parent) {
        setMouseTracking(true);
        setExpanding(false);
        setDrawBase(false);
        QFont tabFont = font();
        tabFont.setPointSizeF(8.5);
        setFont(tabFont);
    }

    QSize tabSizeHint(int index) const override {
        const int textWidth = fontMetrics().horizontalAdvance(tabText(index));
        const int diskWidth = tabIcon(index).isNull() ? 0 : kDiskSize;
        const int width =
            kLeftPadding + diskWidth + kDiskToTextGap + textWidth +
            kTextToCloseGap + kCloseSize + kRightPadding;
        return QSize(width, kTabHeight);
    }

    void setColors(
        const QColor &barBg,
        const QColor &inactiveBg,
        const QColor &activeBg,
        const QColor &hoverBg,
        const QColor &activeText,
        const QColor &inactiveText,
        const QColor &activeTopBar) {
        _barBg = barBg;
        _inactiveBg = inactiveBg;
        _activeBg = activeBg;
        _hoverBg = hoverBg;
        _activeText = activeText;
        _inactiveText = inactiveText;
        _activeTopBar = activeTopBar;
        update();
    }

protected:
    void paintEvent(QPaintEvent *event) override {
        if (_hoverTab >= count()) {
            _hoverTab = -1;
        }
        QPainter painter(this);
        painter.fillRect(rect(), _barBg);
        for (int index = 0; index < count(); ++index) {
            DrawTab(painter, index);
        }
    }

    void mouseMoveEvent(QMouseEvent *event) override {
        const int tab = tabAt(event->pos());
        if (tab != _hoverTab) {
            _hoverTab = tab;
            update();
        }
        QTabBar::mouseMoveEvent(event);
    }

    void leaveEvent(QEvent *event) override {
        if (_hoverTab != -1) {
            _hoverTab = -1;
            update();
        }
        QTabBar::leaveEvent(event);
    }

    void mousePressEvent(QMouseEvent *event) override {
        const int tab = tabAt(event->pos());
        if (event->button() == Qt::MiddleButton && tab >= 0) {
            emit tabCloseRequested(tab);
            event->accept();
            return;
        }
        if (tab >= 0 && IsCloseButtonShown(tab) && CloseButtonRect(tab).contains(event->pos())) {
            emit tabCloseRequested(tab);
            event->accept();
            return;
        }
        QTabBar::mousePressEvent(event);
    }

private:
    static constexpr int kTabHeight = 22;
    static constexpr int kLeftPadding = 6;
    static constexpr int kRightPadding = 6;
    static constexpr int kDiskSize = 16;
    static constexpr int kDiskToTextGap = 4;
    static constexpr int kTextToCloseGap = 20;
    static constexpr int kCloseSize = 12;
    static constexpr int kTopBarHeight = 3;

    bool IsCloseButtonShown(int index) const {
        return index == currentIndex() || index == _hoverTab;
    }

    QColor TabBackground(bool selected, bool hovered) const {
        if (selected) {
            return _activeBg;
        }
        if (hovered) {
            return _hoverBg;
        }
        return _inactiveBg;
    }

    QColor TabForeground(bool selected) const {
        return selected ? _activeText : _inactiveText;
    }

    void DrawTab(QPainter &painter, int index) {
        const QRect tab = tabRect(index);
        const bool selected = index == currentIndex();
        const bool hovered = index == _hoverTab;

        painter.setPen(Qt::NoPen);
        painter.setBrush(TabBackground(selected, hovered));
        painter.drawRect(tab);

        if (selected) {
            painter.setBrush(_activeTopBar);
            painter.drawRect(QRect(tab.left(), tab.top(), tab.width(), kTopBarHeight));
        }

        const int midY = tab.center().y();

        int cursorX = tab.left() + kLeftPadding;

        const QIcon disk = tabIcon(index);
        if (!disk.isNull()) {
            const QRect diskRect(cursorX, midY - kDiskSize / 2, kDiskSize, kDiskSize);
            disk.paint(&painter, diskRect);
            cursorX += kDiskSize + kDiskToTextGap;
        }

        painter.setPen(TabForeground(selected));
        const QRect textRect(cursorX, tab.top(), tab.right() - cursorX - (kCloseSize + kTextToCloseGap + kRightPadding), tab.height());
        painter.drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, tabText(index));

        if (IsCloseButtonShown(index)) {
            const QRect closeRect(tab.right() - kRightPadding - kCloseSize, midY - kCloseSize / 2, kCloseSize, kCloseSize);
            DrawCloseButton(painter, closeRect);
        }
    }

    QRect CloseButtonRect(int index) const {
        const QRect tab = tabRect(index);
        return QRect(
            tab.right() - kRightPadding - kCloseSize,
            tab.center().y() - kCloseSize / 2,
            kCloseSize,
            kCloseSize);
    }

    void DrawCloseButton(QPainter &painter, const QRect &rect) const {
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0xD6, 0x32, 0x32));
        painter.drawRoundedRect(rect, 3, 3);
        painter.setPen(QPen(Qt::white, 2, Qt::SolidLine, Qt::RoundCap));
        const int margin = 4;
        painter.drawLine(rect.left() + margin, rect.top() + margin,
                         rect.right() - margin, rect.bottom() - margin);
        painter.drawLine(rect.right() - margin, rect.top() + margin,
                         rect.left() + margin, rect.bottom() - margin);
    }

    int _hoverTab = -1;
    QColor _barBg = QColor(0xE6, 0xE6, 0xE6);
    QColor _inactiveBg = QColor(0xD6, 0xD6, 0xD6);
    QColor _activeBg = QColor(0xFD, 0xFD, 0xFD);
    QColor _hoverBg = QColor(0xE0, 0xE0, 0xE0);
    QColor _activeText = QColor(0x20, 0x20, 0x20);
    QColor _inactiveText = QColor(0x60, 0x60, 0x60);
    QColor _activeTopBar = QColor(0xF7, 0x93, 0x1E);
};

class NppTabWidget : public QTabWidget {
public:
    explicit NppTabWidget(QWidget *parent = nullptr)
        : QTabWidget(parent) {
        _bar = new NppTabBar(this);
        setTabBar(_bar);
        connect(_bar, &QTabBar::tabCloseRequested, this, &QTabWidget::tabCloseRequested);
    }

    NppTabBar *tabBarWidget() const {
        return _bar;
    }

private:
    NppTabBar *_bar = nullptr;
};
