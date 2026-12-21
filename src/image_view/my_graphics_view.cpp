#include "my_graphics_view.hpp"

#include <QFileInfo>

MyGraphicsView::MyGraphicsView(QWidget *parent)
    : QGraphicsView(parent),
      m_scene(new QGraphicsScene(this))
{
    QGraphicsView::setScene(m_scene);
}

MyGraphicsView::~MyGraphicsView() = default;

bool MyGraphicsView::loadImage(const QString &fileName) {
    QImage loadedImage;
    if (!loadedImage.load(fileName)) {
        return false;
    }

    finishCrop();
    m_originalImg = loadedImage;
    m_transformedImg = m_originalImg;
    
    m_scene->clear();
    
    m_imgItem = m_scene->addPixmap(QPixmap::fromImage(m_originalImg));
    m_scene->setSceneRect(m_imgItem->boundingRect());

    fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
    return true;
}

bool MyGraphicsView::saveAs(const QString &fileName) {
    if (m_transformedImg.isNull()) {
        return false;
    }
    QString format = "PNG";
    const QString suffix = QFileInfo(fileName).suffix().toUpper();

    if (suffix == "JPG" || suffix == "JPEG") {
        format = "JPEG";
    } else if (suffix == "BMP") {
        format = "BMP";
    }

    return m_transformedImg.save(fileName, format.toUtf8().constData());
}

void MyGraphicsView::rotateImage(int angle) {
    if (m_transformedImg.isNull() || !m_imgItem) {
        return;
    }
    QTransform rotate;
    rotate.rotate(angle);
    m_transformedImg = m_transformedImg.transformed(rotate, Qt::SmoothTransformation);

    m_imgItem->setPixmap(QPixmap::fromImage(m_transformedImg));
    m_scene->setSceneRect(m_imgItem->boundingRect());
}

void MyGraphicsView::flipImage(bool horizontal) {
    if (m_transformedImg.isNull() || !m_imgItem) {
        return;
    }
    QTransform flip;
    if (horizontal) {
        flip.scale(-1, 1);
    } else {
        flip.scale(1, -1);
    }
    m_transformedImg = m_transformedImg.transformed(flip, Qt::SmoothTransformation);
    
    m_imgItem->setPixmap(QPixmap::fromImage(m_transformedImg));
    m_scene->setSceneRect(m_imgItem->boundingRect());
}

bool MyGraphicsView::startCropImage() {
    if (!m_imgItem || m_transformedImg.isNull()) {
        return false;
    }
    if (m_cropRect) {
        return true;
    }

    const QRectF imageBounds = m_imgItem->boundingRect();
    const qreal insetX = imageBounds.width() * 0.1;
    const qreal insetY = imageBounds.height() * 0.1;
    QRectF selection = imageBounds.adjusted(insetX, insetY, -insetX, -insetY);
    if (selection.isEmpty()) {
        selection = imageBounds;
    }
    m_cropRect = new ResizableRect(selection, m_imgItem);
    return true;
}

void MyGraphicsView::applyCrop() {
    if (!m_cropRect || !m_imgItem || m_transformedImg.isNull()) {
        finishCrop();
        return;
    }

    const QRect cropArea = m_cropRect->mapRectToItem(
        m_imgItem, m_cropRect->rect()).toAlignedRect().intersected(
            m_transformedImg.rect());
    if (!cropArea.isEmpty()) {
        m_transformedImg = m_transformedImg.copy(cropArea);

        m_imgItem->setPixmap(QPixmap::fromImage(m_transformedImg));
        m_scene->setSceneRect(m_imgItem->boundingRect());
    }

    finishCrop();
}

void MyGraphicsView::rejectCrop() {
    finishCrop();
}

void MyGraphicsView::finishCrop() {
    delete m_cropRect;
    m_cropRect = nullptr;
}