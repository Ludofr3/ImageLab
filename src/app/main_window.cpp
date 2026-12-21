#include "main_window.hpp"
#include "panels/crop/crop_panel.hpp"

#include "ui_main_window.h"

#include <QFileDialog>
#include <QDir>
#include <QMessageBox>
#include <QDockWidget>
#include <QTextEdit>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    
    m_cropPanel = new CropPanel(ui->ToolPanelStacked);
    m_editPanel = new EditPanel(ui->ToolPanelStacked);
    m_historyPanel = new HistoryPanel(ui->ToolPanelStacked);
    m_infoPanel = new InfoPanel(ui->ToolPanelStacked);
    m_presetPanel = new PresetPanel(ui->ToolPanelStacked);
    m_removePanel = new RemovePanel(ui->ToolPanelStacked);

    ui->ToolPanelStacked->addWidget(m_cropPanel);
    ui->ToolPanelStacked->addWidget(m_editPanel);
    ui->ToolPanelStacked->addWidget(m_historyPanel);
    ui->ToolPanelStacked->addWidget(m_infoPanel);
    ui->ToolPanelStacked->addWidget(m_presetPanel);
    ui->ToolPanelStacked->addWidget(m_removePanel);

    // ui->ToolPanelStacked->hide();

    //SECTION - Menu Bar Setup

    ui->actionImport->setShortcut(QKeySequence::Open);
    connect(ui->actionImport, &QAction::triggered, this, &MainWindow::importFile);
    ui->actionImport->setShortcut(QKeySequence::Save);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::save);
    ui->actionImport->setShortcut(QKeySequence::SaveAs);
    connect(ui->actionExport, &QAction::triggered, this, &MainWindow::exportFile);
    ui->actionImport->setShortcut(QKeySequence::Quit);
    connect(ui->actionQuit, &QAction::triggered, this, &MainWindow::close);
    //!SECTION
    
    //SECTION - Tool Bar Setup
    ui->toolBar->setMovable(false);
    ui->ToolPanelDock->hide();
    connect(ui->actionCropPanel, &QAction::triggered, ui->ToolPanelDock, [this] {
        panel_state_changed(ui->ToolPanelDock, ui->ToolPanelStacked, ui->cropPanel);
    });
    connect(ui->actionEditPanel, &QAction::triggered, ui->ToolPanelDock, [this] {
        panel_state_changed(ui->ToolPanelDock, ui->ToolPanelStacked, ui->editPanel);
    });
    connect(ui->actionPresetPanel, &QAction::triggered, ui->ToolPanelDock, [this] {
        panel_state_changed(ui->ToolPanelDock, ui->ToolPanelStacked, ui->presetPanel);
    });
    connect(ui->actionRemovePanel, &QAction::triggered, ui->ToolPanelDock, [this] {
        panel_state_changed(ui->ToolPanelDock, ui->ToolPanelStacked, ui->removePanel);
    });
    connect(ui->actionHistoryPanel, &QAction::triggered, ui->ToolPanelDock, [this] {
        panel_state_changed(ui->ToolPanelDock, ui->ToolPanelStacked, ui->historyPanel);
    });
    connect(ui->actionInfoPanel, &QAction::triggered, ui->ToolPanelDock, [this] {
        panel_state_changed(ui->ToolPanelDock, ui->ToolPanelStacked, ui->infoPanel);
    });
    //!SECTION

    //SECTION - Status bar
    ui->statusbar->showMessage(tr("Ready"));
    //!SECTION
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::panel_state_changed(QDockWidget *dock, QStackedWidget *stacked, QWidget *panel) {
    if (dock->isVisible() && stacked->currentWidget() == panel) {
        dock->hide();
    } else {
        stacked->setCurrentWidget(panel);
        dock->show();
        dock->raise();
    }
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
    return true;
  }
  return false;
}

bool MainWindow::exportFile() {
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
        return exportFile();
    } else {
        return ui->graphicsView->saveAs(m_currentFilePath);
    }
}

void MainWindow::onCropRequested() {
    if (ui->graphicsView->startCropImage()) {
        ui->statusbar->clearMessage();
        // m_cropControls->show();
    }
}

void MainWindow::finishCropUi() {
    // m_cropControls->hide();
    ui->statusbar->showMessage(tr("Ready"));
}