#include <QtTest>
#include <QSignalSpy>

#include "my_menu.hpp"
#include "my_graphics_view.hpp"

class MenuTest : public QObject {
    Q_OBJECT

private slots:
    void importMenuActionEmitsRequest()
    {
        MyMenu menu;
        QSignalSpy spy(&menu, &MyMenu::importRequested);

        QVERIFY(spy.isValid());
        QVERIFY(!menu.actions().isEmpty());

        auto *importAction = menu.findChild<QAction *>(QStringLiteral("actionImport"));

        QVERIFY(importAction);
        importAction->trigger();

        QCOMPARE(spy.count(), 1);
    }
};

QTEST_MAIN(MenuTest)
#include "tst_menu.moc"