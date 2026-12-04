#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>

class MyGraphicsView : public QGraphicsView
{
public:
    explicit MyGraphicsView(QWidget *parent = nullptr);
    ~MyGraphicsView();

    bool loadImage(const QString &fileName);
    void rotateImage(int angle);
private:
    QGraphicsScene *m_scene;
    QImage m_img;
};

