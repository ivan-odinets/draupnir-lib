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
#include "draupnir/qt_settings_registry/utils/SettingsTraitsCollector.h"

#include <QtTest>

#include "draupnir-test/traits/settings/BoolSettingTraits.h"
#include "draupnir-test/traits/settings/IntegerSettingTraits.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"

using namespace Draupnir::Settings;


namespace ValidTypes
{

struct WithoutAnySettings
{
    using Blah = SettingsBundleTemplate<>;
    using BlahTrait = DoubleSettingTrait;
};

struct WithSettingsBundle
{
    using SettingsBundle = SettingsBundleTemplate<
        BoolSettingTrait, DoubleSettingTrait, QStringSettingTrait
        >;

    void setSettingsBundle(SettingsBundle bundle) {
        m_bundle = bundle;
    }

    SettingsBundle m_bundle;
};

struct WithEmptySettingsBundle
{
    using SettingsBundle = SettingsBundleTemplate<>;
};

struct WithEmptySettingsBundleSetter
{
    using SettingsBundle = SettingsBundleTemplate<>;

    void setSettingsBundle(const SettingsBundle&);
};

struct WithSettingTrait
{
    using SettingTrait = IntSettingTrait;

    void setSettingsBundle(SettingsBundleTemplate<SettingTrait> bundle) {
        m_bundle = bundle;
    }

    SettingsBundleTemplate<SettingTrait> m_bundle;
};

struct WithConstReferenceSetter
{
    using SettingsBundle = SettingsBundleTemplate<IntSettingTrait>;

    void setSettingsBundle(const SettingsBundle&);
};

struct WithReferenceSetter
{
    using SettingsBundle = SettingsBundleTemplate<IntSettingTrait>;

    void setSettingsBundle(SettingsBundle&);
};

struct WithNonVoidSetter
{
    using SettingsBundle = SettingsBundleTemplate<IntSettingTrait>;

    bool setSettingsBundle(SettingsBundle);
};

}; // namespace ValidTypes

namespace InvalidTypes
{

struct NoSettingsSetter
{
    using SettingsBundle = SettingsBundleTemplate<
        BoolSettingTrait, DoubleSettingTrait, QStringSettingTrait
        >;
};

struct WithRvalueOnlySetter
{
    using SettingsBundle = SettingsBundleTemplate<IntSettingTrait>;

    void setSettingsBundle(SettingsBundle&&);
};

struct WithIncompatibleSetter
{
    using SettingsBundle = SettingsBundleTemplate<IntSettingTrait>;

    void setSettingsBundle(SettingsBundleTemplate<DoubleSettingTrait>);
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

struct ValidTraitAndInvalidBundle
{
    using SettingTrait = IntSettingTrait;
    using SettingsBundle = void;
};

struct InvalidTraitAndValidBundle
{
    using SettingTrait = void;
    using SettingsBundle = SettingsBundleTemplate<IntSettingTrait>;
};

}; // namespace InvalidTypes

/*! @class SettingsAvailabilityTest tests/modules/settings_registry/unit/SettingsAvailabilityTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit test for testing entities from the @ref Draupnir::Settings::Availability namespace.
 * @todo Tests: Extend this test. */

class SettingsAvailabilityTest final : public QObject
{
    Q_OBJECT
private:
    using CollectedSettings = SettingsTraitsCollector<
        ValidTypes::WithSettingsBundle,
        ValidTypes::WithSettingTrait,
        StdStringSettingTrait,
        RestrictedDoubleSettingTrait
    >;

    using SettingsBundleSource = CollectedSettings::toSettingsBundle;
    using SettingsRegistrySource = CollectedSettings::toSettingsRegistry;

    using PartialSettingsSource = SettingsBundleTemplate<
        BoolSettingTrait, DoubleSettingTrait
    >;

    using SingleTraitSettingsSource = SettingsBundleTemplate<
        IntSettingTrait
    >;

private slots:
    void test_settings_declaration_absence() {
        QVERIFY(HasNoSettingsDeclaration<ValidTypes::WithoutAnySettings>);

        QVERIFY(!HasNoSettingsDeclaration<ValidTypes::WithSettingTrait>);
        QVERIFY(!HasNoSettingsDeclaration<ValidTypes::WithSettingsBundle>);
        QVERIFY(!HasNoSettingsDeclaration<ValidTypes::WithEmptySettingsBundle>);

        QVERIFY(!HasNoSettingsDeclaration<InvalidTypes::NonTrait>);
        QVERIFY(!HasNoSettingsDeclaration<InvalidTypes::NonBundle>);
        QVERIFY(!HasNoSettingsDeclaration<InvalidTypes::BothBundleAndTrait>);
    }

    void test_settings_declaration_validity() {
        // Types exposing exactly one valid settings declaration.
        QVERIFY(HasValidSettingsDeclaration<ValidTypes::WithSettingTrait>);
        QVERIFY(HasValidSettingsDeclaration<ValidTypes::WithSettingsBundle>);
        QVERIFY(HasValidSettingsDeclaration<ValidTypes::WithEmptySettingsBundle>);

        // Absence of a declaration does not constitute a valid declaration.
        QVERIFY(!HasValidSettingsDeclaration<ValidTypes::WithoutAnySettings>);
        QVERIFY(!HasInvalidSettingsDeclaration<ValidTypes::WithoutAnySettings>);

        // Valid declarations must not be classified as invalid.
        QVERIFY(!HasInvalidSettingsDeclaration<ValidTypes::WithSettingTrait>);
        QVERIFY(!HasInvalidSettingsDeclaration<ValidTypes::WithSettingsBundle>);
        QVERIFY(!HasInvalidSettingsDeclaration<ValidTypes::WithEmptySettingsBundle>);

        // Malformed or ambiguous declarations.
        QVERIFY(HasInvalidSettingsDeclaration<InvalidTypes::NonTrait>);
        QVERIFY(HasInvalidSettingsDeclaration<InvalidTypes::NonBundle>);
        QVERIFY(HasInvalidSettingsDeclaration<InvalidTypes::BothBundleAndTrait>);
        QVERIFY(HasInvalidSettingsDeclaration<InvalidTypes::ValidTraitAndInvalidBundle>);
        QVERIFY(HasInvalidSettingsDeclaration<InvalidTypes::InvalidTraitAndValidBundle>);

        QVERIFY(!HasValidSettingsDeclaration<InvalidTypes::NonTrait>);
        QVERIFY(!HasValidSettingsDeclaration<InvalidTypes::NonBundle>);
        QVERIFY(!HasValidSettingsDeclaration<InvalidTypes::BothBundleAndTrait>);
        QVERIFY(!HasValidSettingsDeclaration<InvalidTypes::ValidTraitAndInvalidBundle>);
        QVERIFY(!HasValidSettingsDeclaration<InvalidTypes::InvalidTraitAndValidBundle>);
    }

    void test_settings_declaration_ambiguity() {
        // Both valid declaration forms are exposed simultaneously.
        QVERIFY(HasAmbiguousSettingsDeclaration<InvalidTypes::BothBundleAndTrait>);

        // Valid and absent declarations are not ambiguous.
        QVERIFY(!HasAmbiguousSettingsDeclaration<ValidTypes::WithoutAnySettings>);
        QVERIFY(!HasAmbiguousSettingsDeclaration<ValidTypes::WithSettingTrait>);
        QVERIFY(!HasAmbiguousSettingsDeclaration<ValidTypes::WithSettingsBundle>);
        QVERIFY(!HasAmbiguousSettingsDeclaration<ValidTypes::WithEmptySettingsBundle>);

        // Malformed declarations are invalid rather than ambiguous.
        QVERIFY(!HasAmbiguousSettingsDeclaration<InvalidTypes::NonTrait>);
        QVERIFY(!HasAmbiguousSettingsDeclaration<InvalidTypes::NonBundle>);
        QVERIFY(!HasAmbiguousSettingsDeclaration<InvalidTypes::ValidTraitAndInvalidBundle>);
        QVERIFY(!HasAmbiguousSettingsDeclaration<InvalidTypes::InvalidTraitAndValidBundle>);
    }

    void test_optional_settings_declaration_validity() {
        // Both valid declarations and absence of declarations are accepted.
        QVERIFY(HasOptionalValidSettingsDeclaration<ValidTypes::WithoutAnySettings>);
        QVERIFY(HasOptionalValidSettingsDeclaration<ValidTypes::WithSettingTrait>);
        QVERIFY(HasOptionalValidSettingsDeclaration<ValidTypes::WithSettingsBundle>);
        QVERIFY(HasOptionalValidSettingsDeclaration<ValidTypes::WithEmptySettingsBundle>);

        // Malformed and ambiguous declarations are rejected.
        QVERIFY(!HasOptionalValidSettingsDeclaration<InvalidTypes::NonTrait>);
        QVERIFY(!HasOptionalValidSettingsDeclaration<InvalidTypes::NonBundle>);
        QVERIFY(!HasOptionalValidSettingsDeclaration<InvalidTypes::BothBundleAndTrait>);
        QVERIFY(!HasOptionalValidSettingsDeclaration<InvalidTypes::ValidTraitAndInvalidBundle>);
        QVERIFY(!HasOptionalValidSettingsDeclaration<InvalidTypes::InvalidTraitAndValidBundle>);
    }

    void test_has_settable_settings() {
        // Non-empty settings declarations with compatible setters.
        QVERIFY(HasSettableSettings<ValidTypes::WithSettingTrait>);
        QVERIFY(HasSettableSettings<ValidTypes::WithSettingsBundle>);

        // Types without settings requirements.
        QVERIFY(!HasSettableSettings<ValidTypes::WithoutAnySettings>);
        QVERIFY(!HasSettableSettings<ValidTypes::WithEmptySettingsBundle>);
        QVERIFY(!HasSettableSettings<ValidTypes::WithEmptySettingsBundleSetter>);

        // A missing setter does not invalidate the declaration itself.
        QVERIFY(HasValidSettingsDeclaration<InvalidTypes::NoSettingsSetter>);
        QVERIFY(!HasSettableSettings<InvalidTypes::NoSettingsSetter>);

        // Malformed and ambiguous settings declarations.
        QVERIFY(!HasSettableSettings<InvalidTypes::NonTrait>);
        QVERIFY(!HasSettableSettings<InvalidTypes::NonBundle>);
        QVERIFY(!HasSettableSettings<InvalidTypes::BothBundleAndTrait>);
        QVERIFY(!HasSettableSettings<InvalidTypes::ValidTraitAndInvalidBundle>);
        QVERIFY(!HasSettableSettings<InvalidTypes::InvalidTraitAndValidBundle>);
    }

    void test_settings_setter_compatibility() {
        // Setters accepting bundles by reference.
        QVERIFY(HasSettableSettings<ValidTypes::WithConstReferenceSetter>);
        QVERIFY(HasSettableSettings<ValidTypes::WithReferenceSetter>);

        // The setter return type is unrestricted.
        QVERIFY(HasSettableSettings<ValidTypes::WithNonVoidSetter>);

        // Setters incompatible with the resolved bundle type or value category.
        QVERIFY(!HasSettableSettings<InvalidTypes::WithRvalueOnlySetter>);
        QVERIFY(!HasSettableSettings<InvalidTypes::WithIncompatibleSetter>);
    }

    void test_can_set_settings_from_bundle() {
        // All required setting traits are available.
        QVERIFY((CanSetSettingsFrom<ValidTypes::WithSettingTrait, SettingsBundleSource>));
        QVERIFY((CanSetSettingsFrom<ValidTypes::WithSettingsBundle, SettingsBundleSource>));

        // A source containing exactly the required setting trait is sufficient.
        QVERIFY((CanSetSettingsFrom<ValidTypes::WithSettingTrait, SingleTraitSettingsSource>));

        // Some required setting traits are missing.
        QVERIFY((!CanSetSettingsFrom<ValidTypes::WithSettingsBundle, PartialSettingsSource>));
        QVERIFY((!CanSetSettingsFrom<ValidTypes::WithSettingTrait, PartialSettingsSource>));
        QVERIFY((!CanSetSettingsFrom<ValidTypes::WithSettingsBundle, SingleTraitSettingsSource>));
    }

    void test_can_set_settings_from_registry() {
        QVERIFY((CanSetSettingsFrom<ValidTypes::WithSettingTrait, SettingsRegistrySource>));
        QVERIFY((CanSetSettingsFrom<ValidTypes::WithSettingsBundle, SettingsRegistrySource>));
        QVERIFY((CanSetSettingsFrom<ValidTypes::WithConstReferenceSetter, SettingsRegistrySource>));
        QVERIFY((CanSetSettingsFrom<ValidTypes::WithReferenceSetter, SettingsRegistrySource>));
        QVERIFY((CanSetSettingsFrom<ValidTypes::WithNonVoidSetter, SettingsRegistrySource>));
    }

    void test_can_set_settings_from_invalid_cases() {
        // Types without non-empty settings requirements.
        QVERIFY((!CanSetSettingsFrom<ValidTypes::WithoutAnySettings, SettingsBundleSource>));
        QVERIFY((!CanSetSettingsFrom<ValidTypes::WithEmptySettingsBundle, SettingsBundleSource>));
        QVERIFY((!CanSetSettingsFrom<ValidTypes::WithEmptySettingsBundleSetter, SettingsBundleSource>));

        // Types without compatible setters.
        QVERIFY((!CanSetSettingsFrom<InvalidTypes::NoSettingsSetter, SettingsBundleSource>));
        QVERIFY((!CanSetSettingsFrom<InvalidTypes::WithRvalueOnlySetter, SettingsBundleSource>));
        QVERIFY((!CanSetSettingsFrom<InvalidTypes::WithIncompatibleSetter, SettingsBundleSource>));

        // Types exposing malformed or ambiguous declarations.
        QVERIFY((!CanSetSettingsFrom<InvalidTypes::BothBundleAndTrait, SettingsBundleSource>));
        QVERIFY((!CanSetSettingsFrom<InvalidTypes::NonTrait, SettingsBundleSource>));
        QVERIFY((!CanSetSettingsFrom<InvalidTypes::NonBundle, SettingsBundleSource>));

        // Invalid settings source types.
        QVERIFY((!CanSetSettingsFrom<ValidTypes::WithSettingTrait, void>));
        QVERIFY((!CanSetSettingsFrom<ValidTypes::WithSettingsBundle, int>));
    }
};

QTEST_MAIN(SettingsAvailabilityTest)

#include "SettingsAvailabilityTest.moc"
