#include "mainwindow.h"
#include "numericfilter.h"
#include "hotkeyfilter.h"
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QApplication>
MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Фильтр событий — eventFilter");
    resize(480, 260);
    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Числовое поле (разрешены только цифры):", this));
    m_number = new QLineEdit(this);
    m_number->setPlaceholderText("Введите целое число");
    layout->addWidget(m_number);
    auto *save = new QPushButton("Сохранить (Ctrl+S)", this);
    auto *create = new QPushButton("Новый (Ctrl+N)", this);
    auto *find = new QPushButton("Поиск (Ctrl+F)", this);
    layout->addWidget(save); layout->addWidget(create); layout->addWidget(find);
    m_status = new QLabel("Готово", this);
    layout->addWidget(m_status);
    m_numericFilter = new NumericFilter(this);
    m_number->installEventFilter(m_numericFilter);
    m_hotkeyFilter = new HotkeyFilter(this);
    qApp->installEventFilter(m_hotkeyFilter);
    connect(save, &QPushButton::clicked, this, [this] { m_status->setText("Сохранено: " + m_number->text()); });
    connect(create, &QPushButton::clicked, this, [this] { m_number->clear(); m_status->setText("Создано новое поле"); });
    connect(find, &QPushButton::clicked, this, [this] { m_status->setText("Поиск: " + m_number->text()); });
    connect(m_hotkeyFilter, &HotkeyFilter::saveRequested, save, &QPushButton::click);
    connect(m_hotkeyFilter, &HotkeyFilter::newRequested, create, &QPushButton::click);
    connect(m_hotkeyFilter, &HotkeyFilter::findRequested, find, &QPushButton::click);
}
