#include "main_window.hpp"

#include <iostream>

#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QWidget>

#include <QFileDialog>
#include <QDir>
#include <QPixmap>

#include <QBuffer>
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    view = new MyGraphicsView(this);
    setCentralWidget(view);

    QMenu *fileMenu = menuBar()->addMenu("&File");

    QAction *importAction = fileMenu->addAction("&Import");
    QAction *exitAction = fileMenu->addAction("&Exit");
    
    connect(importAction, &QAction::triggered, this, &MainWindow::importFile);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

   
    QToolBar *toolbar = addToolBar("Toolbar");
    
    QAction *rotateAction = new QAction("Rotate", this);

    toolbar->addAction(rotateAction);
    
    toolbar->addSeparator();
    

    statusBar()->showMessage("Ready");
  }

MainWindow::~MainWindow() {}

// TODO: Modify multi import,  maybe using QStackedWidget
bool MainWindow::importFile() {
   QString fileName = QFileDialog::getOpenFileName(this, tr("Open Image"), QDir::homePath() + "/Downloads", tr("Image (*.png *.jpg *.bmp *.jpeg *.svg)"));

    if (!fileName.isEmpty()) {
      return view->loadImage(fileName);
    }
  return false;
}

