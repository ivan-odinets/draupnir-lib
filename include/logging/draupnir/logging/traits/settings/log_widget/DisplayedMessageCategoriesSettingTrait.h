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

#ifndef DISPLAYEDMESSAGECATEGORIESSETTINGTRAIT_H
#define DISPLAYEDMESSAGECATEGORIESSETTINGTRAIT_H

#include "draupnir/logging/messages/categories/MessageCategories.h"
#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

namespace Draupnir::Logging::Settings
{

namespace LogWidget
{

/*! @struct DisplayedMessageCategoriesSettingTrait draupnir/logging/traits/settings/log_widgets/DisplayedMessageCategoriesSettingTrait.h
 *  @ingroup Logging
 *  @brief Setting trait for message categories displayed by a log widget.
 *
 *  @details Stores the @ref Draupnir::Messages::MessageCategories mask used to filter messages displayed by the associated log widget.
 *
 *           By default, messages from all categories are displayed.
 * @todo Cleanup: Maybe this trait types can be somehow generalized and moved to the Messages module. As ValueSerializer is already there
 *       and it would be inconsistent. */

struct DisplayedMessageCategoriesSettingTrait
{
    /*! @brief Message category mask stored by this setting. */
    using Value = Draupnir::Logging::MessageCategories;

    /*! @brief Returns the persistent configuration key.
     *  @return Configuration key used to store the displayed category mask. */
    [[nodiscard]] static constexpr std::string_view settingKeyView() {
        return std::string_view("log_widget/message_categories_shown");
    }

    /*! @brief Returns the default displayed category mask.
     *  @return Mask representing all message categories. */
    [[nodiscard]] static Draupnir::Logging::MessageCategories defaultValue() {
        return Draupnir::Logging::MessageCategories::All;
    }
};

static_assert(Draupnir::Settings::SettingTraitConcept<DisplayedMessageCategoriesSettingTrait>);

} // namespace LogWidget

} // namespace Draupnir::Logging::Settings

#include "draupnir/logging/messages/categories/serialization/MessageCategoriesSerializer.h" // IWYU pragma: keep

#endif // DISPLAYEDMESSAGECATEGORIESSETTINGTRAIT_H
