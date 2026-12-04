#include "my_menu.hpp"

MyMenu::MyMenu(QWidget *parent) : QMenu(tr("&Fichier"), parent)
{
    QAction *importAction = addAction("&Import");
    QAction *exitAction = addAction("&Exit");
    QAction *exportAction = addAction("&Export");

    connect(importAction, &QAction::triggered, this, [this] { emit importRequested(); });
    connect(exportAction, &QAction::triggered, this, [this] { emit exportRequested(); });
    connect(exitAction, &QAction::triggered, parent, &QWidget::close);
}

MyMenu::~MyMenu() {}
