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

#ifndef SETTINGSREGISTRYTEMPLATE_H
#define SETTINGSREGISTRYTEMPLATE_H

#include "draupnir/settings_registry/core/SettingsBundleTemplate.h"

namespace Draupnir::Settings
{

/*! @class SettingsRegistryTemplate draupnir/settings_registry/core/SettingsRegistryTemplate.h
 *  @ingroup SettingsRegistry
 *  @brief Strongly-typed registry with a compile-time-defined set of application settings.
 *  @tparam Traits A variadic list of SettingTraits.
 *
 *  @details SettingsRegistryTemplate owns one SettingStorageTemplate for every trait in Traits... and provides them through the
 *           common @ref Draupnir::Settings::SettingsSourceTemplate interface.
 *
 *           The registry is fully initialized during construction: a backend is associated with the registry and all setting
 *           values are loaded before construction completes.
 *
 *           For QSettings and AppSettings backends, the backend object is created internally.
 *
 *           For a custom backend, the backend object must be supplied to the constructor. SettingsRegistryTemplate takes ownership
 *           of the supplied object.
 *
 * @todo Feature: Add interface for partial updating of the settings. E.g. when the setting has sth like QStringList type - not
 *       replace the variable, but use append method and than write to the backend.
 * @todo Feature: Throw compile-time error in case when there are duplicates within Traits... pack.
 * @todo Question: Maybe backends can be specifyed by the template arguments + specializations?
 * @todo Tests: Add compile tests for this class. */

template<SettingTraitConcept... Traits>
class SettingsRegistryTemplate :
    public SettingsSourceTemplate<
        SettingsRegistryTemplate<Traits...>,
        Traits...
    >
{
    using _Base = SettingsSourceTemplate<SettingsRegistryTemplate<Traits...>, Traits...>;

    Q_DISABLE_COPY_MOVE(SettingsRegistryTemplate)

    static_assert(sizeof...(Traits) > 0, "Empty SettingsRegistries are not supported.");

public:
    using Backend = _Base::Backend;

#ifndef DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND
    /*! @brief Constructs the registry with an internally created backend and loads all settings.
     * @note This constructor is available only when DRAUPNIR_SETTINGS_USE_CUSTOM is not defined. */
    SettingsRegistryTemplate() :
        _Base{new _Base::Backend}
    { _loadSettingsImpl(); }
#else
    /*! @brief Constructs the registry with the supplied custom backend and loads all settings.
     *  @param backend Backend object. Must not be nullptr.
     * @note The registry takes ownership of @p backend.
     * @note This constructor is available only when DRAUPNIR_SETTINGS_USE_CUSTOM is defined. */
    explicit SettingsRegistryTemplate(AbstractSettingsBackend* backend) :
        _Base{backend}
    { Q_ASSERT_X(backend, Q_FUNC_INFO, "Backend must not be nullptr." ); _loadSettingsImpl(); }
#endif // DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

    /*! @brief Destructor. Will delete backend. */
    ~SettingsRegistryTemplate() { delete this->backend(); }

    /*! @brief Enable or disable preservation mode (no writing to config file).
     *  @param arg - if true, changes will not be persisted to disk.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro.
     * @todo Feature: Switch from macro to "requires" turning of and on for this method. */
    void setPreserveConfig(bool arg) requires(SettingsBackend::CanPreserveConfig<Backend>) {
        Q_ASSERT(this->backend());
        this->backend()->setPreserveConfig(arg);
    }

    /*! @brief Returns true if preservation mode is enabled.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    [[nodiscard]] bool preserveConfig() const requires(SettingsBackend::CanPreserveConfig<Backend>) {
        Q_ASSERT(this->backend());
        return this->backend()->preserveConfig();
    }

protected:
    template<class, Draupnir::Settings::SettingTraitConcept...>
    friend class SettingsSourceTemplate;

    template<SettingTraitConcept Trait, class Self>
    draupnir::utils::copy_const_from_t<Self, SettingStorageTemplate<Trait>>* getSettingStorageImpl(this Self&& self) {
        return &std::get<SettingStorageTemplate<Trait>>(self.m_settings);
    }

private:
    std::tuple<SettingStorageTemplate<Traits>...> m_settings;

    void _loadSettingsImpl() {
        const auto* const backend = this->backend();
        (std::get<SettingStorageTemplate<Traits>>(m_settings).set(SettingTraitSerializerTemplate<Backend, Traits>::get(backend)), ...);
    }
};

} // namespace Draupnir::Settings

#endif // SETTINGSREGISTRYTEMPLATE_H
