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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_CONDITIONALSETTINGSBUNDLEBASE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_CONDITIONALSETTINGSBUNDLEBASE_H

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/qt_settings_registry/concepts/SettingsBundleConcept.h"
#include "draupnir/utils/meta/type_qualifiers_helpers.h"

namespace Draupnir::Settings
{

/*! @class ConditionalSettingsBundleBase draupnir/qt_settings_registry/utils/ConditionalSettingsBundleBase.h
 *  @ingroup QtSettingsRegistry
 *  @brief Compile-time conditional base for storing and accessing a settings bundle.
 *  @tparam Bundle Settings bundle type satisfying @ref Draupnir::Settings::SettingsBundleConcept.
 *  @tparam isEnabled Compile-time flag controlling whether settings support is enabled.
 *
 *  @details ConditionalSettingsBundleBase is intended to be used as a base class for components whose settings support is known
 *           at compile time.
 *
 *           When `isEnabled` is false, the corresponding specialization is an empty type with no data members and no settings-related
 *           API. This allows derived classes to avoid storing an unused Bundle and may enable empty-base optimization.
 *
 *           When `isEnabled` is true, the specialization stores a Bundle and exposes
 *           convenience functions for populating it from a settings source and for
 *           accessing individual setting values.
 *
 *           The enabled specialization provides:
 *           - @ref loadSettings() for populating the stored Bundle from a compatible
 *             settings source;
 *           - @ref bundle() for direct access to the stored Bundle;
 *           - @ref get() and @ref set() for typed access to individual setting traits.
 *
 *           Compatibility between Bundle and a settings source is verified at compile time through `Bundle::canBeFullyPopulatedFrom()`.
 *
 * @note This type represents compile-time conditional functionality. It does not provide runtime optional-state semantics similar to
 *       `std::optional`. */

template<SettingsBundleConcept Bundle, bool isEnabled>
class ConditionalSettingsBundleBase;

/*! @brief Disabled specialization of @ref ConditionalSettingsBundleBase.
 *
 *  @details This specialization is selected when `isEnabled` is false. It stores no Bundle and exposes no settings-related member functions.
 *
 *           When used as a base class, it is intended to impose no meaningful runtime overhead beyond the normal rules governing empty base
 *           classes. */

template<SettingsBundleConcept Bundle>
class ConditionalSettingsBundleBase<Bundle, false>
{};

/*! @brief Enabled specialization of @ref ConditionalSettingsBundleBase.
 *
 *  @details This specialization is selected when `isEnabled` is true. It owns a Bundle instance and provides convenience functions for populating
 *           and accessing it.
 *
 *           The stored Bundle is initially default-constructed. It must be populated from a compatible settings source before accessing settings
 *           that require a valid underlying settings source. */

template<SettingsBundleConcept Bundle>
class ConditionalSettingsBundleBase<Bundle,true>
{
public:
    /*! @brief Loads the underlying bundle from the given settings source.
     *  @tparam SettingsSource Type of the source object providing access to settings. May be a pointer or a non-pointer type.
     *  @param source Pointer to the settings source instance.
     *  @details At compile time this function verifies that `Bundle` can be fully populated from `SettingsSource`. If the
     *           check fails, compilation is aborted via `static_assert`.
     * @todo Important: As other `loadSettings`-methods this needs to be standartized. */
    template<class SettingsSource>
    void loadSettings(SettingsSource* source) {
        static_assert(Bundle::template canBeFullyPopulatedFrom<SettingsSource>());
        m_settings = source->template getSettingsBundle<Bundle>();
    }

    /*! @brief Provides direct access to the underlying settings bundle.
     *  @return A non-const reference to the stored `Bundle` instance.
     * @todo Question: Do we need access to SettingsBundle if it was not loaded? */
    template<class Self>
    [[nodiscard]] draupnir::utils::copy_const_from_t<Self, Bundle>& bundle(this Self& self) { return self.m_settings; }

    /*! @brief Retrieves the value of a specific setting trait from the bundle.
     *  @tparam SettingTrait A setting trait that must be contained in `Bundle`.
     *  @return A const reference to the value associated with `SettingTrait`.
     *  @details This function performs a compile-time check that `Bundle` contains the specified `SettingTrait`. If the trait
     *           is not part of the bundle, compilation fails with a `static_assert`.
     * @todo User-Friendliness: Improve static_assert message. Add Q_ASSERT / Q_ASSERT_X validation if settings are loaded. */
    template<SettingTraitConcept SettingTrait>
    [[nodiscard]] decltype(std::declval<Bundle>().template get<SettingTrait>()) get() const {
        static_assert(Bundle::template contains<SettingTrait>());
        return m_settings.template get<SettingTrait>();
    }

    /*! @brief Updates the value of a specific setting trait in the bundle.
     *  @tparam SettingTrait A setting trait that must be contained in `Bundle`.
     *  @param value New value to assign to the trait.
     *  @details As with @ref get, this function enforces at compile time that `SettingTrait is a member of `Bundle`. The new
     *           value is then forwarded to the underlying bundle's `set` member.
     * @todo User-Friendliness: Improve static_assert message. Add Q_ASSERT / Q_ASSERT_X validation if settings are loaded. */
    template<SettingTraitConcept SettingTrait>
    void set(const typename SettingTrait::Value& value) {
        static_assert(Bundle::template contains<SettingTrait>());
        m_settings.template set<SettingTrait>(value);
    }

private:
    Bundle m_settings;
};

/*! @typedef SettingsBundleBase
 *  @ingroup QtSettingsRegistry
 *  @brief Convenience base that enables settings support only for non-empty bundles.
 *  @tparam Bundle Settings bundle type satisfying @ref SettingsBundleConcept.
 *
 *  @details SettingsBundleBase selects @ref Draupnir::Settings::ConditionalSettingsBundleBase with `isEnabled` set to the inverse
 *           of `Bundle::isEmpty()`.
 *
 *           For a non-empty Bundle, the resulting base stores the bundle and exposes the settings access API provided by the enabled
 *           specialization.
 *
 *           For an empty Bundle, the resulting base is the disabled empty specialization and therefore stores no bundle and exposes
 *           no settings-related API.
 *
 *           This alias is intended for the common case where a component should provide settings support exactly when its compile-time
 *           settings bundle contains at least one setting trait. */

template<SettingsBundleConcept Bundle>
using SettingsBundleBase = ConditionalSettingsBundleBase<Bundle, !Bundle::isEmpty()>;

}; // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY__UTILS_CONDITIONALSETTINGSBUNDLEBASE_H
