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

#include "draupnir/settings_registry/concepts/SettingTraitConcept.h"

/*! @class SizeSettingTrait draupnir-test/traits/settings/SizeSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom QSize setting trait for testing. */

class SizeSettingTrait
{
public:
    using Value = QSize;
    static QString key() { return "randomSize"; }
    static constexpr QSize defaultValue() { return QSize{42,42}; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<SizeSettingTrait>);

#include "draupnir/settings_registry/serialization/values/QSizeSerializer.h" // IWYU pragma: keep

#endif // SIZESETTINGTRAITS_H
