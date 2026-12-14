/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#include <QCoreApplication>

#include "draupnir/qt_settings_registry/core/SettingsRegistryTemplate.h"

#include <QtTest>

#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/traits/settings/BoolSettingTraits.h"
#include "draupnir-test/traits/settings/ComplexValueSettingTrait.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/PointSettingTraits.h"

using namespace Draupnir::Settings;

/*! @class SettingsRegistryTemplateIT tests/modules/qt_settings_registry/integration/SettingsRegistryTemplateIT/SettingsRegistryTemplateIT.cpp
 *  @ingroup QtSettingsRegistryTests */

class SettingsRegistryTemplateIT final : public QObject
{
    Q_OBJECT
private:
    using SettingsRegistry = SettingsRegistryTemplate<
        DoubleSettingTrait,
        RestrictedDoubleSettingTrait,
        RoundedQPointFSettingTrait,
        BoolSettingTrait,
        ComplexValueSettingTrait
    >;

    QTemporaryDir tempDir;
    QString qSettingsFilePath;

    template<SingleKeySettingTraitConcept Trait>
    static QString settingKey() {
        const auto view = Trait::settingKeyView();
        return QString::fromUtf8(view.data(), view.size());
    }

    template<SingleKeySettingTraitConcept Trait>
    static void writeValue(QSettings* settings, const typename Trait::Value& value) {
        settings->setValue(settingKey<Trait>(), ValueSerializerTemplate<typename Trait::Value>::toVariant(value));
    }

    template<SingleKeySettingTraitConcept Trait>
    static std::expected<typename Trait::Value, QString> readValue(QSettings* settings) {
        const auto maybeResult = ValueSerializerTemplate<typename Trait::Value>::fromVariant(settings->value(settingKey<Trait>()));
        if (!maybeResult.has_value())
            qWarning() << "Reading "<<settingKey<Trait>()<<" failed. Error: "<<maybeResult.error();
        return maybeResult;
    }

private slots:
    void initTestCase() {
        QVERIFY(tempDir.isValid());
        QCoreApplication::setOrganizationName("SettingsRegistryTemplateIT");
        AppSettings::setPath(AppSettings::Format::IniFormat, AppSettings::Scope::UserScope, tempDir.path());
        AppSettings::setPath(AppSettings::Format::IniFormat, AppSettings::Scope::SystemScope, tempDir.filePath("system"));
        AppSettings::setDefaultFormat(AppSettings::Format::IniFormat);
        qSettingsFilePath = QSettings().fileName();
    }

    void cleanup() {
        const QDir dir(tempDir.path());
        const auto entries = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
        for (const auto& entry : entries) {
            if (entry.isDir() && !entry.isSymLink())
                QVERIFY(QDir(entry.absoluteFilePath()).removeRecursively());
            else
                QVERIFY(QFile::remove(entry.absoluteFilePath()));
        }
    }

    void test_loads_default_settings_when_nothing_present() {
        // Given
        QVERIFY(!QFile::exists(qSettingsFilePath));
        // When
        SettingsRegistry registry;
        // Then
        QCOMPARE(registry.get<DoubleSettingTrait>(),           DoubleSettingTrait::defaultValue());
        QCOMPARE(registry.get<RestrictedDoubleSettingTrait>(), RestrictedDoubleSettingTrait::defaultValue());
        QCOMPARE(registry.get<BoolSettingTrait>(),             BoolSettingTrait::defaultValue());
        QCOMPARE(registry.get<ComplexValueSettingTrait>(),     ComplexValueSettingTrait::defaultValue());
        QCOMPARE(registry.get<RoundedQPointFSettingTrait>(),   RoundedQPointFSettingTrait::defaultValue());
    }

    void test_loads_existing_settings_correctly() {
        constexpr double doubleNewValue = M_PI*M_PI;
        constexpr QPointF roundedPointValue(QPointF(8.4,4.2));
        const ComplexValue newComplexValue(42,42);
        QVERIFY(DoubleSettingTrait::defaultValue() != doubleNewValue);
        QVERIFY(RoundedQPointFSettingTrait::defaultValue() != roundedPointValue);
        QVERIFY(ComplexValueSettingTrait::defaultValue() != newComplexValue);
        // Given
        {
            QSettings settings;
            settings.setValue(settingKey<BoolSettingTrait>(),              "I AM RANDOM STUFF");
            settings.setValue(settingKey<DoubleSettingTrait>(),            doubleNewValue);
            settings.setValue(settingKey<RestrictedDoubleSettingTrait>(),  "100.23456789");
            settings.setValue(settingKey<RoundedQPointFSettingTrait>(),    "8.399:4.210919");
            settings.setValue(settingKey<ComplexValueSettingTrait>(),      "42,42");
        }

        // When
        QTest::ignoreMessage(QtWarningMsg,
            "Failed to parse stored value for setting 'RandomKey'. The default (true) will be used. Reason: Unexpected value of type 'QString' (value: 'I AM RANDOM STUFF'). Expected: 'true' or 'false'.");
        QTest::ignoreMessage(QtWarningMsg,
            "Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (8.399:4.210919) to 2 significant digits (8.4:4.2).");
        QTest::ignoreMessage(QtWarningMsg,
            "Rounded stored value for setting 'randomRestrictedDouble' of type 'double' (100.23456789) to 4 significant digits (100.2).");
        QTest::ignoreMessage(QtWarningMsg,
            "Value stored for setting 'randomRestrictedDouble' (100.2) is above maximum allowed value (100). The default value (3.142) will be used.");
        SettingsRegistry registry;
        // Than
        QCOMPARE(registry.get<BoolSettingTrait>(),             BoolSettingTrait::defaultValue());
        QCOMPARE(registry.get<DoubleSettingTrait>(),           doubleNewValue);
        QCOMPARE(registry.get<RestrictedDoubleSettingTrait>(), RestrictedDoubleSettingTrait::defaultValue());
        QCOMPARE(registry.get<RoundedQPointFSettingTrait>(),   roundedPointValue);
        QCOMPARE(registry.get<ComplexValueSettingTrait>(),     newComplexValue);
    }

    void test_loads_partially_existing_settings() {
        constexpr double newValue = 42.125;
        static_assert(DoubleSettingTrait::defaultValue() != newValue);
        // Given
        {
            QSettings settings;
            writeValue<DoubleSettingTrait>(&settings, newValue);
            writeValue<RoundedQPointFSettingTrait>(&settings, QPointF(1.2,3.4));
            QVERIFY(!settings.contains(settingKey<BoolSettingTrait>()));
            QVERIFY(!settings.contains(settingKey<RestrictedDoubleSettingTrait>()));
            QVERIFY(!settings.contains(settingKey<ComplexValueSettingTrait>()));
            settings.sync();
            QCOMPARE(settings.status(), QSettings::NoError);
        }
        // When
        SettingsRegistry registry;
        // Then
        QCOMPARE(registry.get<DoubleSettingTrait>(),            newValue);
        QCOMPARE(registry.get<BoolSettingTrait>(),              BoolSettingTrait::defaultValue());
        QCOMPARE(registry.get<RestrictedDoubleSettingTrait>(),  RestrictedDoubleSettingTrait::defaultValue());
        QCOMPARE(registry.get<ComplexValueSettingTrait>(),      ComplexValueSettingTrait::defaultValue());
        QCOMPARE(registry.get<RoundedQPointFSettingTrait>(),    QPointF(1.2,3.4));
    }

    void test_set_and_writing_correct_values_to_backend() {
        constexpr double newDoubleValue = 42.125;
        const ComplexValue newComplexValue(42,-100);
        {
            // Given
            SettingsRegistry registry;
            QVERIFY(registry.get<DoubleSettingTrait>() != newDoubleValue);
            QVERIFY(registry.get<ComplexValueSettingTrait>() != newComplexValue);

            // When
            registry.set<DoubleSettingTrait>(2*newDoubleValue);
            registry.set<DoubleSettingTrait>(newDoubleValue);
            registry.set<ComplexValueSettingTrait>(newComplexValue);

            // Then
            QCOMPARE(registry.get<DoubleSettingTrait>(), newDoubleValue);
            QVERIFY(registry.get<ComplexValueSettingTrait>() == newComplexValue);
        }

        // Then: persistent storage (bypassing the QSettings cache)
        const QString copiedFilePath = tempDir.filePath("copiedSettings.ini");
        QVERIFY(QFile::exists(qSettingsFilePath));
        QVERIFY(QFile::copy(qSettingsFilePath, copiedFilePath));

        QSettings settings(copiedFilePath, QSettings::IniFormat);

        QVERIFY(settings.contains(settingKey<DoubleSettingTrait>()));
        const auto maybeDouble = readValue<DoubleSettingTrait>(&settings);
        QVERIFY(maybeDouble.has_value());
        QCOMPARE(maybeDouble.value(), newDoubleValue);

        QVERIFY(settings.contains(settingKey<ComplexValueSettingTrait>()));
        const auto maybeComplex = readValue<ComplexValueSettingTrait>(&settings);
        QVERIFY(maybeComplex.has_value());
        QVERIFY(maybeComplex.value() == newComplexValue);

        QVERIFY(settings.contains(settingKey<BoolSettingTrait>()));
        const auto maybeBool = readValue<BoolSettingTrait>(&settings);
        QVERIFY(maybeBool.has_value());
        QCOMPARE(maybeBool.value(), BoolSettingTrait::defaultValue());

        QVERIFY(settings.contains(settingKey<RestrictedDoubleSettingTrait>()));
        const auto maybeRestrictedDouble = readValue<RestrictedDoubleSettingTrait>(&settings);
        QVERIFY(maybeRestrictedDouble.has_value());
        QCOMPARE(maybeRestrictedDouble.value(), RestrictedDoubleSettingTrait::defaultValue());

        QVERIFY(settings.contains(settingKey<RoundedQPointFSettingTrait>()));
        const auto maybeRoundedPoint = readValue<RoundedQPointFSettingTrait>(&settings);
        QVERIFY(maybeRoundedPoint.has_value());
        QCOMPARE(maybeRoundedPoint.value(), RoundedQPointFSettingTrait::defaultValue());
    }

    void test_set_rounded_values_persistence() {
        constexpr double doubleValue = 1.23456789;
        constexpr double roundedDoubleValue = 1.235;
        constexpr QPointF pointValue(8.399, 4.210919);
        constexpr QPointF roundedPointValue(8.4, 4.2);
        {
            // Given
            SettingsRegistry registry;
            // When
            registry.set<RestrictedDoubleSettingTrait>(doubleValue);
            registry.set<RoundedQPointFSettingTrait>(pointValue);
            // Then: runtime values are not rounded
            QCOMPARE(registry.get<RestrictedDoubleSettingTrait>(), doubleValue);
            QCOMPARE(registry.get<RoundedQPointFSettingTrait>(), pointValue);
        }

        // Then: persisted values are rounded
        const QString copiedFilePath = tempDir.filePath("copiedSettings.ini");
        QVERIFY(QFile::copy(qSettingsFilePath, copiedFilePath));

        QSettings settings(copiedFilePath, QSettings::IniFormat);
        QVERIFY(settings.contains(settingKey<RestrictedDoubleSettingTrait>()));

        const auto maybeDouble = readValue<RestrictedDoubleSettingTrait>(&settings);
        QVERIFY(maybeDouble.has_value());
        QCOMPARE(maybeDouble.value(), roundedDoubleValue);

        QVERIFY(settings.contains(settingKey<RoundedQPointFSettingTrait>()));
        const auto maybePoint = readValue<RoundedQPointFSettingTrait>(&settings);
        QVERIFY(maybePoint.has_value());
        QCOMPARE(maybePoint.value(), roundedPointValue);
    }

    void test_preserve_config() {
        constexpr double persistedValue = 42.125;
        constexpr double runtimeValue = 100.25;
        {
            // Given
            SettingsRegistry registry;
            registry.set<DoubleSettingTrait>(persistedValue);
            // When
            registry.setPersistenceEnabled(false);
            registry.set<DoubleSettingTrait>(runtimeValue);
            // Then
            QVERIFY(!registry.persistenceEnabled());
            QCOMPARE(registry.get<DoubleSettingTrait>(), runtimeValue);
        }

        // Then
        SettingsRegistry registry;
        QCOMPARE(registry.get<DoubleSettingTrait>(), persistedValue);
    }

    void test_on_changed_with_lambda() {
        SettingsRegistry registry;
        // Pre
        registry.set<DoubleSettingTrait>(0);
        ValueReceiverProbeTemplate<double> listener;
        QVERIFY(listener.lastValue() == 0);
        auto result = registry.template onChanged<DoubleSettingTrait>([&listener](double arg){ listener.set(arg); });
        TYPE_COMPARE(decltype(result), QMetaObject::Connection);

        // When
        registry.set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.lastValue(), 42);
        QTRY_COMPARE(listener.callCount(), 1u);
        listener.resetCallCount();

        // When
        registry.set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.callCount(), 0u);
        listener.resetCallCount();

        // When
        registry.set<DoubleSettingTrait>(84);
        // Than
        QTRY_COMPARE(listener.lastValue(), 84);
        QTRY_COMPARE(listener.callCount(), 1u);

        QObject::disconnect(result);
    }

    void test_on_changed_with_object() {
        SettingsRegistry registry;
        // Pre
        registry.set<DoubleSettingTrait>(0);
        ValueReceiverProbeTemplate<double> listener;
        QVERIFY(listener.lastValue() == 0u);
        auto result = registry.template onChanged<DoubleSettingTrait>(&listener, &ValueReceiverProbeTemplate<double>::set);
        TYPE_COMPARE(decltype(result), QMetaObject::Connection);

        // When
        registry.set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.lastValue(), 42);
        QTRY_COMPARE(listener.callCount(), 1u);
        listener.resetCallCount();

        // When
        registry.set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.callCount(), 0u);
        listener.resetCallCount();

        // When
        registry.set<DoubleSettingTrait>(84);
        // Than
        QTRY_COMPARE(listener.lastValue(), 84);
        QTRY_COMPARE(listener.callCount(), 1u);
    }
};

QTEST_MAIN(SettingsRegistryTemplateIT)

#include "SettingsRegistryTemplateIT.moc"
