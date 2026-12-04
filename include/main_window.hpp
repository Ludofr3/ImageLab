#pragma once

#include <QMainWindow>

#include "my_graphics_view.hpp"
#include "my_menu.hpp"
#include "my_tool_bar.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:

  bool importFile();
  bool saveAs();
  bool save();

private:
  MyGraphicsView *view;
  MyMenu *m_menu;
  MyToolBar *toolbar;
  QString m_currentFilePath;
  QString originalFilePath;
};
