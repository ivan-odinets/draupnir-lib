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
#include <QtTest>

#include "draupnir/settings_registry/core/SettingsRegistryTemplate.h"

#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/mocks/SettingsBackendMockTemplate.h"
#include "draupnir-test/traits/settings/BoolSettingTraits.h"
#include "draupnir-test/traits/settings/ComplexValueSettingTrait.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/WidgetIndexSettingTraits.h"

using namespace Draupnir::Settings;

/*! @class SettingsRegistryTemplateTest tests/modules/settings_registry/unit/SettingsRegistryTemplateTest/SettingsRegistryTemplateTest.cpp
 *  @ingroup SettingsRegistryTests
 *  @brief Unit test for the @ref Draupnir::Settings::SettingsRegistryTemplate class.
 * @todo Question: Maybe this test_complex_value_serialization method can be tranfered somewhere? */

class SettingsRegistryTemplateTest final : public QObject
{
    Q_OBJECT
private:
///@name Tested types
///@{
    using MockSettingsBackend = SettingsBackendMockTemplate<
        DoubleSettingTrait,
        BoolSettingTrait,
        ComplexValueSettingTrait
    >;

    using SettingsRegistry = SettingsRegistryTemplate<
        DoubleSettingTrait,
        BoolSettingTrait,
        ComplexValueSettingTrait
    >;
    using RandomPopulatableBundle = SettingsBundleTemplate<
        DoubleSettingTrait
    >;
    using RandomUnpopulatableBundle = SettingsBundleTemplate<
        DoubleSettingTrait, WidgetIndexSettingTrait
    >;
///@}

///@name Required fields
///@{
    MockSettingsBackend* backend = nullptr;
    SettingsRegistry* registry = nullptr;
///@}

private slots:
    void init() { backend = new MockSettingsBackend; registry = new SettingsRegistry{backend}; }
    void cleanup() { delete registry; registry = nullptr; backend = nullptr; }

    void test_initial_state() {
        // Contains
        QCOMPARE(SettingsRegistry::template contains<DoubleSettingTrait>(), true);
        QCOMPARE(SettingsRegistry::template contains<WidgetIndexSettingTrait>(), false);

        // If bundle can be populated from SettingsRegistryTemplate
        QCOMPARE(RandomPopulatableBundle::template canBeFullyPopulatedFrom<SettingsRegistry>(), true);
        QCOMPARE(RandomUnpopulatableBundle::template canBeFullyPopulatedFrom<SettingsRegistry>(), false);

        // By default we should have the default values.
        QCOMPARE(registry->get<BoolSettingTrait>(), BoolSettingTrait::defaultValue());
        QCOMPARE(registry->get<DoubleSettingTrait>(), DoubleSettingTrait::defaultValue());

        QCOMPARE(registry->backend(), static_cast<Draupnir::Settings::AbstractSettingsBackend*>(backend));
        QVERIFY(registry->isValid());
    }

    void test_set_and_get() {
        TYPE_COMPARE(decltype(registry->get<DoubleSettingTrait>()), const double&);

        double testDouble = M_E;

        // Verify that we don't have the test values
        QVERIFY(registry->template get<DoubleSettingTrait>() != testDouble);
        QVERIFY(backend->value(DoubleSettingTrait::key()).toDouble() != testDouble);

        // Set something
        registry->template set<DoubleSettingTrait>(testDouble);

        // Check if SettingsRegistry::get method is returning what expected
        QCOMPARE(registry->template get<DoubleSettingTrait>(), testDouble);

        // Check if values were indeed written to the backend
        QCOMPARE(backend->value(DoubleSettingTrait::key()).toDouble(), testDouble);
    }

    void test_on_changed_with_lambda() {
        // Pre
        registry->set<DoubleSettingTrait>(0);
        ValueReceiverProbeTemplate<double> listener;
        QVERIFY(listener.lastValue() == 0);
        auto result = registry->template onChanged<DoubleSettingTrait>([&listener](double arg){ listener.set(arg); });
        TYPE_COMPARE(decltype(result), QMetaObject::Connection);

        // When
        registry->set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.lastValue(), 42);
        QTRY_COMPARE(listener.callCount(), 1u);
        listener.resetCallCount();

        // When
        registry->set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.callCount(), 0u);
        listener.resetCallCount();

        // When
        registry->set<DoubleSettingTrait>(84);
        // Than
        QTRY_COMPARE(listener.lastValue(), 84);
        QTRY_COMPARE(listener.callCount(), 1u);

        QObject::disconnect(result);
    }

    void test_on_changed_with_object() {
        // Pre
        registry->set<DoubleSettingTrait>(0);
        ValueReceiverProbeTemplate<double> listener;
        QVERIFY(listener.lastValue() == 0u);
        auto result = registry->template onChanged<DoubleSettingTrait>(&listener, &ValueReceiverProbeTemplate<double>::set);
        TYPE_COMPARE(decltype(result), QMetaObject::Connection);

        // When
        registry->set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.lastValue(), 42);
        QTRY_COMPARE(listener.callCount(), 1u);
        listener.resetCallCount();

        // When
        registry->set<DoubleSettingTrait>(42);
        // Than
        QTRY_COMPARE(listener.callCount(), 0u);
        listener.resetCallCount();

        // When
        registry->set<DoubleSettingTrait>(84);
        // Than
        QTRY_COMPARE(listener.lastValue(), 84);
        QTRY_COMPARE(listener.callCount(), 1u);
    }

    void test_bundle_functionality() {
        auto bundleByTrait = registry->template getSettingsBundleForTraits<DoubleSettingTrait, BoolSettingTrait>();

        // Check if bundle reports the same as registry
        QCOMPARE(bundleByTrait.template get<BoolSettingTrait>(),
                 registry->template get<BoolSettingTrait>());
        QCOMPARE(bundleByTrait.template get<DoubleSettingTrait>(),
                 registry->template get<DoubleSettingTrait>());

        // Check if by any magic within bundle / registry wrong value is present
        QString testString = "Hello SettingsRegistry!";
        QVERIFY(bundleByTrait.template get<BoolSettingTrait>() != testString);
        QVERIFY(registry->template get<BoolSettingTrait>() != testString);

        // write to bundle and check again
        bundleByTrait.template set<BoolSettingTrait>(false);
        QCOMPARE(bundleByTrait.get<BoolSettingTrait>(),false);
        QCOMPARE(registry->template get<BoolSettingTrait>(), false);

        // Check if by any magic within bundle / resgistry wrong value is present
        double testDouble = M_PI * M_E;
        QVERIFY(bundleByTrait.template get<DoubleSettingTrait>() != testDouble);
        QVERIFY(registry->template get<DoubleSettingTrait>() != testDouble);

        // write to registry and check again
        registry->template set<DoubleSettingTrait>(testDouble);
        QCOMPARE(bundleByTrait.template get<DoubleSettingTrait>(), testDouble);
        QCOMPARE(registry->template get<DoubleSettingTrait>(), testDouble);
    }

    void test_complex_value_serialization() {
        using ValueSerializer = Draupnir::Settings::ValueSerializerTemplate<ComplexValue>;
        QCOMPARE(registry->template get<ComplexValueSettingTrait>(), ComplexValueSettingTrait::defaultValue());

        // Try writing something, and check if it is written as expected
        const ComplexValue value{42,42};
        const QVariant valueVariant{ValueSerializer::toQVariant(value)};
        registry->template set<ComplexValueSettingTrait>(value);

        QCOMPARE(registry->template get<ComplexValueSettingTrait>(), value);
        QCOMPARE(backend->value(ComplexValueSettingTrait::key()), valueVariant);
    }
};

QTEST_MAIN(SettingsRegistryTemplateTest)

#include "SettingsRegistryTemplateTest.moc"
