#ifndef NUMERICFILTER_H
#define NUMERICFILTER_H
#include <QObject>
class NumericFilter : public QObject {
    Q_OBJECT
public:
    explicit NumericFilter(QObject *parent = nullptr);
    bool eventFilter(QObject *watched, QEvent *event) override;
};
#endif
