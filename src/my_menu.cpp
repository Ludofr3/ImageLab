#include "my_menu.hpp"

MyMenu::MyMenu(QWidget *parent) : QMenu(tr("&Fichier"), parent)
{
    QAction *importAction = this->addAction("&Import");
    QAction *exportAction = this->addAction("&Export");
    QAction *exitAction = this->addAction("&Exit");

    connect(importAction, &QAction::triggered, this, [this] { emit importRequested(); });
    connect(exportAction, &QAction::triggered, this, [this] { emit exportRequested(); });
    connect(exitAction, &QAction::triggered, parent, &QWidget::close);

}

MyMenu::~MyMenu() {}
