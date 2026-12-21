#pragma once

#include "panels/crop/crop_panel.hpp"
#include "panels/edit/edit_panel.hpp"
#include "panels/history/history_panel.hpp"
#include "panels/info/info_panel.hpp"
#include "panels/preset/preset_panel.hpp"
#include "panels/remove/remove_panel.hpp"

#include <QMainWindow>
#include <QString>
#include <QStackedWidget>
#include <QDockWidget>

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
  bool exportFile();
  bool save();

  void onCropRequested();

private:
  Ui::MainWindow *ui;
  CropPanel *m_cropPanel;
  EditPanel *m_editPanel;
  HistoryPanel *m_historyPanel;
  InfoPanel *m_infoPanel;
  PresetPanel *m_presetPanel;
  RemovePanel *m_removePanel;

  QString m_currentFilePath;
  QString originalFilePath;

private:
  void panel_state_changed(QDockWidget *dock, QStackedWidget *stacked, QWidget *panel);
  void finishCropUi();
};
