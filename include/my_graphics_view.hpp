#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

class MyGraphicsView : public QGraphicsView
{
public:
    explicit MyGraphicsView(QWidget *parent = nullptr);
    ~MyGraphicsView();

    bool loadImage(const QString &fileName);
    bool exportImage(const QString &fileName);

    void rotateImage(int angle);
    void flipImage(bool horizontal);

private:
    QGraphicsScene *m_scene;
    QGraphicsPixmapItem *m_imgItem;
    QImage m_originalImg;
    QImage m_transformedImg;
};

