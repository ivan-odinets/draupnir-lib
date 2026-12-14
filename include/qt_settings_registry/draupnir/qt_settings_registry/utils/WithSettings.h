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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_WITH_SETTINGS_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_WITH_SETTINGS_H

#include "draupnir/qt_settings_registry/utils/SettingsTraitsCollector.h"

namespace Draupnir::Settings
{

/*! @class WithSettings draupnir/qt_settings_registry/utils/WithSettings.h
 *  @brief Provides a reusable implementation of settings bundle storage and access for components.
 *  @tparam SettingTraits Setting traits required by the component.
 *  @details This class is intended to be used as a base class for components that require persistent access to
 *           settings. It exposes the SettingsBundle type alias and implements the setSettingsBundle() member
 *           function, allowing the component to participate in the settings integration infrastructure.
 *
 *           The supplied settings bundle is stored internally. Derived classes can access and modify individual
 *           setting values through the protected get() and set() member functions.
 *
 *           The settings bundle must be initialized before accessing or modifying any setting values.
 *           Repeated initialization through setSettingsBundle() is not supported.
 *
 *           Derived classes may provide their own setSettingsBundle() implementation to perform additional
 *           initialization, subscribe to setting updates or forward settings bundles to other components.
 *           In this case, the base class implementation must be called to initialize the internally stored bundle.
 *
 *  @note This class does not own the underlying settings storage or backend. They must remain valid for as long
 *        as the stored settings bundle is being used.
 *  @note This class is not intended for polymorphic use. Its member functions are non-virtual, and it must not
 *        be used to destroy derived objects through a pointer to this base class.
 *  @see SettingsBundleTemplate, WithCollectedSettings */

template<Draupnir::Settings::SettingTraitConcept... SettingTraits>
class WithSettings
{
public:
    /*! @brief Settings bundle type containing all setting traits specified for this class. */
    using SettingsBundle = SettingsBundleTemplate<SettingTraits...>;

    /*! @brief Initializes the internally stored settings bundle.
     *  @param bundle Settings bundle to be stored by this class.
     *  @details Stores the supplied settings bundle, providing subsequent access to its setting values through
     *           the get() and set() member functions.
     *
     *           This function does not load setting values from the persistent backend, modify any setting values
     *           or perform component-specific initialization.
     *
     *  @pre The supplied settings bundle must be valid.
     *  @pre The internally stored settings bundle must not have been initialized previously.
     *  @warning Repeated initialization is not supported. Violating the preconditions results in undefined behavior
     *           under the contract of this class. */
    void setSettingsBundle(SettingsBundle bundle) {
        Q_ASSERT(bundle.isValid());
        Q_ASSERT(!m_settingsBundle.isValid());
        m_settingsBundle = std::move(bundle);
    }

protected:
    /*! @brief Retrieves the value associated with the specified setting trait.
     *  @tparam SettingTrait Setting trait that must be contained in SettingsBundle.
     *  @return A const reference to the setting value in single-thread mode, or a copy of the setting value in
     *          multi-thread mode.
     *  @details This function forwards the request to the internally stored settings bundle. A compile-time check
     *           ensures that SettingsBundle contains the specified SettingTrait.
     *  @pre The internally stored settings bundle must have been initialized and must remain valid.
     *  @todo User-Friendliness: Improve static_assert message. Add Q_ASSERT / Q_ASSERT_X validation if settings are loaded. */
    template<SettingTraitConcept SettingTrait>
    [[nodiscard]] decltype(auto) get() const {
        static_assert(SettingsBundle::template contains<SettingTrait>());
        return m_settingsBundle.template get<SettingTrait>();
    }

    /*! @brief Updates the value associated with the specified setting trait.
     *  @tparam SettingTrait Setting trait that must be contained in SettingsBundle.
     *  @param value New value to assign to the setting.
     *  @details This function forwards the supplied value to the internally stored settings bundle. A compile-time
     *           check ensures that SettingsBundle contains the specified SettingTrait.
     *
     *           Value validation, persistence and change notifications are handled by the underlying settings
     *           infrastructure according to its configuration and contracts.
     *  @pre The internally stored settings bundle must have been initialized and must remain valid.
     *  @todo User-Friendliness: Improve static_assert message. Add Q_ASSERT / Q_ASSERT_X validation if settings are loaded. */
    template<SettingTraitConcept SettingTrait>
    void set(const typename SettingTrait::Value& value) {
        static_assert(SettingsBundle::template contains<SettingTrait>());
        m_settingsBundle.template set<SettingTrait>(value);
    }

private:
    /*! @brief Non-owning settings bundle providing access to the underlying setting values. */
    SettingsBundle m_settingsBundle;
};

/*! @brief Empty specialization of WithSettings for components that do not require any setting traits.
 *  @details This specialization does not declare a SettingsBundle type alias, provide settings-related member
 *           functions or store any settings-related state.
 *
 *           It allows generic components to inherit from WithSettings or WithCollectedSettings regardless
 *           of whether their compile-time set of required setting traits is empty. */

template<>
class WithSettings<>
{};

/*! @brief Provides a WithSettings base class for a collection of setting traits and settings-aware types.
 *  @tparam Things Setting traits, settings bundles and/or types with optional settings declarations.
 *  @details Uses SettingsTraitsCollector to collect and merge the setting traits associated with the supplied
 *           types, eliminating duplicate setting traits and producing the corresponding WithSettings
 *           specialization.
 *
 *           If no setting traits are collected, the resulting type is the empty WithSettings<> specialization.
 *
 *           This alias does not introduce an additional inheritance layer or any additional runtime state.
 *  @see WithSettings, SettingsTraitsCollector */

template<class... Things>
using WithCollectedSettings =
    typename SettingsTraitsCollector<Things...>::template to<WithSettings>;

}; // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_WITH_SETTINGS_H
