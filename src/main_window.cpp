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

    connect(m_menu, &MyMenu::saveAsRequested,
        this, &MainWindow::saveAs);
    
    connect(m_menu, &MyMenu::saveRequested,
        this, &MainWindow::save);
    
    toolbar = new MyToolBar(view, this);
    addToolBar(toolbar);
    
    statusBar()->showMessage("Ready");
  }

MainWindow::~MainWindow() {}

bool MainWindow::importFile() {
  originalFilePath = QFileDialog::getOpenFileName(this, tr("Open Image"), QDir::homePath() + "/Downloads", tr("Image (*.png *.jpg *.bmp *.jpeg *.svg)"));

  if (!originalFilePath.isEmpty()) {
    return view->loadImage(originalFilePath);
  }
  return false;
}

bool MainWindow::saveAs() {
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Image"), originalFilePath, tr("Image (*.png *.jpg *.bmp *.jpeg *.svg)"));

    if (!fileName.isEmpty()) {
        m_currentFilePath = fileName;
        return view->saveAs(fileName);
    }
    return false;
}

bool MainWindow::save() {
    if (m_currentFilePath.isEmpty()) {
        return saveAs();
    } else {
        return view->saveAs(m_currentFilePath);
    }
}