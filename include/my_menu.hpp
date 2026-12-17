#pragma once

#include <QMenu>

class MyMenu : public QMenu {
    Q_OBJECT
public:
    explicit MyMenu(QWidget *parent = nullptr);
    ~MyMenu();

signals:
  void importRequested();
  void saveAsRequested();
  void saveRequested();
  void exitRequested();
};