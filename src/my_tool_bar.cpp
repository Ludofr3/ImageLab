#include "my_tool_bar.hpp"

MyToolBar::MyToolBar(MyGraphicsView *view,QWidget *parent) : QToolBar(tr("Toolbar"), parent)
{
    addSeparator();

    QAction *rotateAction = addAction("Rotate");
    connect(rotateAction, &QAction::triggered, view, &MyGraphicsView::rotateImage);
}

MyToolBar::~MyToolBar() {}