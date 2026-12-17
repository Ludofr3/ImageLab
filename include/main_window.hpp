#pragma once

#include <QMainWindow>
#include <QString>

namespace Ui {
class MainWindow;
}

class CropPanel;
class QWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:

  bool importFile();
  bool saveAs();
  bool save();

  void onCropRequested();

private:
  Ui::MainWindow *ui;
  CropPanel *m_cropControls;
  QString m_currentFilePath;
  QString originalFilePath;

  void finishCropUi();
};
