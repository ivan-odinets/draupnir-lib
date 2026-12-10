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

#ifndef DISPLAYEDMESSAGELEVELSSETTINGTRAIT_H
#define DISPLAYEDMESSAGELEVELSSETTINGTRAIT_H

#include <QSize>

#include "draupnir/logging/messages/MessageLevels.h"
#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

namespace Draupnir::Logging::Settings
{

namespace LogWidget
{

/*! @struct DisplayedMessageLevelsSettingTrait draupnir/logging/traits/settings/log_widget/DisplayedMessageLevelsSettingTrait.h
 *  @ingroup Logging
 *  @brief Setting trait for message levels displayed by a log widget.
 *
 *  @details Stores the @ref Draupnir::Logging::MessageLevels mask used to filter messages displayed by the associated log widget.
 *
 *           By default, messages of all levels are displayed.
 *
 * @todo Cleanup: Maybe this trait types can be somehow generalized and moved to the Messages module. As ValueSerializer is already there
 *       and it would be inconsistent. */

struct DisplayedMessageLevelsSettingTrait
{
    /*! @brief Underlying value type. */
    using Value = Draupnir::Logging::MessageLevels;

    /*! @brief Return the persistent key as a `QString`. */
    [[nodiscard]] static constexpr std::string_view settingKeyView() {
        return std::string_view("log_widget/message_levels_shown");
    }

    /*! @brief Return the default value. */
    [[nodiscard]] static Draupnir::Logging::MessageLevels defaultValue() {
        return Draupnir::Logging::MessageLevels::All;
    }
};

static_assert(Draupnir::Settings::SettingTraitConcept<DisplayedMessageLevelsSettingTrait>);

} // namespace LogWidget

} // namespace Draupnir::Logging::Settings

#endif // DISPLAYEDMESSAGELEVELSSETTINGTRAIT_H
