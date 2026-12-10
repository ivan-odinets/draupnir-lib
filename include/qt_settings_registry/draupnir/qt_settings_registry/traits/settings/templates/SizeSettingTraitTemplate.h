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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_TRAITS_SETTINGS_TEMPLATES_SIZESETTINGTRAITTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_TRAITS_SETTINGS_TEMPLATES_SIZESETTINGTRAITTEMPLATE_H

#include <QSize>

#include "draupnir/utils/adapters/string_source.h"

namespace Draupnir::Settings
{

/*! @struct SizeSettingTraitTemplate draupnir/qt_settings_registry/traits/settings/templates/SizeSettingTraitTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Generic template for defining a setting trait storing a `QSize` value.
 *  @tparam SettingsKey Compile-time string source providing the persistent setting key.
 *  @tparam DefaultWidth Default width of the setting value.
 *  @tparam DefaultHeight Default height of the setting value. Defaults to `DefaultWidth`.
 *
 *  @details This template provides a concise way to declare `QSize` setting traits.
 *           A trait defined through @ref SizeSettingTraitTemplate exposes:
 *           - `Value` — the represented value type, `QSize`;
 *           - @ref settingKeyView() — the persistent setting key as `std::string_view`;
 *           - @ref defaultValue() — the default `QSize` constructed from `DefaultWidth` and `DefaultHeight`.
 *
 *           `SettingsKey` may be provided either directly as a string literal or through any source supported by
 *           @ref draupnir::utils::string_source.
 *
 *           When `DefaultHeight` is omitted, the default value is square and uses `DefaultWidth` for both dimensions.
 *
 *           Example:
 *           @code{.cpp}
 *           using WindowSize = SizeSettingTraitTemplate<"window/size", 1280, 720>;
 *
 *           using SquareSize = SizeSettingTraitTemplate<"preview/size", 256>;
 *           @endcode */

template<draupnir::utils::string_source SettingsKey, int DefaultWidth, int DefaultHeight = DefaultWidth>
struct SizeSettingTraitTemplate
{
    /*! @typedef Value
     *  @brief Value type represented by this setting trait. */
    using Value = QSize;

    /*! @brief Returns the persistent setting key.
     *  @return Compile-time string view containing the setting key. */
    [[nodiscard]] static constexpr std::string_view settingKeyView() {
        return SettingsKey.to_string_view();
    }

    /*! @brief Returns the default size represented by this setting trait.
     *  @return `QSize` constructed from `DefaultWidth` and `DefaultHeight`. */
    [[nodiscard]] static QSize defaultValue() {
        return QSize(DefaultWidth, DefaultHeight);
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_TRAITS_SETTINGS_TEMPLATES_SIZESETTINGTRAITTEMPLATE_H
