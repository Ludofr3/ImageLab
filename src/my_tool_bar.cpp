#include "my_tool_bar.hpp"

MyToolBar::MyToolBar(MyGraphicsView *view,QWidget *parent) : QToolBar(tr("Toolbar"), parent)
{
    QAction *rotateLeftAction = addAction(QIcon(":icons/rotate-left.svg"), tr("Rotate Left"));
    connect(rotateLeftAction, &QAction::triggered, view, [view]() {
        view->rotateImage(-90);
    });

    QAction *rotateRightAction = addAction(QIcon(":icons/rotate-right.svg"), tr("Rotate Right"));
    connect(rotateRightAction, &QAction::triggered, view, [view]() {
        view->rotateImage(90);
    });

}

MyToolBar::~MyToolBar() {}      