#include "main_window.hpp"

#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QWidget>

#include <QFileDialog>
#include <QPixmap>
#include <QGraphicsView>

#include <QBuffer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    auto *content = new QWidget(this);

    layout = new QVBoxLayout(content);

    setCentralWidget(content);

    QMenu *fileMenu = menuBar()->addMenu("&File");
    QAction *importAction = fileMenu->addAction("&Import");
    QAction *exitAction = fileMenu->addAction("&Exit");
    
    connect(importAction, &QAction::triggered, this, &MainWindow::importFile);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);


    statusBar()->showMessage("Ready");
  }

MainWindow::~MainWindow() {}

void MainWindow::importFile() {
   QString fileName = QFileDialog::getOpenFileName(this, tr("Open Image"), "", tr("Image (*.png *.jpg *.bmp *.jpeg *.svg)"));

    if (!fileName.isEmpty()) {
        QPixmap pixmap(fileName);
        if (!pixmap.isNull()) {
            qLblImg = new LabelImage(fileName);
            qLblImg->setPixmap(pixmap);
            //imageLabel->setScaledContents(true);
            layout->addWidget(qLblImg, Qt::AlignCenter);
        }
    }
}

