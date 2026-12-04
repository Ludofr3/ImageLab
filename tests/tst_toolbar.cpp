#include <QtTest/QtTest>
#include <QGraphicsPixmapItem>
#include <QTemporaryDir>

#include "my_tool_bar.hpp"
#include "tools/image_test_utils.hpp"
class ToolBarTest : public QObject {
    Q_OBJECT

private slots:

    void toolbarRotateLeftRotatesItsView()
    {
        QTemporaryDir dir;
        const QString path = TestTools::createImage(dir, "input.png", QSize(2, 3));
        QVERIFY(!path.isEmpty());

        MyGraphicsView view;
        QVERIFY(view.loadImage(path));

        MyToolBar toolbar(&view);
        QVERIFY(!toolbar.actions().isEmpty());

        // FIXME: This test assumes that the first action is Rotate Left. If the order of actions changes, this test will fail.
        toolbar.actions().first()->trigger();

        auto *pixmapItem = qgraphicsitem_cast<QGraphicsPixmapItem *>(
            view.scene()->items().first());

        QVERIFY(pixmapItem);
        QCOMPARE(pixmapItem->pixmap().size(), QSize(3, 2));
    }
};

QTEST_MAIN(ToolBarTest)
#include "tst_toolbar.moc"