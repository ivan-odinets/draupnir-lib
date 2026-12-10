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

#ifndef FEATUREWITHSETTINGSBASETEMPLATE_H
#define FEATUREWITHSETTINGSBASETEMPLATE_H

#include "draupnir/ui_bricks/features/FeatureBase.h"
#include "draupnir/qt_settings_registry/utils/ConditionalSettingsBundleBase.h"

namespace Draupnir::Ui::Features
{

/*! @class FeatureWithSettingsBaseTemplate draupnir/ui_bricks/features/FeatureWithSettingsBaseTemplate.h
 *  @ingroup UiBricks
 *  @brief Base template for UI features that expose an optional settings bundle.
 *  @tparam TSettingsBundle Settings bundle type required by the feature.
 *
 *  @details `FeatureWithSettingsBaseTemplate` combines the common feature processing protocol provided by @ref FeatureBase with
 *           settings support provided by @ref Draupnir::Settings::NonEmptySettingsBundle.
 *
 *           If `TSettingsBundle` is non-empty, the feature exposes and operates on the corresponding settings bundle. The empty
 *           @ref Draupnir::Settings::SettingsBundleTemplate specialization may be used for features that do not require persistent
 *           settings. */

template<Draupnir::Settings::SettingsBundleConcept TSettingsBundle = Draupnir::Settings::SettingsBundleTemplate<>>
class FeatureWithSettingsBaseTemplate :
    public FeatureBase,
    public Draupnir::Settings::SettingsBundleBase<TSettingsBundle>
{
public:
    /*! @brief Settings bundle required by this feature. */
    using SettingsBundle = TSettingsBundle;
};

} // namespace Draupnir::Ui::Features

#endif // FEATUREWITHSETTINGSBASETEMPLATE_H
