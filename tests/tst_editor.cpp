#include <QtTest>
#include <QGraphicsPixmapItem>
#include <QSignalSpy>
#include <QTemporaryDir>

#include "my_graphics_view.hpp"
#include "my_menu.hpp"
#include "my_tool_bar.hpp"

class EditorTest : public QObject
{
    Q_OBJECT

private:
    QString createImage(QTemporaryDir &dir, const QString &name, QSize size)
    {
        QImage image(size, QImage::Format_ARGB32);
        image.fill(Qt::red);

        const QString path = dir.filePath(name);
        return image.save(path) ? path : QString{};
    }

private slots:
    void loadImageAddsPixmapToScene()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        const QString path = createImage(dir, "input.png", QSize(2, 3));
        QVERIFY(!path.isEmpty());

        MyGraphicsView view;
        QVERIFY(view.loadImage(path));

        const auto items = view.scene()->items();
        QCOMPARE(items.size(), 1);

        auto *pixmapItem =
            qgraphicsitem_cast<QGraphicsPixmapItem *>(items.first());

        QVERIFY(pixmapItem);
        QCOMPARE(pixmapItem->pixmap().size(), QSize(2, 3));
    }

    void rotate90ChangesDisplayedPixmapDimensions()
    {
        QTemporaryDir dir;
        const QString path = createImage(dir, "input.png", QSize(2, 3));
        QVERIFY(!path.isEmpty());

        MyGraphicsView view;
        QVERIFY(view.loadImage(path));

        view.rotateImage(90);

        auto *pixmapItem = qgraphicsitem_cast<QGraphicsPixmapItem *>(
            view.scene()->items().first());

        QVERIFY(pixmapItem);
        QCOMPARE(pixmapItem->pixmap().size(), QSize(3, 2));
    }

    

    
};

QTEST_MAIN(EditorTest)
#include "tst_editor.moc"