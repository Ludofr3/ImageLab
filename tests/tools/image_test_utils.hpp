#pragma once

#include <QImage>
#include <QTemporaryDir>
#include <QString>
#include <QSize>
#include <QColor>

namespace TestTools
{
    inline QString createImage(
        const QTemporaryDir &dir,
        const QString &name,
        QSize size,
        QColor color = Qt::red)
    {
        QImage image(size, QImage::Format_ARGB32);
        image.fill(color);

        const QString path = dir.filePath(name);
        return image.save(path) ? path : QString{};
    }
}