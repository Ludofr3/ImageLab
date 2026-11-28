#pragma once

#include <QMainWindow>
#include <QLabel>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:

  void importFile();
  void increment();

private:
  QLabel *tag;
  int count = 0;
};
