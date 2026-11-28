#pragma once

#include <QMainWindow>
#include <QLabel>

#include <QGraphicsScene>
#include <QLayout>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:

  void importFile();

private:
  QLabel *imageLabel;
  QVBoxLayout *layout;


};
