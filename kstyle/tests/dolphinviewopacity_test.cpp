/*
 * Unit tests for DolphinViewOpacity configuration
 *
 * Tests the new DolphinViewOpacity setting that controls
 * transparency of Dolphin's main file view area.
 */

#include <QTest>
#include <QTemporaryDir>
#include <QStandardPaths>

#include "aerostyleconfigdata.h"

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
    Aero::StyleConfigData::self()->setDefaults();
}

void DolphinViewOpacityTest::cleanup()
{
    // Nothing to clean up
}

void DolphinViewOpacityTest::testDefaultValue()
{
    // The default value should be 100 (fully opaque)
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 100);
}

void DolphinViewOpacityTest::testSetAndGetValue()
{
    // Test setting various valid values
    Aero::StyleConfigData::setDolphinViewOpacity(50);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 50);

    Aero::StyleConfigData::setDolphinViewOpacity(0);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 0);

    Aero::StyleConfigData::setDolphinViewOpacity(75);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 75);

    Aero::StyleConfigData::setDolphinViewOpacity(100);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 100);
}

void DolphinViewOpacityTest::testBoundaryValues()
{
    // Test minimum value (0 = fully transparent)
    Aero::StyleConfigData::setDolphinViewOpacity(0);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 0);

    // Test maximum value (100 = fully opaque)
    Aero::StyleConfigData::setDolphinViewOpacity(100);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 100);

    // Test value at 1 (near minimum)
    Aero::StyleConfigData::setDolphinViewOpacity(1);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 1);

    // Test value at 99 (near maximum)
    Aero::StyleConfigData::setDolphinViewOpacity(99);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 99);
}

void DolphinViewOpacityTest::testPersistence()
{
    // Set a non-default value
    Aero::StyleConfigData::setDolphinViewOpacity(42);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 42);

    // Save configuration
    Aero::StyleConfigData::self()->save();

    // Reset to defaults
    Aero::StyleConfigData::self()->setDefaults();
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 100);

    // Reload configuration
    Aero::StyleConfigData::self()->load();
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 42);
}

void DolphinViewOpacityTest::testIndependentFromSidebarOpacity()
{
    // Set different values for view and sidebar opacity
    Aero::StyleConfigData::setDolphinViewOpacity(30);
    Aero::StyleConfigData::setDolphinSidebarOpacity(70);

    // Verify they are independent
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 30);
    QCOMPARE(Aero::StyleConfigData::dolphinSidebarOpacity(), 70);

    // Change one, verify the other is unaffected
    Aero::StyleConfigData::setDolphinViewOpacity(50);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 50);
    QCOMPARE(Aero::StyleConfigData::dolphinSidebarOpacity(), 70);

    Aero::StyleConfigData::setDolphinSidebarOpacity(25);
    QCOMPARE(Aero::StyleConfigData::dolphinViewOpacity(), 50);
    QCOMPARE(Aero::StyleConfigData::dolphinSidebarOpacity(), 25);
}

QTEST_MAIN(DolphinViewOpacityTest)
#include "dolphinviewopacity_test.moc"
