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

#ifndef SIZESETTINGTRAITS_H
#define SIZESETTINGTRAITS_H

#include <QSize>
#include <QSizeF>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

/*! @class SizeSettingTrait draupnir-test/traits/settings/SizeSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom QSize setting trait for testing. */

class SizeSettingTrait
{
public:
    using Value = QSize;
    static constexpr std::string_view settingKeyView() { return "randomSize"; }
    static constexpr QSize defaultValue() { return QSize(42,42); }
};

static_assert(Draupnir::Settings::SettingTraitConcept<SizeSettingTrait>);

class RoundedFloatingSizeTrait
{
public:
    using Value = QSizeF;
    static constexpr std::string_view settingKeyView() { return "RandomRoundedFloatingSize"; }
    static constexpr QSizeF defaultValue() { return QSizeF(42.42,42.42); }
    static constexpr int significantDigits() { return 4; }
};

static_assert(Draupnir::Settings::SettingTrait::HasSignificantDigits<RoundedFloatingSizeTrait>);

#include "draupnir/qt_settings_registry/serialization/values/SizeSerializerTemplate.h" // IWYU pragma: keep

#endif // SIZESETTINGTRAITS_H
