/*
 * Unit tests for DolphinViewOpacity configuration
 *
 * Tests the new DolphinViewOpacity setting that controls
 * transparency of Dolphin's main file view area.
 */

#include <QTest>
#include <QTemporaryDir>
#include <QStandardPaths>

#include "win10styleconfigdata.h"

class DolphinViewOpacityTest : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir m_tempDir;

private Q_SLOTS:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // Configuration tests
    void testDefaultValue();
    void testSetAndGetValue();
    void testBoundaryValues();
    void testPersistence();
    void testIndependentFromSidebarOpacity();
};

void DolphinViewOpacityTest::initTestCase()
{
    // Use temporary directory for config files
    QVERIFY(m_tempDir.isValid());
    QStandardPaths::setTestModeEnabled(true);
}

void DolphinViewOpacityTest::cleanupTestCase()
{
    QStandardPaths::setTestModeEnabled(false);
}

void DolphinViewOpacityTest::init()
{
    // Reset to defaults before each test
    Win10::StyleConfigData::self()->setDefaults();
}

void DolphinViewOpacityTest::cleanup()
{
    // Nothing to clean up
}

void DolphinViewOpacityTest::testDefaultValue()
{
    // The default value should be 100 (fully opaque)
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 100);
}

void DolphinViewOpacityTest::testSetAndGetValue()
{
    // Test setting various valid values
    Win10::StyleConfigData::setDolphinViewOpacity(50);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 50);

    Win10::StyleConfigData::setDolphinViewOpacity(0);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 0);

    Win10::StyleConfigData::setDolphinViewOpacity(75);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 75);

    Win10::StyleConfigData::setDolphinViewOpacity(100);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 100);
}

void DolphinViewOpacityTest::testBoundaryValues()
{
    // Test minimum value (0 = fully transparent)
    Win10::StyleConfigData::setDolphinViewOpacity(0);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 0);

    // Test maximum value (100 = fully opaque)
    Win10::StyleConfigData::setDolphinViewOpacity(100);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 100);

    // Test value at 1 (near minimum)
    Win10::StyleConfigData::setDolphinViewOpacity(1);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 1);

    // Test value at 99 (near maximum)
    Win10::StyleConfigData::setDolphinViewOpacity(99);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 99);
}

void DolphinViewOpacityTest::testPersistence()
{
    // Set a non-default value
    Win10::StyleConfigData::setDolphinViewOpacity(42);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 42);

    // Save configuration
    Win10::StyleConfigData::self()->save();

    // Reset to defaults
    Win10::StyleConfigData::self()->setDefaults();
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 100);

    // Reload configuration
    Win10::StyleConfigData::self()->load();
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 42);
}

void DolphinViewOpacityTest::testIndependentFromSidebarOpacity()
{
    // Set different values for view and sidebar opacity
    Win10::StyleConfigData::setDolphinViewOpacity(30);
    Win10::StyleConfigData::setDolphinSidebarOpacity(70);

    // Verify they are independent
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 30);
    QCOMPARE(Win10::StyleConfigData::dolphinSidebarOpacity(), 70);

    // Change one, verify the other is unaffected
    Win10::StyleConfigData::setDolphinViewOpacity(50);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 50);
    QCOMPARE(Win10::StyleConfigData::dolphinSidebarOpacity(), 70);

    Win10::StyleConfigData::setDolphinSidebarOpacity(25);
    QCOMPARE(Win10::StyleConfigData::dolphinViewOpacity(), 50);
    QCOMPARE(Win10::StyleConfigData::dolphinSidebarOpacity(), 25);
}

QTEST_MAIN(DolphinViewOpacityTest)
#include "dolphinviewopacity_test.moc"
