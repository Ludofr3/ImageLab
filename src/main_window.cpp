#include "main_window.hpp"
#include "my_menu.hpp"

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

    m_menu = new MyMenu(this);
    menuBar()->addMenu(m_menu);
   
    connect(m_menu, &MyMenu::importRequested,
        this, &MainWindow::importFile);

    toolbar = new MyToolBar(view, this);
    addToolBar(toolbar);
    
    statusBar()->showMessage("Ready");
  }

MainWindow::~MainWindow() {}

bool MainWindow::importFile() {
   QString fileName = QFileDialog::getOpenFileName(this, tr("Open Image"), QDir::homePath() + "/Downloads", tr("Image (*.png *.jpg *.bmp *.jpeg *.svg)"));

    if (!fileName.isEmpty()) {
      return view->loadImage(fileName);
    }
  return false;
}

