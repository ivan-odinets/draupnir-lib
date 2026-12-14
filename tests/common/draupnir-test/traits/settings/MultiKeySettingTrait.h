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

#ifndef MULTIKEYSETTINGTRAIT_H
#define MULTIKEYSETTINGTRAIT_H

#include <QString>

#include "draupnir/qt_settings_registry/serialization/SettingTraitSerializerTemplate.h"

struct MultiKeySettingTrait
{
    using Value = std::pair<QString, int>;

    static std::pair<QString, int> defaultValue() {
        return { QString("Answer to the Question:"), 42};
    }

    static constexpr std::array<std::string_view, 2> settingKeyViewsArray() {
        return std::array<std::string_view, 2>{
            std::string_view("multikey_string"),
            std::string_view("multikey_integer")
        };
    }
};

static_assert(Draupnir::Settings::MultiKeySettingTraitConcept<MultiKeySettingTrait>);

namespace Draupnir::Settings
{

template<>
class SettingTraitSerializerTemplate<MultiKeySettingTrait>
{
public:
    using Value = typename MultiKeySettingTrait::Value;

    /*! @brief Loads the setting value from the backend.
     *  @param settings Pointer to the backend (must not be nullptr).
     *  @return The stored value if present and valid, otherwise the trait's default.
     * @todo Feature: Add proper logging of the invalid values parsed. Question: Simple qWarning() vs Logger ?
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<SettingsBackendConcept Backend>
    [[nodiscard]] inline static Value load(const Backend* const settings) {
        Q_ASSERT_X(settings, Q_FUNC_INFO, "Provided settings pointer is nullptr.");

        if (!settings->contains(MultiKeySettingTrait::settingKeyViewsArray().at(0).data()))
            return MultiKeySettingTrait::defaultValue();
        if (!settings->contains(MultiKeySettingTrait::settingKeyViewsArray().at(1).data()))
            return MultiKeySettingTrait::defaultValue();

        const QString stringPart = settings->get(
            MultiKeySettingTrait::settingKeyViewsArray().at(0).data(), MultiKeySettingTrait::defaultValue().first
        ).toString();
        const int intPart = settings->get(
            MultiKeySettingTrait::settingKeyViewsArray().at(1).data(), MultiKeySettingTrait::defaultValue().first
        ).toInt();

        return MultiKeySettingTrait::Value(stringPart, intPart);
    }

    template<SettingsBackendConcept Backend>
    inline static void save(Backend* settings, const Value& value) {
        Q_ASSERT_X(settings, Q_FUNC_INFO, "Provided settings pointer is nullptr.");

        settings->setValue(MultiKeySettingTrait::settingKeyViewsArray().at(0).data(), value.first);
        settings->setValue(MultiKeySettingTrait::settingKeyViewsArray().at(1).data(), value.second);
    }
};

} // namespace Draupnir::Settings

#endif // MULTIKEYSETTINGTRAIT_H
