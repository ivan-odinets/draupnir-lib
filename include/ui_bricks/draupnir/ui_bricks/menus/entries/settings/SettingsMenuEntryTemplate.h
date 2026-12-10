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

#ifndef SETTINGSMENUENTRYTEMPLATE_H
#define SETTINGSMENUENTRYTEMPLATE_H

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"
#include "draupnir/ui_bricks/utils/SettingsValueUserInput.h"

namespace Draupnir::Ui
{

/*! @class SettingsMenuEntryTemplate draupnir/ui_bricks/menus/entries/settings/SettingsMenuEntryTemplate.h
 *  @ingroup UiBricks
 *  @brief Menu entry bound to a single settings trait.
 *  @tparam TSettingTrait Setting trait represented by this menu entry.
 *
 *  @details SettingsMenuEntryTemplate creates a `QAction` using the display name provided by the setting trait and binds the action
 *           to the corresponding setting.
 *
 *           Boolean settings are represented by a checkable action. Their checked state is initialized from the settings source and
 *           kept synchronized with later setting changes.
 *
 *           Non-boolean settings request a new value through @ref Draupnir::Ui::SettingsValueUserInput when the action is triggered.
 *
 *
 * @note TSettingTrait must provide a menu display name through `QString SettingTrait::HasMenuDisplayName()`. */

template<Draupnir::Settings::SettingTraitConcept TSettingTrait>
class SettingsMenuEntryTemplate
{
    static_assert(false, "SettingsMenuEntryTemplate requires HasMenuDisplayName.");
};

template<Draupnir::Settings::SettingTraitConcept TSettingTrait>
    requires(Draupnir::Settings::SettingTrait::HasMenuDisplayName<TSettingTrait>)
class SettingsMenuEntryTemplate<TSettingTrait> :
    public MenuEntryBaseTemplate<SettingsMenuEntryTemplate<TSettingTrait>, QAction>
{
    using SettingValue = TSettingTrait::Value;

public:
    /*! @brief Settings bundle required by this menu entry. */
    using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<
        TSettingTrait
    >;

    /*! @brief Creates the `QAction` representing the setting.
     *  @param parent Optional parent widget.
     *  @return Newly allocated `QAction`.
     * @note Boolean settings produce a checkable action. */
    [[nodiscard]] static QAction* createElement(QWidget* parent = nullptr) {
        QAction* result = new QAction{displayName(), parent};
        if constexpr (std::is_same_v<SettingValue, bool>)
            result->setCheckable(true);

        return result;
    };

    /*! @brief Returns the localized display name provided by the setting trait.
     *  @return Menu display name of TSettingTrait. */
    [[nodiscard]] static QString displayName() { return TSettingTrait::menuDisplayName(); }

    /*! @brief Default constructor. */
    SettingsMenuEntryTemplate() = default;

    /*! @brief Binds this menu entry to the specified settings source.
     *  @tparam SettingsSource Type of the settings source.
     *  @param source Settings source providing TSettingTrait.
     *  @details The required settings bundle is obtained from `source`. For boolean settings, the `QAction` checked state is
     *           initialized from the current setting value and subscribed to subsequent value changes.
     * @pre source is not null.
     * @pre This menu entry has not already been bound to a settings source.
     * @todo As other `loadSettings`-methods this needs to be standartized.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<class SettingsSource>
    void loadSettings(SettingsSource* source) {
        Q_ASSERT(source);
        Q_ASSERT(!m_setting.isValid());
        m_setting = source->template getSettingsBundle<SettingsBundle>();

        if constexpr (std::is_same_v<SettingValue, bool>) {
            QAction* action = this->uiElement();
            action->setChecked(m_setting.template get<TSettingTrait>());
            source->template onChanged<TSettingTrait>(action, &QAction::setChecked);
        }
    }

    /*! @brief Handles triggering of a non-boolean setting action.
     *  @details Requests a new value from @ref Draupnir::Ui::SettingsValueUserInput using the current setting value as input.
     *           The setting is updated only when a value is returned. */
    void onTriggered() requires (!std::is_same_v<SettingValue, bool>) {
        const auto oldValue = m_setting.template get<TSettingTrait>();
        const auto result = Draupnir::Ui::SettingsValueUserInput<TSettingTrait>::getValue(oldValue);
        if (result.has_value())
            m_setting.template set<TSettingTrait>(result.value());
    };

    /*! @brief Handles triggering of a boolean setting action.
     *  @param arg New checked state of the QAction.
     *  @details Stores the action checked state directly as the setting value. */
    void onTriggered(bool arg) requires (std::is_same_v<SettingValue, bool>) {
        m_setting.template set<TSettingTrait>(arg);
    };

private:
    SettingsBundle m_setting;
};

} // namespace Draupnir::Ui

#endif // SETTINGSMENUENTRYTEMPLATE_H
