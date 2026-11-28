#include "mainwindow.hpp"

#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    auto *content = new QWidget(this);
    auto *dispo = new QVBoxLayout(content);

    tag = new QLabel("Count : 0", content);
    auto *button = new QPushButton("Increment", content);

    dispo->addWidget(tag);
    dispo->addWidget(button);

    setCentralWidget(content);

    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *importAction = fileMenu->addAction("&Import");
    QAction *exitAction = fileMenu->addAction("&Exit");
    
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    connect(button, &QPushButton::clicked, this, &MainWindow::increment);

    statusBar()->showMessage("Ready");
  }

MainWindow::~MainWindow() {}

void MainWindow::importFile() {
}

void MainWindow::increment()
{
    ++count;
    tag->setText("Count : " + QString::number(count));
    statusBar()->showMessage("Uptade count", 2000);
}
