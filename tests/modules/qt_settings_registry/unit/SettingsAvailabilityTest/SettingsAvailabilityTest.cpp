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


#include "draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h"
#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"

#include <QtTest>

#include "draupnir-test/traits/settings/BoolSettingTraits.h"
#include "draupnir-test/traits/settings/IntegerSettingTraits.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"

using namespace Draupnir::Settings;
using namespace Draupnir::Settings::Availability;

namespace ValidTypes
{

struct WithoutAnySettings
{
    using Blah = SettingsBundleTemplate<>;
    using BlahTrait = DoubleSettingTrait;
};

struct WithSettingsBundle
{
    using SettingsBundle = SettingsBundleTemplate<BoolSettingTrait, DoubleSettingTrait, QStringSettingTrait>;

    template<class SettingsSource>
    void loadSettings(SettingsSource* source) requires(
        SettingsBundle::canBeFullyPopulatedFrom<SettingsSource>()
    ) {
        m_bundle = source->template getSettingsBundle<SettingsBundle>();
    }

    SettingsBundle m_bundle;
};

struct WithEmptySettingsBundle
{
    using SettingsBundle = SettingsBundleTemplate<>;
};

struct WithSettingTrait
{
    using SettingTrait = IntSettingTrait;

    template<class SettingsSource>
    void loadSettings(SettingsSource* source) requires(
        SettingsBundleTemplate<SettingTrait>::canBeFullyPopulatedFrom<SettingsSource>()
    ) {
        m_bundle = source->template getSettingsBundle<SettingsBundleTemplate<SettingTrait>>();
    }

    SettingsBundleTemplate<SettingTrait> m_bundle;
};

};

namespace InvalidTypes
{

struct NoLoadSettings
{
    using SettingsBundle = SettingsBundleTemplate<BoolSettingTrait, DoubleSettingTrait, QStringSettingTrait>;
};

struct BothBundleAndTrait
{
    using SettingsBundle = SettingsBundleTemplate<DoubleSettingTrait>;
    using SettingTrait = DoubleSettingTrait;
};

struct NonTrait
{
    using SettingTrait = void;
};

struct NonBundle
{
    using SettingsBundle = void;
};

};

/*! @class SettingsAvailabilityTest tests/modules/settings_registry/unit/SettingsAvailabilityTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit test for testing entities from the @ref Draupnir::Settings::Availability namespace.
 * @todo Tests: Extend this test. */

class SettingsAvailabilityTest final : public QObject
{
    Q_OBJECT
private:
    using SettingsConcatenated = Draupnir::Settings::SettingsTraitsConcatenator<
        ValidTypes::WithSettingsBundle,
        ValidTypes::WithSettingTrait,
        StdStringSettingTrait, RestrictedDoubleSettingTrait
    >;

    using SettingsBundleSource = SettingsConcatenated::toSettingsBundle;
    using SettingsRegistrySource = SettingsConcatenated::toSettingsRegistry;

private slots:
    void test_settings_declaration_validity() {
        // When we have nothing declared - this is fine
        QVERIFY(!HasInvalidSettingsDeclaration<ValidTypes::WithoutAnySettings>);
        // When we have SettingTrait - this is fine
        QVERIFY(!HasInvalidSettingsDeclaration<ValidTypes::WithSettingTrait>);
        // When we have SettingsBundle - this is fine
        QVERIFY(!HasInvalidSettingsDeclaration<ValidTypes::WithSettingsBundle>);
        // When we have empty SettingsBundle - this is fine
        QVERIFY(!HasInvalidSettingsDeclaration<ValidTypes::WithEmptySettingsBundle>);

        // When we have some random SettingTrait - this is invalid
        QVERIFY(HasInvalidSettingsDeclaration<InvalidTypes::NonTrait>);
        // When we have some random SettingsBundle - this is invalid
        QVERIFY(HasInvalidSettingsDeclaration<InvalidTypes::NonBundle>);
        // When we have both SettingsBundle and SettingTrait - this is invalid
        QVERIFY(HasInvalidSettingsDeclaration<InvalidTypes::BothBundleAndTrait>);
    }

    void test_settings_declaration_ambiguity() {
        // We consider as valid settings configuration for types w/o SettingTrait or SettingsBundle nested aliases
        QVERIFY(HasValidSettingsDeclaration<ValidTypes::WithoutAnySettings>);
        // We consider as valid settings configuration for types with SettingTrait being declared
        // Exported SettingTrait must satisfy SettingTraitConcept
        QVERIFY(HasValidSettingsDeclaration<ValidTypes::WithSettingTrait>);
        // We consider as valid settings configuration for types with SettingsBundle being declared
        // Exported SettingsBundleTrait must satisfy SettingsBundleConcept
        QVERIFY(HasValidSettingsDeclaration<ValidTypes::WithSettingsBundle>);
        // Empty SettingsBundle is valid as well
        QVERIFY(HasValidSettingsDeclaration<ValidTypes::WithEmptySettingsBundle>);

        // When we have both SettingsBundle and SettingsTrait - this is considered ambigious
        QVERIFY(HasAmbiguousSettingsDeclaration<InvalidTypes::BothBundleAndTrait>);
        QVERIFY(!HasValidSettingsDeclaration<InvalidTypes::BothBundleAndTrait>);

        // When we have some random SettingsTrait alias - this is NOT considered unambigious
        QVERIFY(!HasValidSettingsDeclaration<InvalidTypes::NonTrait>);
        // And this is not considered as Ambiguous
        QVERIFY(!HasAmbiguousSettingsDeclaration<InvalidTypes::NonTrait>);
        // Simply invalid, but this is covered by another test case

        // When we have some random SettingsBundle alias - this is NOT considered unambigious
        QVERIFY(!HasValidSettingsDeclaration<InvalidTypes::NonBundle>);
        // And this is not considered as Ambiguous
        QVERIFY(!HasAmbiguousSettingsDeclaration<InvalidTypes::NonBundle>);
        // Simply invalid, but this is covered by another test case
    }

    void test_has_loadable_settings() {
        // We can load things when SettingTrait is declared
        QVERIFY(Draupnir::Settings::Availability::HasLoadableSettings<ValidTypes::WithSettingTrait>);
        // We can load things when SettingsBundle is declared
        QVERIFY(Draupnir::Settings::Availability::HasLoadableSettings<ValidTypes::WithSettingsBundle>);

        // But we can not load things when nothing is declared
        QVERIFY(!Draupnir::Settings::Availability::HasLoadableSettings<ValidTypes::WithoutAnySettings>);
        // And we can not load things if there is no loadSettings method
        QVERIFY(!Draupnir::Settings::Availability::HasLoadableSettings<InvalidTypes::NoLoadSettings>);

    }
};

QTEST_MAIN(SettingsAvailabilityTest)

#include "SettingsAvailabilityTest.moc"
