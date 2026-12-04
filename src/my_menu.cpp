#include "my_menu.hpp"

MyMenu::MyMenu(QWidget *parent) : QMenu(tr("&Fichier"), parent)
{
    QAction *importAction = this->addAction("&Import");
    QAction *saveAsAction = this->addAction("&Save as");
    QAction *saveAction = this->addAction("&Save");
    QAction *exitAction = this->addAction("&Exit");

    connect(importAction, &QAction::triggered, this, [this] { emit importRequested(); });
    connect(saveAsAction, &QAction::triggered, this, [this] { emit saveAsRequested(); });
    connect(saveAction, &QAction::triggered, this, [this] { emit saveRequested(); });
    connect(exitAction, &QAction::triggered, parent, &QWidget::close);

}

MyMenu::~MyMenu() {}
