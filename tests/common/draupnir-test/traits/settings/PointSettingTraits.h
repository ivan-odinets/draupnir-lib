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

#ifndef POINTSETTINGTRAITS_H
#define POINTSETTINGTRAITS_H

#include <QPointF>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

/*! @class RoundedQPointFSettingTrait draupnir-test/traits/settings/PointSettingsTraits.h
 *  @ingroup TestHelpers */

class RoundedQPointFSettingTrait
{
public:
    using Value = QPointF;
    static constexpr std::string_view settingKeyView() { return "RoundedQPointF"; }
    static constexpr QPointF defaultValue() { return QPointF(4.2,4.2); }
    static constexpr int significantDigits() { return 2; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<RoundedQPointFSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasSignificantDigits<RoundedQPointFSettingTrait>);

#include "draupnir/qt_settings_registry/serialization/values/PointSerializerTemplate.h" // IWYU pragma: keep

#endif // POINTSETTINGTRAITS_H
