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

#ifndef INTEGERSETTINGTRAITS_H
#define INTEGERSETTINGTRAITS_H

#include <QObject>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

/*! @class RestrictedShortSettingTrait draupnir-test/traits/settings/IntegerSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom short setting trait for testing. */

class RestrictedShortSettingTrait
{
public:
    using Value = short;
    static constexpr std::string_view settingKeyView() { return "randomRestrictedShort"; }
    static constexpr short defaultValue() { return 42; }

    static constexpr short minimumValue() { return 10; }
    static constexpr short maximumValue() { return 100; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<RestrictedShortSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMinimumValue<RestrictedShortSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMaximumValue<RestrictedShortSettingTrait>);

/*! @class ShortSettingTrait draupnir-test/traits/settings/IntegerSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom short setting trait for testing. */

class ShortSettingTrait
{
public:
    using Value = short;
    static constexpr std::string_view settingKeyView() { return "randomShort"; }
    static constexpr short defaultValue() { return 42; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<ShortSettingTrait>);

/*! @class IntSettingTrait draupnir-test/traits/settings/IntegerSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom integer setting trait for testing. */

class IntSettingTrait
{
public:
    using Value = int;
    static constexpr std::string_view settingKeyView() { return "randomInteger"; }
    static constexpr int defaultValue() { return 42; }
    static QString menuDisplayName() { return QObject::tr("Other Non Checkable Entry"); }
};

static_assert(Draupnir::Settings::SettingTraitConcept<IntSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMenuDisplayName<IntSettingTrait>);

/*! @class RestrictedIntSettingTrait draupnir-test/traits/settings/IntegerSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom integer setting trait for testing. */

class RestrictedIntSettingTrait
{
public:
    using Value = int;
    static constexpr std::string_view settingKeyView() { return "randomRestrictedInteger"; }
    static constexpr int defaultValue() { return 42; }

    static constexpr int minimumValue() { return 10; }
    static constexpr int maximumValue() { return 100; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<RestrictedIntSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMinimumValue<RestrictedIntSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMaximumValue<RestrictedIntSettingTrait>);

struct MinimumRestrictedIntSettingTrait
{
    using Value = int;
    static constexpr std::string_view settingKeyView() { return "min_int_only"; }
    static constexpr int defaultValue() { return 42; }

    static constexpr int minimumValue() { return 10; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<MinimumRestrictedIntSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMinimumValue<MinimumRestrictedIntSettingTrait>);

struct MaximumRestrictedIntSettingTrait
{
    using Value = int;
    static constexpr std::string_view settingKeyView() { return "max_int_only"; }
    static constexpr int defaultValue() { return 42; }

    static constexpr int maximumValue() { return 100; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<MaximumRestrictedIntSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMaximumValue<MaximumRestrictedIntSettingTrait>);

#include "draupnir/qt_settings_registry/serialization/values/IntegerSerializerTemplate.h" // IWYU pragma: keep

#endif // INTEGERSETTINGTRAITS_H
