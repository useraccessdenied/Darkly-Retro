/*
 * Unit tests for DolphinViewOpacity configuration
 *
 * Tests the new DolphinViewOpacity setting that controls
 * transparency of Dolphin's main file view area.
 */

#include <QTest>
#include <QTemporaryDir>
#include <QStandardPaths>

#include "mojavestyleconfigdata.h"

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
    Mojave::StyleConfigData::self()->setDefaults();
}

void DolphinViewOpacityTest::cleanup()
{
    // Nothing to clean up
}

void DolphinViewOpacityTest::testDefaultValue()
{
    // The default value should be 100 (fully opaque)
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 100);
}

void DolphinViewOpacityTest::testSetAndGetValue()
{
    // Test setting various valid values
    Mojave::StyleConfigData::setDolphinViewOpacity(50);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 50);

    Mojave::StyleConfigData::setDolphinViewOpacity(0);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 0);

    Mojave::StyleConfigData::setDolphinViewOpacity(75);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 75);

    Mojave::StyleConfigData::setDolphinViewOpacity(100);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 100);
}

void DolphinViewOpacityTest::testBoundaryValues()
{
    // Test minimum value (0 = fully transparent)
    Mojave::StyleConfigData::setDolphinViewOpacity(0);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 0);

    // Test maximum value (100 = fully opaque)
    Mojave::StyleConfigData::setDolphinViewOpacity(100);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 100);

    // Test value at 1 (near minimum)
    Mojave::StyleConfigData::setDolphinViewOpacity(1);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 1);

    // Test value at 99 (near maximum)
    Mojave::StyleConfigData::setDolphinViewOpacity(99);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 99);
}

void DolphinViewOpacityTest::testPersistence()
{
    // Set a non-default value
    Mojave::StyleConfigData::setDolphinViewOpacity(42);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 42);

    // Save configuration
    Mojave::StyleConfigData::self()->save();

    // Reset to defaults
    Mojave::StyleConfigData::self()->setDefaults();
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 100);

    // Reload configuration
    Mojave::StyleConfigData::self()->load();
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 42);
}

void DolphinViewOpacityTest::testIndependentFromSidebarOpacity()
{
    // Set different values for view and sidebar opacity
    Mojave::StyleConfigData::setDolphinViewOpacity(30);
    Mojave::StyleConfigData::setDolphinSidebarOpacity(70);

    // Verify they are independent
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 30);
    QCOMPARE(Mojave::StyleConfigData::dolphinSidebarOpacity(), 70);

    // Change one, verify the other is unaffected
    Mojave::StyleConfigData::setDolphinViewOpacity(50);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 50);
    QCOMPARE(Mojave::StyleConfigData::dolphinSidebarOpacity(), 70);

    Mojave::StyleConfigData::setDolphinSidebarOpacity(25);
    QCOMPARE(Mojave::StyleConfigData::dolphinViewOpacity(), 50);
    QCOMPARE(Mojave::StyleConfigData::dolphinSidebarOpacity(), 25);
}

QTEST_MAIN(DolphinViewOpacityTest)
#include "dolphinviewopacity_test.moc"
