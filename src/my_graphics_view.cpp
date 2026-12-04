#include "my_graphics_view.hpp"

MyGraphicsView::MyGraphicsView(QWidget *parent)
    : QGraphicsView(parent),
      m_scene(new QGraphicsScene(this))
{
    QGraphicsView::setScene(m_scene);
}

MyGraphicsView::~MyGraphicsView() {
    delete m_scene;
}

bool MyGraphicsView::loadImage(const QString &fileName) {
    m_originalImg.load(fileName);
    if (m_originalImg.isNull()) {
        return false;
    }

    m_transformedImg = m_originalImg;
    
    m_scene->clear();
    m_imgItem = m_scene->addPixmap(QPixmap::fromImage(m_originalImg));
    m_scene->setSceneRect(m_imgItem->boundingRect());

    fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
    return true;
}

bool MyGraphicsView::exportImage(const QString &fileName) {
    if (m_transformedImg.isNull()) {
        return false;
    }
    return m_transformedImg.save(fileName);
}

//FIXME - Image not centered after rotation or flip
void MyGraphicsView::rotateImage(int angle) {
    QTransform rotate;
    rotate.rotate(angle);
    m_transformedImg = m_transformedImg.transformed(rotate, Qt::SmoothTransformation);
    m_imgItem->setPixmap(QPixmap::fromImage(m_transformedImg));
}

void MyGraphicsView::flipImage(bool horizontal) {
    QTransform flip;
    if (horizontal) {
        flip.scale(-1, 1);
    } else {
        flip.scale(1, -1);
    }
    m_transformedImg = m_transformedImg.transformed(flip, Qt::SmoothTransformation);
    m_imgItem->setPixmap(QPixmap::fromImage(m_transformedImg));
}