#include "main_window.hpp"
#include "crop_panel.hpp"
#include "ui_main_window.h"

#include <QFileDialog>
#include <QDir>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->actionImport, &QAction::triggered,
        this, &MainWindow::importFile);
    connect(ui->actionSaveAs, &QAction::triggered,
        this, &MainWindow::saveAs);
    connect(ui->actionSave, &QAction::triggered,
        this, &MainWindow::save);
    connect(ui->actionExit, &QAction::triggered,
        this, &QWidget::close);

    connect(ui->actionRotateLeft, &QAction::triggered, this,
        [this] { ui->graphicsView->rotateImage(-90); });
    connect(ui->actionRotateRight, &QAction::triggered, this,
        [this] { ui->graphicsView->rotateImage(90); });
    connect(ui->actionFlipHorizontal, &QAction::triggered, this,
        [this] { ui->graphicsView->flipImage(true); });
    connect(ui->actionFlipVertical, &QAction::triggered, this,
        [this] { ui->graphicsView->flipImage(false); });
    connect(ui->actionCrop, &QAction::triggered,
        ui->toolBar, &MyToolBar::cropRequested);
    connect(ui->toolBar, &MyToolBar::cropRequested,
        this, &MainWindow::onCropRequested);
    addToolBar(Qt::RightToolBarArea, ui->toolBar);

    m_cropControls = new CropPanel(ui->statusbar);
    ui->statusbar->addWidget(m_cropControls, 1);
    m_cropControls->hide();

    connect(m_cropControls->applyButton(), &QPushButton::clicked,
        this, [this] {
            ui->graphicsView->applyCrop();
            finishCropUi();
        });
    connect(m_cropControls->cancelButton(), &QPushButton::clicked,
        this, [this] {
            ui->graphicsView->rejectCrop();
            finishCropUi();
        });

    ui->statusbar->showMessage(tr("Ready"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::importFile() {
  originalFilePath = QFileDialog::getOpenFileName(
      this, tr("Open Image"), QDir::homePath() + "/Downloads",
      tr("Image (*.png *.jpg *.bmp *.jpeg *.svg)"));

  if (!originalFilePath.isEmpty()) {
    const bool loaded = ui->graphicsView->loadImage(originalFilePath);
    if (loaded) {
        finishCropUi();
    }
    return loaded;
  }
  return false;
}

bool MainWindow::saveAs() {
    QString fileName = QFileDialog::getSaveFileName(
        this, tr("Save Image"), originalFilePath,
        tr("Image (*.png *.jpg *.bmp *.jpeg *.svg)"));

    if (!fileName.isEmpty()) {
        m_currentFilePath = fileName;
        return ui->graphicsView->saveAs(fileName);
    }
    return false;
}

bool MainWindow::save() {
    if (m_currentFilePath.isEmpty()) {
        return saveAs();
    } else {
        return ui->graphicsView->saveAs(m_currentFilePath);
    }
}

void MainWindow::onCropRequested() {
    if (ui->graphicsView->startCropImage()) {
        ui->statusbar->clearMessage();
        m_cropControls->show();
    }
}

void MainWindow::finishCropUi() {
    m_cropControls->hide();
    ui->statusbar->showMessage(tr("Ready"));
}