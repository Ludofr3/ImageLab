#pragma once

#include "my_graphics_view.hpp"

#include <QToolBar>


class MyToolBar : public QToolBar {
    Q_OBJECT
public:
    explicit MyToolBar(QWidget *parent = nullptr);
    explicit MyToolBar(MyGraphicsView *view, QWidget *parent = nullptr);
    ~MyToolBar() override = default;

signals:
    void cropRequested();

private:
    void addViewActions(MyGraphicsView *view);
};
