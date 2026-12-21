#pragma once

#include "resizable_rect.hpp"

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

class MyGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit MyGraphicsView(QWidget *parent = nullptr);
    ~MyGraphicsView();

    bool loadImage(const QString &fileName);
    bool saveAs(const QString &fileName);

    void rotateImage(int angle);
    void flipImage(bool horizontal);

    bool startCropImage();
    void applyCrop();
    void rejectCrop();

private:
    QGraphicsScene *m_scene;

    QImage m_originalImg;
    QImage m_transformedImg;
    QGraphicsPixmapItem *m_imgItem = nullptr;

    ResizableRect *m_cropRect = nullptr;

    void finishCrop();
};

