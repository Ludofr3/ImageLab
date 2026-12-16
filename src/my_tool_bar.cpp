#include "my_tool_bar.hpp"

MyToolBar::MyToolBar(QWidget *parent)
    : QToolBar(parent)
{
}

MyToolBar::MyToolBar(MyGraphicsView *view, QWidget *parent)
    : QToolBar(tr("Toolbar"), parent)
{
    addViewActions(view);
}

void MyToolBar::addViewActions(MyGraphicsView *view)
{
    QAction *rotateLeftAction = addAction(QIcon(":icons/rotate-left.svg"), tr("Rotate Left"));
    connect(rotateLeftAction, &QAction::triggered, view, [view]() {
        view->rotateImage(-90);
    });

    QAction *rotateRightAction = addAction(QIcon(":icons/rotate-right.svg"), tr("Rotate Right"));
    connect(rotateRightAction, &QAction::triggered, view, [view]() {
        view->rotateImage(90);
    });

    QAction *flipHorizontalAction = addAction(QIcon(":icons/flip-horizontal.svg"), tr("Flip Horizontal"));
    connect(flipHorizontalAction, &QAction::triggered, view, [view]() {
        view->flipImage(true);
    });

    QAction *flipVerticalAction = addAction(QIcon(":icons/flip-vertical.svg"), tr("Flip Vertical"));
    connect(flipVerticalAction, &QAction::triggered, view, [view]() {
        view->flipImage(false);
    });

    QAction *cropAction = addAction(QIcon(":/icons/crop.svg"), tr("Crop"));
    connect(cropAction, &QAction::triggered, this, [this] {
        emit cropRequested();
    });
}