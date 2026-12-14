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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSREGISTRYTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSREGISTRYTEMPLATE_H

#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"

namespace Draupnir::Settings
{

/*! @class SettingsRegistryTemplate draupnir/qt_settings_registry/core/SettingsRegistryTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Strongly-typed registry with a compile-time-defined set of application settings.
 *  @tparam Traits A variadic list of SettingTraits.
 *
 *  @details SettingsRegistryTemplate owns one SettingStorageTemplate for every trait in Traits... and provides them through the
 *           common @ref Draupnir::Settings::SettingsSourceTemplate interface.
 *
 *           The registry is fully initialized during construction: a backend is associated with the registry and all setting
 *           values are loaded before construction completes.
 *
 *           By default, the registry creates and owns an instance of @ref Draupnir::Settings::AppSettings.
 *
 *           When `DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND` is defined, a custom backend derived from
 *           @ref Draupnir::Settings::AbstractSettingsBackend must be supplied to the constructor. The registry takes
 *           ownership of the supplied backend object.
 *
 * @todo Feature: Add interface for partial updating of the settings. E.g. when the setting has sth like QStringList type - not
 *       replace the variable, but use append method and than write to the backend.
 * @todo Question: Do we need a qInfo() message if the config is empty? Or if some of the settings are missing? Maybe introduce
 *       some kind of verbosity level?
 * @todo Tests: Add compile tests for this class. */

template<SettingTraitConcept... Traits>
class SettingsRegistryTemplate : public SettingsSourceTemplate<SettingsRegistryTemplate<Traits...>, Traits...>
{
    using _Base = SettingsSourceTemplate<SettingsRegistryTemplate<Traits...>, Traits...>;

    Q_DISABLE_COPY_MOVE(SettingsRegistryTemplate)

    static_assert(sizeof...(Traits) > 0, "Empty SettingsRegistries are not supported.");

public:
    using Backend = _Base::Backend;

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND
    /*! @brief Constructs the registry with an internally created AppSettings backend and loads all settings.
     * @note This constructor is available only when `DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND` is not defined. */
    SettingsRegistryTemplate() :
        _Base{new _Base::Backend}
    { _loadSettingsImpl(); }
#else
    /*! @brief Constructs the registry with the supplied custom backend and loads all settings.
     *  @param backend Backend object. Must not be nullptr.
     * @note The registry takes ownership of @p backend.
     * @note This constructor is available only when DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND is defined. */
    explicit SettingsRegistryTemplate(AbstractSettingsBackend* backend) :
        _Base{backend}
    { Q_ASSERT_X(backend, Q_FUNC_INFO, "Backend must not be nullptr." ); _loadSettingsImpl(); }
#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND

    /*! @brief Destructor. Will delete backend. */
    ~SettingsRegistryTemplate() { delete this->backend(); }

    /*! @brief Enables or disables persistence of setting changes through the underlying backend.
     *  @param arg If `true`, setting changes are forwarded to persistent storage.
     *             If `false`, setting changes are applied in memory but are not persisted.
     *  @details Controls persistence by enabling or disabling write operations through the underlying backend.
     *           Disabling persistence does not prevent in-memory setting updates or change notifications.
     *
     * @note Re-enabling persistence does not automatically synchronize setting values modified while
     *       persistence was disabled.
     * @note This function is available only when the backend satisfies @ref SettingsBackend::SupportsWriteControl.
     * @pre The underlying settings backend must be valid.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    void setPersistenceEnabled(bool arg) requires(SettingsBackend::SupportsWriteControl<Backend>) {
        Q_ASSERT(this->backend());
        this->backend()->setWritesEnabled(arg);
    }

    /*! @brief Returns whether persistence of setting changes is enabled.
     *  @return `true` if write operations through the underlying backend are enabled; `false` otherwise.
     * @note The returned value represents the current backend write-enable state. It does not indicate
     *       whether all in-memory setting values have been persisted successfully.
     * @note This function is available only when the backend satisfies @ref SettingsBackend::SupportsWriteControl.
     * @pre The underlying settings backend must be valid.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    [[nodiscard]] bool persistenceEnabled() const requires(SettingsBackend::SupportsWriteControl<Backend>) {
        Q_ASSERT(this->backend());
        return this->backend()->writesEnabled();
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
        (std::get<SettingStorageTemplate<Traits>>(m_settings).set(SettingTraitSerializerTemplate<Traits>::template load<Backend>(this->backend())), ...);
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSREGISTRYTEMPLATE_H
