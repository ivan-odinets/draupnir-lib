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

#ifndef EXTRASETTINGS_H
#define EXTRASETTINGS_H

#include "draupnir/ui_bricks/features/FeatureWithSettingsBaseTemplate.h"

#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"

namespace Draupnir::Ui::Features
{

/*! @class ExtraSettings draupnir/ui_bricks/features/ExtraSettings.h
 *  @ingroup UiBricks
 *  @brief Feature that contributes additional settings requirements without adding runtime behaviour.
 *  @tparam Things Types whose settings requirements should be aggregated into this feature.
 *
 *  @details `ExtraSettings` aggregates settings exposed by `Things...` using @ref Draupnir::Settings::SettingsTraitsConcatenator and
 *           exposes the resulting settings bundle through @ref FeatureWithSettingsBaseTemplate.
 *
 *           This feature does not define lifecycle or event hooks. It is intended to extend the settings requirements of a featured
 *           window configuration when additional settings need to participate in settings aggregation. */
template<class... Things>
class ExtraSettings :
    public FeatureWithSettingsBaseTemplate<
        typename Draupnir::Settings::SettingsTraitsConcatenator<Things...>::toSettingsBundle
    >
{};

} // namespace Draupnir::Ui::Features

#endif // EXTRASETTINGS_H
