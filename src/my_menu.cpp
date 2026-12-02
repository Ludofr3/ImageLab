#include "my_menu.hpp"

MyMenu::MyMenu(QWidget *parent) : QMenu(tr("&Fichier"), parent)
{
    QAction *importAction = addAction("&Import");
    QAction *exitAction = addAction("&Exit");
  
    connect(importAction, &QAction::triggered, this, [this] { emit importRequested(); });
    connect(exitAction, &QAction::triggered, parent, &QWidget::close);
}

MyMenu::~MyMenu() {}
