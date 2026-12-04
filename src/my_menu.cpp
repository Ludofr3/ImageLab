#include "my_menu.hpp"

MyMenu::MyMenu(QWidget *parent) : QMenu(tr("&Fichier"), parent)
{
    QAction *importAction = this->addAction("&Import");
    connect(importAction, &QAction::triggered, this, [this] { emit importRequested(); });
    importAction->setShortcut(QKeySequence::Open); //NOTE - Ctrl + O
    
    QAction *saveAsAction = this->addAction("&Save as");
    connect(saveAsAction, &QAction::triggered, this, [this] { emit saveAsRequested(); });
    saveAsAction->setShortcut(QKeySequence::SaveAs); //NOTE - Ctrl + Shift + S
    
    QAction *saveAction = this->addAction("&Save");
    connect(saveAction, &QAction::triggered, this, [this] { emit saveRequested(); });
    saveAction->setShortcut(QKeySequence::Save); //NOTE - Ctrl + S

    QAction *exitAction = this->addAction("&Exit");
    connect(exitAction, &QAction::triggered, parent, &QWidget::close);
    exitAction->setShortcut(QKeySequence::Quit); //NOTE - Ctrl + Q


}

MyMenu::~MyMenu() {}
