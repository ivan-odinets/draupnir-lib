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

#include <QtTest>

#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"

#include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"
#include "draupnir-test/traits/settings/BoolSettingTraits.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"
#include "draupnir-test/traits/settings/WidgetIndexSettingTraits.h"
#include "draupnir-test/traits/settings/MultiKeySettingTrait.h"

using namespace Draupnir::Settings;

/*! @class SettingsBundleTemplateTest tests/modules/settings_registry/unit/SettingsBundleTemplateTest.cpp
 *  @ingroup QtSettingsRegistryTests */

class SettingsBundleTemplateTest final : public QObject
{
    Q_OBJECT

public:
///@name Tested types
///@{
    using EmptyBundle = Draupnir::Settings::SettingsBundleTemplate<>;
    using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<
        WidgetIndexSettingTrait,
        DoubleSettingTrait,
        BoolSettingTrait,
        MultiKeySettingTrait
    >;
    using RandomPopulatableBundle = Draupnir::Settings::SettingsBundleTemplate<
        WidgetIndexSettingTrait, DoubleSettingTrait
    >;
    using RandomUnpopulatableBundle = Draupnir::Settings::SettingsBundleTemplate<
        BoolSettingTrait, QStringSettingTrait
    >;
///@}

    using SettingsSource = Draupnir::Settings::SettingsTraitsConcatenator<
        SettingsBundle
    >::to<SettingsSourceMockTemplate>;

    static constexpr double testDouble = 4.2;
    static constexpr int testInteger = 42;

    SettingsSource settingsSource;
    SettingsBundle* settingsBundle = nullptr;

private slots:
    void init() { settingsBundle = new SettingsBundle{settingsSource.getSettingsBundle<SettingsBundle>()}; }
    void cleanup() { delete settingsBundle; settingsBundle = nullptr; settingsSource.reset(); }

    void test_constexpr_methods() {
        // Check SettingsBundleTemplate<> static things
        QCOMPARE(EmptyBundle::isEmpty(), true);
        QCOMPARE(EmptyBundle::contains<BoolSettingTrait>(), false);

        // Check SettingsBundleTemplate with some traits
        QCOMPARE(SettingsBundle::isEmpty(), false);

        QCOMPARE(SettingsBundle::contains<DoubleSettingTrait>(), true);
        QCOMPARE(SettingsBundle::contains<QStringSettingTrait>(), false);

        QCOMPARE(RandomPopulatableBundle::canBeFullyPopulatedFrom<SettingsBundle>(), true);
        QCOMPARE(RandomUnpopulatableBundle::canBeFullyPopulatedFrom<SettingsBundle>(), false);
    }

    void test_initialization_and_constexpt_methods() {
        // Test empty and unloaded bundle
        SettingsBundle nonLoadedBundle;
        QCOMPARE(nonLoadedBundle.backend(), nullptr);
        QCOMPARE(nonLoadedBundle.hasBackend(), false);
        QCOMPARE(nonLoadedBundle.isValid(), false);

        // Test loaded bundle
        QCOMPARE(settingsBundle->backend(), settingsSource.backend());
        QCOMPARE(settingsBundle->hasBackend(), true);
        QCOMPARE(settingsBundle->isValid(), true);
    }

    void test_set_and_get() {
        // In singlethread mode we are returning const Value&
        TYPE_COMPARE(decltype(settingsBundle->get<DoubleSettingTrait>()), const double&);
        TYPE_COMPARE(decltype(settingsBundle->get<BoolSettingTrait>()), const bool&);

        // Verify that we don't have the test values
        QVERIFY(settingsBundle->template get<WidgetIndexSettingTrait>() != testInteger);
        QVERIFY(settingsBundle->template get<DoubleSettingTrait>() != testDouble);
        QVERIFY(settingsSource.backend()->value(WidgetIndexSettingTrait::settingKeyView().data()) != testInteger);
        QVERIFY(settingsSource.backend()->value(DoubleSettingTrait::settingKeyView().data()) != testDouble);

        // Set something
        settingsBundle->template set<WidgetIndexSettingTrait>(testInteger);
        settingsBundle->template set<DoubleSettingTrait>(testDouble);
        // Check if SettingsRegistry::get method is returning what expected
        QCOMPARE(settingsBundle->template get<WidgetIndexSettingTrait>(), testInteger);
        QCOMPARE(settingsBundle->template get<DoubleSettingTrait>(), testDouble);

        // Check if values were indeed written to the backend
        QCOMPARE(settingsSource.backend()->value(WidgetIndexSettingTrait::settingKeyView().data()).toInt(), testInteger);
        QCOMPARE(settingsSource.backend()->value(DoubleSettingTrait::settingKeyView().data()).toDouble(), testDouble);
    }

    void test_subbundle_functionality() {
        RandomPopulatableBundle subBundle = settingsBundle->getSettingsBundle<RandomPopulatableBundle>();

        // Verify that we don't have the test values
        QVERIFY(subBundle.template get<WidgetIndexSettingTrait>() != testInteger);
        QVERIFY(subBundle.template get<DoubleSettingTrait>() != testDouble);
        QVERIFY(settingsSource.backend()->value(WidgetIndexSettingTrait::settingKeyView().data()) != testInteger);
        QVERIFY(settingsSource.backend()->value(DoubleSettingTrait::settingKeyView().data()) != testDouble);

        // Write to subbundle
        subBundle.template set<WidgetIndexSettingTrait>(testInteger);
        subBundle.template set<DoubleSettingTrait>(testDouble);
        // Check if SettingsRegistry::get method is returning what expected
        QCOMPARE(subBundle.template get<WidgetIndexSettingTrait>(), testInteger);
        QCOMPARE(subBundle.template get<DoubleSettingTrait>(), testDouble);

        // Check if values were indeed written to the backend
        QCOMPARE(settingsSource.backend()->value(WidgetIndexSettingTrait::settingKeyView().data()).toInt(), testInteger);
        QCOMPARE(settingsSource.backend()->value(DoubleSettingTrait::settingKeyView().data()).toDouble(), testDouble);

        [[maybe_unused]] auto otherSubBundle = settingsBundle->getSettingsBundle<WidgetIndexSettingTrait, DoubleSettingTrait>();
        TYPE_COMPARE(RandomPopulatableBundle, decltype(otherSubBundle));
    }

    void test_on_changed_with_lambda() {
        // Pre
        settingsBundle->set<DoubleSettingTrait>(0);
        ValueReceiverProbeTemplate<double> listener;
        QVERIFY(listener.lastValue() == 0);
        auto result = settingsBundle->template onChanged<DoubleSettingTrait>([&listener](double arg){ listener.set(arg); });
        TYPE_COMPARE(decltype(result), QMetaObject::Connection);

        // When
        settingsBundle->set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.lastValue(), 42);
        QTRY_COMPARE(listener.callCount(), 1u);
        listener.resetCallCount();

        // When
        settingsBundle->set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.callCount(), 0u);
        listener.resetCallCount();

        // When
        settingsBundle->set<DoubleSettingTrait>(84);
        // Than
        QTRY_COMPARE(listener.lastValue(), 84);
        QTRY_COMPARE(listener.callCount(), 1u);

        QObject::disconnect(result);
    }

    void test_on_changed_with_object() {
        // Pre
        settingsBundle->set<DoubleSettingTrait>(0);
        ValueReceiverProbeTemplate<double> listener;
        QVERIFY(listener.lastValue() == 0u);
        auto result = settingsBundle->template onChanged<DoubleSettingTrait>(&listener, &ValueReceiverProbeTemplate<double>::set);
        TYPE_COMPARE(decltype(result), QMetaObject::Connection);

        // When
        settingsBundle->set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.lastValue(), 42);
        QTRY_COMPARE(listener.callCount(), 1u);
        listener.resetCallCount();

        // When
        settingsBundle->set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.callCount(), 0u);
        listener.resetCallCount();

        // When
        settingsBundle->set<DoubleSettingTrait>(84);
        // Than
        QTRY_COMPARE(listener.lastValue(), 84);
        QTRY_COMPARE(listener.callCount(), 1u);
    }
};

QTEST_MAIN(SettingsBundleTemplateTest)

#include "SettingsBundleTemplateTest.moc"
