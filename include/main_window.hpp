#pragma once

#include <QMainWindow>
#include <QLabel>

#include <QGraphicsScene>
#include <QLayout>

#include "label_image.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:

  void importFile();

private:
  LabelImage *qLblImg;
  QVBoxLayout *layout;


};
