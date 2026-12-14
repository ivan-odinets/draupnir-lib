/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2026 Ivan Odinets <i_odinets@protonmail.com>
 *
 * This file is part of draupnir-lib
 *
 * draupnir-lib is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 3 of the License, or (at your option) any later version.
 *
 * draupnir-lib is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with draupnir-lib; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 *
 */

#include <QtTest>

#include "draupnir/qt_settings_registry/core/AppSettings.h"
#include "draupnir/qt_settings_registry/serialization/values/BoolSerializer.h" // IWYU pragma: keep
#include "draupnir/qt_settings_registry/serialization/values/FloatingPointSerializerTemplate.h" // IWYU pragma: keep
#include "draupnir/qt_settings_registry/serialization/values/IntegerSerializerTemplate.h" // IWYU pragma: keep
#include "draupnir/qt_settings_registry/serialization/SettingTraitSerializerTemplate.h" // IWYU pragma: keep

#include "draupnir-test/helpers/QDebugHelpers.h" // IWYU pragma: keep

using namespace Draupnir::Settings;

/*! @class AppSettingsIT tests/modules/qt_settings_registry/integration/AppSettingsIT.cpp
 *  @ingroup QtSettingsRegistryTests */

class AppSettingsIT final : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir tempDir;
    QString qSettingsFilePath;

    template<class Value>
    void verifyPersistenceRoundTrip(const Value& expected) {
        const QString key("persistenceTest");
        const QString readPath = tempDir.filePath(QString::fromLatin1(QTest::currentDataTag()) + ".ini");

        // Given
        { AppSettings settings{ qSettingsFilePath, AppSettings::Format::IniFormat };
          settings.setValue(key, ValueSerializerTemplate<Value>::toVariant(expected)); }
        // Bypass the internal QSettings cache
        QVERIFY(QFile::copy(qSettingsFilePath, readPath));

        // When
        AppSettings settings{readPath, AppSettings::Format::IniFormat};

        QVERIFY(settings.contains(key));
        const auto actual = ValueSerializerTemplate<Value>::fromVariant(settings.value(key));

        const QVariant serialized = ValueSerializerTemplate<Value>::toVariant(expected);
        const auto deserialized = ValueSerializerTemplate<Value>::fromVariant(serialized);
        const std::expected<Value, QString> expectedResult(expected);

        if (deserialized != expectedResult)
            qWarning() << "Direct serializer round-trip failed:" << serialized << deserialized;

        QCOMPARE(deserialized, expectedResult);

        // Then
        if (actual != expected)
            qWarning() << "actual = " << actual << "; expected = "<<expected;
        QCOMPARE(actual, expected);
    }

private slots:
    void initTestCase() {
        QVERIFY(tempDir.isValid());
        QCoreApplication::setOrganizationName("DraupnirTests");
        QCoreApplication::setApplicationName("AppSettingsIT");
        AppSettings::setDefaultFormat(AppSettings::Format::IniFormat);
        AppSettings::setPath(AppSettings::Format::IniFormat, AppSettings::Scope::UserScope, tempDir.filePath("user"));
        AppSettings::setPath(AppSettings::Format::IniFormat, AppSettings::Scope::SystemScope, tempDir.filePath("system"));
        qSettingsFilePath = QSettings{}.fileName();
    }

    void cleanup() {
        if (QFile::exists(qSettingsFilePath))
            QVERIFY(QFile::remove(qSettingsFilePath));
    }

    void test_default_value() {
        // Given
        AppSettings settings;
        const QString key("missingKey");
        const QVariant defaultValue(42);
        // When
        QVERIFY(!settings.contains(key));
        // Then
        QCOMPARE(settings.value(key), QVariant{});
        QCOMPARE(settings.value(key, defaultValue), defaultValue);
        QVERIFY(!settings.contains(key));
        // When
        settings.setValue(key, 100);
        // Then
        QCOMPARE(settings.value(key, defaultValue).toInt(), 100);
    }

    void test_overwriting_value() {
        // Given
        const QString key("overwriteTest");
        {
            AppSettings settings;
            settings.setValue(key, 42);
            QCOMPARE(settings.value(key).toInt(), 42);
            settings.setValue(key, 100);
            QCOMPARE(settings.value(key).toInt(), 100);
            QVERIFY(settings.contains(key));
        }
        const QString readPath = tempDir.filePath("overwrite.ini");
        QVERIFY(QFile::copy(qSettingsFilePath, readPath));
        // When
        AppSettings settings{readPath, AppSettings::Format::IniFormat};
        // Then
        QCOMPARE(settings.value(key).toInt(), 100);
    }

    void test_preserve_config_existing_key() {
        // Given
        AppSettings settings;
        const QString key{"preserveExisting"};
        QVERIFY(settings.writesEnabled());
        settings.setValue(key, 42);

        // When
        settings.setWritesEnabled(false);
        QVERIFY(!settings.writesEnabled());
        settings.setValue(key, 100);
        // Then
        QVERIFY(settings.contains(key));
        QCOMPARE(settings.value(key).toInt(), 42);
    }

    void test_preserve_config_missing_key() {
        // Given
        AppSettings settings;
        const QString key{"preserveMissing"};
        QVERIFY(!settings.contains(key));
        // When
        settings.setWritesEnabled(false);
        settings.setValue(key, 42);
        // Then
        QVERIFY(!settings.contains(key));
        QCOMPARE(settings.value(key), QVariant{});
    }

    void test_disabling_preserve_config() {
        // Given
        AppSettings settings;
        const QString key{"preserveToggle"};
        settings.setValue(key, 42);
        // When
        settings.setWritesEnabled(false);
        settings.setValue(key, 100);
        QCOMPARE(settings.value(key).toInt(), 42);
        // When
        settings.setWritesEnabled(true);
        QVERIFY(settings.writesEnabled());
        QCOMPARE(settings.value(key).toInt(), 42);
        settings.setValue(key, 100);
        // Then
        QCOMPARE(settings.value(key).toInt(), 100);
        // When
    }

    void test_preserve_config_persistence() {
        // Given
        const QString key{"preservePersistence"};
        {
            AppSettings settings;
            settings.setValue(key, 42);
            settings.setWritesEnabled(false);
            settings.setValue(key, 100);
        }
        const QString readPath = tempDir.filePath("preserve.ini");
        QVERIFY(QFile::copy(qSettingsFilePath, readPath));
        AppSettings settings{readPath, AppSettings::Format::IniFormat};
        QVERIFY(settings.writesEnabled());
        // Then
        QVERIFY(settings.contains(key));
        QCOMPARE(settings.value(key).toInt(), 42);
    }

    void test_contains() {
        // Given
        const QString key("containsTest");
        const QVariant expected(42);
        {
            QSettings persistedSettings{qSettingsFilePath, QSettings::IniFormat};
            QVERIFY(!persistedSettings.contains(key));
        }
        AppSettings settings;
        // Then
        QVERIFY(!settings.contains(key));
        QVERIFY(!settings.value(key).isValid());
        // When
        settings.setValue(key, expected);
        // Then
        QVERIFY(settings.contains(key));
        QCOMPARE(settings.value(key), expected);
    }

    void test_value() {
        // Given
        const QString key("valueTest");
        const QVariant expected(42);
        {
            QSettings persistedSettings{qSettingsFilePath, QSettings::IniFormat};
            QVERIFY(!persistedSettings.contains(key));
            persistedSettings.setValue(key, expected);
            persistedSettings.sync();
            QCOMPARE(persistedSettings.status(), QSettings::NoError);
        }
        AppSettings settings;
        // When
        // Then
        QVERIFY(settings.contains(key));
        QCOMPARE(settings.value(key).toInt(), expected.toInt());
    }

    void test_set_value() {
        // Given
        const QString key("setValueTest");
        const QVariant expected(42);
        // When
        {
            AppSettings settings;
            settings.setValue(key, expected);
        }
        const QString readPath = tempDir.filePath("setValue.ini");
        QVERIFY(QFile::copy(qSettingsFilePath, readPath));
        // Then
        QSettings persistedSettings{readPath, QSettings::IniFormat};
        QCOMPARE(persistedSettings.status(), QSettings::NoError);
        QVERIFY(persistedSettings.contains(key));
        QCOMPARE(persistedSettings.value(key).toInt(), expected.toInt());
    }

    void test_persistence_roundtrip_data() {
        QTest::addColumn<QVariant>("expected");

        // Boolean values
        QTest::addRow("bool_true")  << QVariant(true);
        QTest::addRow("bool_false") << QVariant(false);

        // Signed integer values
        QTest::addRow("int_positive") << QVariant(42);
        QTest::addRow("int_negative") << QVariant(-42);
        QTest::addRow("int_zero")     << QVariant(0);
        QTest::addRow("int_min")      << QVariant(std::numeric_limits<int>::lowest());
        QTest::addRow("int_max")      << QVariant(std::numeric_limits<int>::max());

        // Unsigned integer values
        QTest::addRow("uint_positive") << QVariant(42u);
        QTest::addRow("uint_zero")     << QVariant(0u);
        QTest::addRow("uint_max")      << QVariant(std::numeric_limits<unsigned int>::max());

        // Signed 64-bit integer values
        QTest::addRow("int64_positive") << QVariant::fromValue<qint64>(123456789012345LL);
        QTest::addRow("int64_negative") << QVariant::fromValue<qint64>(-123456789012345LL);
        QTest::addRow("int64_min")      << QVariant::fromValue(std::numeric_limits<qint64>::lowest());
        QTest::addRow("int64_max")      << QVariant::fromValue(std::numeric_limits<qint64>::max());

        // Unsigned 64-bit integer values
        QTest::addRow("uint64_positive") << QVariant::fromValue<quint64>(123456789012345ULL);
        QTest::addRow("uint64_max")      << QVariant::fromValue(std::numeric_limits<quint64>::max());

        // Single-precision floating-point values
        QTest::addRow("float_positive") << QVariant::fromValue(3.125f);
        QTest::addRow("float_negative") << QVariant::fromValue(-3.125f);
        QTest::addRow("float_zero")     << QVariant::fromValue(0.0f);
        QTest::addRow("float_min")      << QVariant::fromValue(std::numeric_limits<float>::min());
        QTest::addRow("float_max")      << QVariant::fromValue(std::numeric_limits<float>::max());
        QTest::addRow("float_lowest")   << QVariant::fromValue(std::numeric_limits<float>::lowest());

        // Double-precision floating-point values
        QTest::addRow("double_positive") << QVariant(3.125);
        QTest::addRow("double_negative") << QVariant(-3.125);
        QTest::addRow("double_zero")     << QVariant(0.0);
        QTest::addRow("double_small")    << QVariant(1.23456789012345e-100);
        QTest::addRow("double_large")    << QVariant(1.23456789012345e+100);
        QTest::addRow("double_min")      << QVariant(std::numeric_limits<double>::min());
        QTest::addRow("double_max")      << QVariant(std::numeric_limits<double>::max());
        QTest::addRow("double_lowest")   << QVariant(std::numeric_limits<double>::lowest());
    }

    void test_persistence_roundtrip() {
        QFETCH(QVariant, expected);

        switch (expected.userType()) {
        case QMetaType::Bool:
            return verifyPersistenceRoundTrip(expected.value<bool>());
        case QMetaType::Int:
            return verifyPersistenceRoundTrip(expected.value<int>());
        case QMetaType::UInt:
            return verifyPersistenceRoundTrip(expected.value<unsigned int>());
        case QMetaType::LongLong:
            return verifyPersistenceRoundTrip(expected.value<qint64>());
        case QMetaType::ULongLong:
            return verifyPersistenceRoundTrip(expected.value<quint64>());
        case QMetaType::Float:
            return verifyPersistenceRoundTrip(expected.value<float>());
        case QMetaType::Double:
            return verifyPersistenceRoundTrip(expected.value<double>());
        default:
            QFAIL("Unsupported test value type.");
        }
    }
};

QTEST_MAIN(AppSettingsIT)

#include "AppSettingsIT.moc"
