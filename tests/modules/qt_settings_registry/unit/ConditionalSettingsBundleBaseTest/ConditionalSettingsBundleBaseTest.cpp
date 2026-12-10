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

#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/qt_settings_registry/utils/ConditionalSettingsBundleBase.h"

#include "draupnir-test/traits/settings/BoolSettingTraits.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"

/*! @class ConditionalSettingsBundleBaseTest tests/modules/settings_registry/unit/ConditionalSettingsBundleBaseTest/ConditionalSettingsBundleBaseTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit test for @ref Draupnir::Settings::ConditionalSettingsBundleBase.
 * @todo Tests: Add tests for loadSettings methods, getters, setters. */

class ConditionalSettingsBundleBaseTest final : public QObject
{
    Q_OBJECT

public:
    using NonEmptyBundle = Draupnir::Settings::SettingsBundleTemplate<
        DoubleSettingTrait, BoolSettingTrait
    >;

    class ShouldHaveInt :
        public Draupnir::Settings::ConditionalSettingsBundleBase<NonEmptyBundle, false>
    { [[maybe_unused]] int field; };

    class ShouldBeMoreThanInt :
        public Draupnir::Settings::ConditionalSettingsBundleBase<NonEmptyBundle, true>
    { [[maybe_unused]] int field; };

    class FromNonEmptyBundle :
        public Draupnir::Settings::SettingsBundleBase<NonEmptyBundle>
    { [[maybe_unused]] int field; };

    class FromEmptyBundle :
        public Draupnir::Settings::SettingsBundleBase<Draupnir::Settings::SettingsBundleTemplate<>>
    { [[maybe_unused]] int field; };

private slots:
    void test_optional_settings_bundle_sizes() {
        QCOMPARE(sizeof(ShouldHaveInt), sizeof(int));
        QVERIFY(sizeof(ShouldBeMoreThanInt) > sizeof(int));
    }

    void test_non_empty_settings_bundle_sizes() {
        QCOMPARE(sizeof(FromEmptyBundle), sizeof(int));
        QVERIFY(sizeof(FromNonEmptyBundle) > sizeof(int));
    }
};

QTEST_MAIN(ConditionalSettingsBundleBaseTest)

#include "ConditionalSettingsBundleBaseTest.moc"
