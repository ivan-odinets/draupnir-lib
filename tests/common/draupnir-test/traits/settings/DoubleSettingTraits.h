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

#ifndef DOUBLESETTINGTRAITS_H
#define DOUBLESETTINGTRAITS_H

#include <cmath>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

/*! @class FloatSettingTrait draupnir-test/traits/settings/FloatSettingTrait.h
 *  @ingroup TestHelpers
 *  @brief Some custom float setting trait for testing. */

class FloatSettingTrait
{
public:
    using Value = float;
    static constexpr std::string_view settingKeyView() { return "randomFloat"; }
    static constexpr float defaultValue() { return M_E; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<FloatSettingTrait>);

/*! @class DoubleSettingTrait draupnir-test/traits/settings/DoubleSettingTrait.h
 *  @ingroup TestHelpers
 *  @brief Some custom double setting trait for testing. */

class DoubleSettingTrait
{
public:
    using Value = double;
    static constexpr std::string_view settingKeyView() { return "randomDouble"; }
    static constexpr double defaultValue() { return M_PI; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<DoubleSettingTrait>);

/*! @class DoubleSettingTrait draupnir-test/traits/settings/DoubleSettingTrait.h
 *  @ingroup TestHelpers
 *  @brief Some custom double setting trait for testing, with limits of maximal and minimal possible values. */

class RestrictedDoubleSettingTrait
{
public:
    using Value = double;
    static constexpr std::string_view settingKeyView() { return "randomRestrictedDouble"; }
    static constexpr double defaultValue() { return 3.142; }

    static constexpr int significantDigits() { return 4; }
    static constexpr double minimumValue() { return 0; }
    static constexpr double maximumValue() { return 100; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<RestrictedDoubleSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMinimumValue<RestrictedDoubleSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMaximumValue<RestrictedDoubleSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasSignificantDigits<RestrictedDoubleSettingTrait>);

/*! @class DoubleSettingTrait draupnir-test/traits/settings/DoubleSettingTrait.h
 *  @ingroup TestHelpers
 *  @brief Some custom double setting trait for testing, with limits of maximal and minimal possible values. */

class OtherRestrictedDoubleSettingTrait
{
public:
    using Value = double;
    static constexpr std::string_view settingKeyView() { return "OtherRandomRestrictedDouble"; }
    static constexpr double defaultValue() { return M_PI; }

    static constexpr int floatingPointSignificantDigits() { return 4; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<RestrictedDoubleSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMinimumValue<RestrictedDoubleSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMaximumValue<RestrictedDoubleSettingTrait>);

#include "draupnir/qt_settings_registry/serialization/values/FloatingPointSerializerTemplate.h" // IWYU pragma: keep

#endif // DOUBLESETTINGTRAITS_H
