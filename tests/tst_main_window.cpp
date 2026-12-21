#include <QtTest>
#include <QGraphicsView>

#include "app/main_window.hpp"

class MainWindowTest : public QObject {
    Q_OBJECT

private slots:
    void mainWindowCreatesSingleView()
    {
        MainWindow window;

        QCOMPARE(window.findChildren<QGraphicsView *>().size(), 1);
        QVERIFY(window.findChild<QAction *>("actionImport"));
    }
};

QTEST_MAIN(MainWindowTest)
#include "tst_main_window.moc"
