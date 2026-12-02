#pragma once

#include <QMainWindow>

#include "my_graphics_view.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:

  bool importFile();

private:
  MyGraphicsView *view;
};
