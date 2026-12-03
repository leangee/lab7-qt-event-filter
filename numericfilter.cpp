#include "numericfilter.h"
#include <QEvent>
#include <QKeyEvent>
#include <QLineEdit>
NumericFilter::NumericFilter(QObject *parent) : QObject(parent) {}
bool NumericFilter::eventFilter(QObject *watched, QEvent *event) {
    if (event->type() != QEvent::KeyPress) return false;
    auto *edit = qobject_cast<QLineEdit *>(watched);
    if (!edit) return false;
    auto *key = static_cast<QKeyEvent *>(event);
    if (key->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier))
        return false;
    if (key->key() == Qt::Key_Backspace || key->key() == Qt::Key_Delete ||
        key->key() == Qt::Key_Left || key->key() == Qt::Key_Right ||
        key->key() == Qt::Key_Home || key->key() == Qt::Key_End ||
        key->key() == Qt::Key_Tab || key->key() == Qt::Key_Return)
        return false;
    if (key->text().isEmpty()) return false;
    for (const QChar ch : key->text())
        if (!ch.isDigit()) return true;
    return false;
}
