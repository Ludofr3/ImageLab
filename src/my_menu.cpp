#include "my_menu.hpp"

MyMenu::MyMenu(QWidget *parent) : QMenu(tr("&File"), parent)
{
    QAction *importAction = addAction(tr("&Import"));
    importAction->setObjectName("actionImport");
    importAction->setShortcut(QKeySequence::Open);
    connect(importAction, &QAction::triggered,
        this, &MyMenu::importRequested);

    QAction *saveAsAction = addAction(tr("Save &as"));
    saveAsAction->setObjectName("actionSaveAs");
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    connect(saveAsAction, &QAction::triggered,
        this, &MyMenu::saveAsRequested);

    QAction *saveAction = addAction(tr("&Save"));
    saveAction->setObjectName("actionSave");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered,
        this, &MyMenu::saveRequested);

    addSeparator();

    QAction *exitAction = addAction(tr("E&xit"));
    exitAction->setObjectName("actionExit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered,
        this, &MyMenu::exitRequested);
}

MyMenu::~MyMenu() = default;
