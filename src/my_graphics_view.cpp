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
    m_img.load(fileName);
    if (m_img.isNull()) {
        return false;
    }

    m_scene->clear();
    m_scene->addPixmap(QPixmap::fromImage(m_img));
    m_scene->setSceneRect(m_img.rect());

    fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
    return true;
}

void MyGraphicsView::rotateImage(int angle) {
    QTransform rotate;
    rotate.rotate(angle);
    setTransform(rotate * transform());
}

void MyGraphicsView::flipImage(bool horizontal) {
    QTransform flip;
    if (horizontal) {
        flip.scale(-1, 1);
    } else {
        flip.scale(1, -1);
    }
    setTransform(flip * transform());
}