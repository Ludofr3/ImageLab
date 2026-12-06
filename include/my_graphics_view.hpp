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
    bool saveAs(const QString &fileName);

    void rotateImage(int angle);
    void flipImage(bool horizontal);

    void cropImage();
private:
    QGraphicsScene *m_scene;
    QGraphicsPixmapItem *m_imgItem = nullptr;
    QImage m_originalImg;
    QImage m_transformedImg;
};

