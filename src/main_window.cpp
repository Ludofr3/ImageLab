#include "main_window.hpp"
#include "my_menu.hpp"

#include <QMenuBar>
#include <QStatusBar>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QDir>
#include <QPushButton>
#include <QWidget>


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

    connect(toolbar, &MyToolBar::cropRequested,
        this, &MainWindow::onCropRequested);

    m_cropControls = new QWidget(statusBar());
    m_cropControls->setObjectName("cropControls");
    auto *cropLayout = new QHBoxLayout(m_cropControls);
    cropLayout->setContentsMargins(6, 0, 6, 0);
    cropLayout->addStretch();
    auto *cropButtons = new QDialogButtonBox(
        QDialogButtonBox::Apply | QDialogButtonBox::Cancel, m_cropControls);
    cropLayout->addWidget(cropButtons);
    statusBar()->addWidget(m_cropControls, 1);
    m_cropControls->hide();

    connect(cropButtons->button(QDialogButtonBox::Apply), &QPushButton::clicked,
        this, [this] {
            view->applyCrop();
            finishCropUi();
        });
    connect(cropButtons->button(QDialogButtonBox::Cancel), &QPushButton::clicked,
        this, [this] {
            view->rejectCrop();
            finishCropUi();
        });

    statusBar()->showMessage("Ready");
  }

MainWindow::~MainWindow() {}

bool MainWindow::importFile() {
  originalFilePath = QFileDialog::getOpenFileName(this, tr("Open Image"), QDir::homePath() + "/Downloads", tr("Image (*.png *.jpg *.bmp *.jpeg *.svg)"));

  if (!originalFilePath.isEmpty()) {
    const bool loaded = view->loadImage(originalFilePath);
    if (loaded) {
        finishCropUi();
    }
    return loaded;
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

void MainWindow::onCropRequested() {
    if (view->startCropImage()) {
        statusBar()->clearMessage();
        m_cropControls->show();
    }
}

void MainWindow::finishCropUi() {
    m_cropControls->hide();
    statusBar()->showMessage("Ready");
}