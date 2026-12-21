/*
 * Unit tests for OpaqueInactiveWindows
 *
 * Translucent areas keep their configured opacity while their window is
 * active and become fully opaque while it is inactive, only when enabled.
 */

#include <QStandardPaths>
#include <QTest>
#include <QWidget>

#include "mojaveopacity.h"

class OpaqueInactiveWindowsTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();
    void init();

    void testDefaultIsOff();
    void testDisabledKeepsOpacity();
    void testInactiveWindowIsOpaque();
    void testActiveWindowKeepsOpacity();
    void testNoWidgetKeepsOpacity();
};

void OpaqueInactiveWindowsTest::initTestCase()
{
    QStandardPaths::setTestModeEnabled(true);
}

void OpaqueInactiveWindowsTest::init()
{
    Mojave::StyleConfigData::self()->setDefaults();
}

void OpaqueInactiveWindowsTest::testDefaultIsOff()
{
    QCOMPARE(Mojave::StyleConfigData::opaqueInactiveWindows(), false);
}

void OpaqueInactiveWindowsTest::testDisabledKeepsOpacity()
{
    QWidget window; // never shown, so never active
    QCOMPARE(Mojave::effectiveOpacity(75, &window), 75);
}

void OpaqueInactiveWindowsTest::testInactiveWindowIsOpaque()
{
    Mojave::StyleConfigData::setOpaqueInactiveWindows(true);
    QWidget window;
    QWidget child(&window);
    QCOMPARE(Mojave::effectiveOpacity(75, &window), 100);
    QCOMPARE(Mojave::effectiveOpacity(0, &child), 100);
}

void OpaqueInactiveWindowsTest::testActiveWindowKeepsOpacity()
{
    Mojave::StyleConfigData::setOpaqueInactiveWindows(true);
    QWidget window;
    QWidget child(&window);
    window.show();
    window.activateWindow();
    if (!QTest::qWaitForWindowActive(&window))
        QSKIP("window activation is not supported by this platform");
    QCOMPARE(Mojave::effectiveOpacity(75, &window), 75);
    QCOMPARE(Mojave::effectiveOpacity(75, &child), 75);
}

void OpaqueInactiveWindowsTest::testNoWidgetKeepsOpacity()
{
    Mojave::StyleConfigData::setOpaqueInactiveWindows(true);
    QCOMPARE(Mojave::effectiveOpacity(75, nullptr), 75);
}

QTEST_MAIN(OpaqueInactiveWindowsTest)
#include "opaqueinactivewindows_test.moc"
