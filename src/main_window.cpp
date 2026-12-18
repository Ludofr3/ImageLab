#include "main_window.hpp"
#include "crop_panel.hpp"
#include "my_menu.hpp"
#include "my_tool_bar.hpp"
#include "ui_main_window.h"

#include <QFileDialog>
#include <QDir>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    auto *fileMenu = new MyMenu(this);
    menuBar()->addMenu(fileMenu);
    connect(fileMenu, &MyMenu::importRequested,
        this, &MainWindow::importFile);
    connect(fileMenu, &MyMenu::saveAsRequested,
        this, &MainWindow::saveAs);
    connect(fileMenu, &MyMenu::saveRequested,
        this, &MainWindow::save);
    connect(fileMenu, &MyMenu::exitRequested,
        this, &QWidget::close);

    auto *toolBar = new MyToolBar(ui->graphicsView, this);
    addToolBar(Qt::RightToolBarArea, toolBar);
    connect(toolBar, &MyToolBar::cropRequested,
        this, &MainWindow::onCropRequested);

    m_cropControls = new CropPanel(ui->statusbar);
    ui->statusbar->addWidget(m_cropControls, 1);
    m_cropControls->hide();

    connect(m_cropControls, &CropPanel::applyRequested,
        this, [this] {
            ui->graphicsView->applyCrop();
            finishCropUi();
        });
    connect(m_cropControls, &CropPanel::cancelRequested,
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
      tr("Image (*.png *.jpg *.bmp *.jpeg)")); //FIXME - Add SVG and RAW support

  if (!originalFilePath.isEmpty()) {
    if (!ui->graphicsView->loadImage(originalFilePath)) {
        QMessageBox::warning(
            this,
            tr("Importation Error"),
            tr("Failed to load the image. Please check the file format and try again.")
        );
        return false;
    }
    finishCropUi();
    return true;
  }
  return false;
}

bool MainWindow::saveAs() {
    QString fileName = QFileDialog::getSaveFileName(
        this, tr("Save Image"), originalFilePath,
        tr("Image (*.png *.jpg *.bmp *.jpeg)")); //FIXME - Add SVG and RAW support

    if (!fileName.isEmpty()) {
        m_currentFilePath = fileName;
        if (!ui->graphicsView->saveAs(fileName)) {
            QMessageBox::warning(
                this,
                tr("Save Image"),
                tr("Failed to save the image. Please check the file format and try again.")
            );
            return false;
        }
        return true;
    }
    QMessageBox::information(
        this,
        tr("Save Image"),
        tr("No file name specified. The image was not saved.")
    );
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