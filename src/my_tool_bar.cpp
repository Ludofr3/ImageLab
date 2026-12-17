#include "my_tool_bar.hpp"

MyToolBar::MyToolBar(MyGraphicsView *view, QWidget *parent)
    : QToolBar(tr("Tools"), parent)
{
    setObjectName("toolBar");
    setIconSize(QSize(24, 24));
    addViewActions(view);
}

void MyToolBar::addViewActions(MyGraphicsView *view)
{
    QAction *rotateLeftAction = addAction(QIcon(":icons/rotate-left.svg"), tr("Rotate Left"));
    rotateLeftAction->setObjectName("actionRotateLeft");
    connect(rotateLeftAction, &QAction::triggered, view, [view]() {
        view->rotateImage(-90);
    });

    QAction *rotateRightAction = addAction(QIcon(":icons/rotate-right.svg"), tr("Rotate Right"));
    rotateRightAction->setObjectName("actionRotateRight");
    connect(rotateRightAction, &QAction::triggered, view, [view]() {
        view->rotateImage(90);
    });

    QAction *flipHorizontalAction = addAction(QIcon(":icons/flip-horizontal.svg"), tr("Flip Horizontal"));
    flipHorizontalAction->setObjectName("actionFlipHorizontal");
    connect(flipHorizontalAction, &QAction::triggered, view, [view]() {
        view->flipImage(true);
    });

    QAction *flipVerticalAction = addAction(QIcon(":icons/flip-vertical.svg"), tr("Flip Vertical"));
    flipVerticalAction->setObjectName("actionFlipVertical");
    connect(flipVerticalAction, &QAction::triggered, view, [view]() {
        view->flipImage(false);
    });

    addSeparator();

    QAction *cropAction = addAction(QIcon(":/icons/crop.svg"), tr("Crop"));
    cropAction->setObjectName("actionCrop");
    connect(cropAction, &QAction::triggered, this, [this] {
        emit cropRequested();
    });
}