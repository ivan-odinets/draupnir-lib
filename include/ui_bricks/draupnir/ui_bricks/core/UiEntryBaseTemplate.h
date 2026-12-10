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

#ifndef UIENTRYBASETEMPLATE_H
#define UIENTRYBASETEMPLATE_H

#include "draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h"
#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"
#include "draupnir/ui_bricks/concepts/UiEntryConcepts.h"
#include "draupnir/utils/meta/type_qualifiers_helpers.h"

namespace Draupnir::Ui
{

template<class Implementation, class UiElement>
class UiEntryBaseTemplate
{
public:
    /*! @brief Type of UI element represented by this entry. */
    using ElementType = UiElement;

    UiEntryBaseTemplate() {
        if constexpr (UiEntry::HasCreateElementMethod<Implementation>) {
            p_uiElement = Implementation::createElement();
        } else if constexpr (std::is_default_constructible_v<ElementType>) {
            p_uiElement = new UiElement;
        } else {
            static_assert(false);
        }
    }

    /*! @brief Loads settings required by the entry implementation.
     *  @tparam SettingsSource Type of settings source.
     *  @param source Settings source to load from.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<Draupnir::Settings::SettingsSourceConcept SettingsSource>
    void loadSettings(SettingsSource* source) requires(
        Draupnir::Settings::Availability::HasLoadableSettings<ElementType>
    ) {
        Q_ASSERT(source);
        p_uiElement->template loadSettings<SettingsSource>(source);
    };

    /*! @brief Returns the underlying UI element.
     *  @return Pointer to the UI element with constness matching the object through which this function is called. */
    template<class Self>
    draupnir::utils::copy_const_from_t<Self, ElementType>* uiElement(this Self&& self) {
        return self.p_uiElement;
    }

private:
    ElementType* p_uiElement;
};

} // namespace Draupnir::Ui

#endif // UIENTRYBASETEMPLATE_H
