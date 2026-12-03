#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
class QLineEdit;
class QLabel;
class NumericFilter;
class HotkeyFilter;
class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private:
    QLineEdit *m_number;
    QLabel *m_status;
    NumericFilter *m_numericFilter;
    HotkeyFilter *m_hotkeyFilter;
};
#endif
