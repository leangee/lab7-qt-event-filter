#include "hotkeyfilter.h"
#include <QEvent>
#include <QKeyEvent>
HotkeyFilter::HotkeyFilter(QObject *parent) : QObject(parent) {}
bool HotkeyFilter::eventFilter(QObject *, QEvent *event) {
    if (event->type() != QEvent::KeyPress) return false;
    auto *key = static_cast<QKeyEvent *>(event);
    if (!(key->modifiers() & Qt::ControlModifier)) return false;
    switch (key->key()) {
    case Qt::Key_S: emit saveRequested(); return true;
    case Qt::Key_N: emit newRequested(); return true;
    case Qt::Key_F: emit findRequested(); return true;
    default: return false;
    }
}
