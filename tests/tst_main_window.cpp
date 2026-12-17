#include <QtTest>
#include <QDialogButtonBox>
#include <QGraphicsPixmapItem>
#include <QGraphicsView>
#include <QPushButton>
#include <QStatusBar>
#include <QTemporaryDir>

#include "main_window.hpp"
#include "my_graphics_view.hpp"
#include "my_tool_bar.hpp"
#include "tools/image_test_utils.hpp"

class MainWindowTest : public QObject {
    Q_OBJECT

private slots:
    void mainWindowCreatesSingleViewAndToolbar()
    {
        MainWindow window;

        QCOMPARE(window.findChildren<QGraphicsView *>().size(), 1);
        QCOMPARE(window.findChildren<MyToolBar *>().size(), 1);
        QVERIFY(window.findChild<QAction *>("actionImport"));
        QVERIFY(window.findChild<QAction *>("actionRotateLeft"));
    }

    void designerRotateActionTransformsDisplayedImage()
    {
        QTemporaryDir dir;
        const QString path = TestTools::createImage(dir, "input.png", QSize(2, 3));
        QVERIFY(!path.isEmpty());

        MainWindow window;
        auto *view = static_cast<MyGraphicsView *>(
            window.findChild<QGraphicsView *>("graphicsView"));
        QVERIFY(view);
        QVERIFY(view->loadImage(path));

        auto *rotateLeft = window.findChild<QAction *>("actionRotateLeft");
        QVERIFY(rotateLeft);
        rotateLeft->trigger();

        auto *pixmap = qgraphicsitem_cast<QGraphicsPixmapItem *>(
            view->scene()->items().first());
        QVERIFY(pixmap);
        QCOMPARE(pixmap->pixmap().size(), QSize(3, 2));
    }

    void cropControlsAppearAtBottomOfMainWindow()
    {
        QTemporaryDir dir;
        const QString path = TestTools::createImage(dir, "input.png", QSize(100, 80));
        QVERIFY(!path.isEmpty());

        MainWindow window;
        window.resize(500, 400);
        auto *view = static_cast<MyGraphicsView *>(
            window.findChild<QGraphicsView *>("graphicsView"));
        QVERIFY(view);
        QVERIFY(view->loadImage(path));
        window.show();

        auto *toolbar = window.findChild<MyToolBar *>();
        QVERIFY(toolbar);
        toolbar->actions().last()->trigger();

        auto *cropControls = window.statusBar()->findChild<QWidget *>("cropControls");
        QVERIFY(cropControls);
        QVERIFY(cropControls->isVisible());
        QVERIFY(window.statusBar()->rect().contains(cropControls->geometry()));
        QVERIFY(window.statusBar()->rect().bottom() - cropControls->geometry().bottom() <= 4);

        auto *buttons = cropControls->findChild<QDialogButtonBox *>();
        QVERIFY(buttons);
        buttons->button(QDialogButtonBox::Cancel)->click();
        QVERIFY(!cropControls->isVisible());
    }
};

QTEST_MAIN(MainWindowTest)
#include "tst_main_window.moc"
