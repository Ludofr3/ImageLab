#include <QtTest>
#include <QGraphicsPixmapItem>
#include <QSignalSpy>
#include <QTemporaryDir>

#include "image_view/my_graphics_view.hpp"
#include "tools/image_test_utils.hpp"

class ViewTest : public QObject {
    Q_OBJECT

private slots:
        void loadImageAddsPixmapToScene()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        const QString path = TestTools::createImage(dir, "input.png", QSize(2, 3));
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
        const QString path = TestTools::createImage(dir, "input.png", QSize(2, 3));
        QVERIFY(!path.isEmpty());

        MyGraphicsView view;
        QVERIFY(view.loadImage(path));

        view.rotateImage(90);

        auto *pixmapItem = qgraphicsitem_cast<QGraphicsPixmapItem *>(
            view.scene()->items().first());

        QVERIFY(pixmapItem);
        QCOMPARE(pixmapItem->pixmap().size(), QSize(3, 2));
    }

    void applyCropUsesSelection()
    {
        QTemporaryDir dir;
        const QString path = TestTools::createImage(dir, "input.png", QSize(100, 80));
        QVERIFY(!path.isEmpty());

        MyGraphicsView view;
        QVERIFY(view.loadImage(path));
        QVERIFY(view.startCropImage());
        view.applyCrop();
        QCOMPARE(view.scene()->items().size(), 1);

        const QString outputPath = dir.filePath("cropped.png");
        QVERIFY(view.saveAs(outputPath));
        QCOMPARE(QImage(outputPath).size(), QSize(80, 64));
    }

    void cancelCropKeepsOriginalImage()
    {
        QTemporaryDir dir;
        const QString path = TestTools::createImage(dir, "input.png", QSize(100, 80));
        QVERIFY(!path.isEmpty());

        MyGraphicsView view;
        QVERIFY(view.loadImage(path));
        QVERIFY(view.startCropImage());
        view.rejectCrop();
        QCOMPARE(view.scene()->items().size(), 1);

        const QString outputPath = dir.filePath("unchanged.png");
        QVERIFY(view.saveAs(outputPath));
        QCOMPARE(QImage(outputPath).size(), QSize(100, 80));
    }
};

QTEST_MAIN(ViewTest)
#include "tst_view.moc"