#include <QtTest>
#include <QSignalSpy>

#include "my_menu.hpp"

class MenuTest : public QObject {
    Q_OBJECT

private slots:
    void importMenuActionEmitsRequest()
    {
        MyMenu menu;
        QSignalSpy spy(&menu, &MyMenu::importRequested);

        QVERIFY(spy.isValid());
        QVERIFY(!menu.actions().isEmpty());

        // FIXME: This test assumes that the first action is Import. If the order of actions changes, this test will fail.
        menu.actions().first()->trigger();

        QCOMPARE(spy.count(), 1);
    }
};

QTEST_MAIN(MenuTest)
#include "tst_menu.moc"