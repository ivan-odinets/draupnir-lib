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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSBUNDLETEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSBUNDLETEMPLATE_H

#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"
#include "draupnir/utils/meta/macro/compile_time_class.h"

namespace Draupnir::Settings
{

/*! @class SettingsBundleTemplate draupnir/qt_settings_registry/core/SettingsBundleTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Non-owning typed view over a fixed set of settings.
 *  @tparam SettingTraits Setting traits represented by this bundle.
 *
 *  @details SettingsBundleTemplate provides type-safe access to setting storages associated with
 *           `SettingTraits...` without owning either the setting storages or the settings backend.
 *
 *           A populated bundle contains:
 *           - a non-owning pointer to the configured settings backend;
 *           - non-owning pointers to @ref Draupnir::Settings::SettingStorageTemplate instances for every represented
 *             setting trait.
 *
 *           Through @ref Draupnir::Settings::SettingsSourceTemplate, the bundle provides:
 *           - type-safe value access and modification;
 *           - persistence through the configured settings backend;
 *           - change notification subscriptions when setting-update notifications are enabled;
 *           - compile-time trait membership and source-compatibility checks;
 *           - runtime validity checks;
 *           - creation of further bundle views over subsets of the represented settings.
 *
 *           Copying or moving a settings bundle copies or moves its non-owning references to the underlying
 *           settings infrastructure. It does not copy, move or reload the represented setting values.
 *           Multiple bundles may therefore provide access to the same setting storages.
 *
 *           A non-empty bundle may be default-constructed into an invalid state and subsequently assigned
 *           a populated bundle obtained from a compatible settings source.
 *
 *           The empty specialization, @ref SettingsBundleTemplate<>, is a compile-time-only type representing
 *           an empty set of setting traits. Unlike non-empty bundles, it cannot be instantiated at runtime.
 *
 * @warning The underlying settings backend and setting storages must remain valid for as long as they are accessed
 *          through this bundle. The bundle does not track their lifetime.
 *
 * @see SettingsSourceTemplate, SettingsRegistryTemplate
 *
 * @todo Feature: Add interface for partial updating of the settings. E.g. when the setting has sth like QStringList type -
 *       not replace the variable, but use append method and than write to the backend.
 * @todo Feature: Add some kind of detection mechanism (mostly for the debug builds) of SettingsRegistryTemplate deletion
 * @todo Tests: Add compile tests for this class. */

template<SettingTraitConcept... SettingTraits>
class SettingsBundleTemplate :
    public SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>
{
    using _Base = SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>;

public:
    /*! @brief Constructs an uninitialized settings bundle.
     *  @details The backend pointer and all setting-storage pointers are initialized to `nullptr`.
     *
     *           The resulting bundle does not provide access to any setting values until it is assigned
     *           a populated bundle obtained from a compatible settings source.
     * @warning Operations requiring a valid settings source must not be performed on an uninitialized bundle. */
    SettingsBundleTemplate() :
        SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>{nullptr},
        m_settingStorages{ (static_cast<SettingStorageTemplate<SettingTraits>*>(nullptr))... }
    {}

protected:
    template<class, SettingTraitConcept...>
    friend class SettingsSourceTemplate;

    /*! @brief Constructs a populated settings bundle from another settings source.
     *  @tparam SettingsSource Settings source type satisfying @ref SettingsSourceConcept.
     *  @param source Non-owning pointer to the source providing the backend and setting storages.
     *  @details The bundle reuses the backend associated with `source` and obtains a non-owning pointer to the
     *           @ref SettingStorageTemplate instance corresponding to every setting trait in `SettingTraits...`.
     *
     *           No setting values are copied, loaded from persistent storage or otherwise modified during construction.
     *           The resulting bundle provides access to the same underlying setting storages as the supplied source.
     *
     *           This constructor is intended for use by the bundle-extraction infrastructure provided by
     *           @ref SettingsSourceTemplate.
     *
     * @pre `source` must not be `nullptr`.
     * @pre The supplied settings source must be valid.
     * @pre All setting traits represented by this bundle must be available in `SettingsSource`.
     * @note The supplied settings source itself is not retained by the constructed bundle. Only its backend and
     *       setting-storage pointers are retained.
     * @warning Neither the backend nor the setting storages are owned by this bundle. They must remain valid
     *          for as long as they are accessed through the constructed bundle.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<Draupnir::Settings::SettingsSourceConcept SettingsSource>
    SettingsBundleTemplate(SettingsSource* source) :
        SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>{source->backend()},
        m_settingStorages{ source->template getSettingStorage<SettingTraits>()... }
    {}

    /*! @brief Returns the stored pointer to the setting storage associated with the specified trait.
     *  @tparam Trait Setting trait whose storage should be retrieved. Must belong to `SettingTraits...`.
     *  @tparam Self Deduced object type used to propagate constness.
     *  @param self Bundle instance from which the storage pointer is retrieved.
     *  @return Non-owning pointer to the corresponding @ref SettingStorageTemplate instance,
     *          or `nullptr` if the bundle has not been populated.
     *
     * @note Constness of the returned storage is propagated from `self`.
     * @note This function does not perform runtime validity checks or access the stored setting value. */
    template<SettingTraitConcept Trait, class Self>
    draupnir::utils::copy_const_from_t<Self, SettingStorageTemplate<Trait>>* getSettingStorageImpl(this Self&& self) {
        return std::get<SettingStorageTemplate<Trait>*>(self.m_settingStorages);
    }

private:
    /*! @brief Tuple containing non-owning pointers to setting storages for all traits represented by this bundle. */
    std::tuple<SettingStorageTemplate<SettingTraits>*...> m_settingStorages;
};

/*! @class SettingsBundleTemplate<> draupnir/qt_settings_registry/core/SettingsBundleTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Compile-time representation of an empty set of setting traits.
 *
 *  @details This specialization represents a settings bundle containing no setting traits.
 *
 *           It is intended exclusively for compile-time use in settings declarations, trait collection,
 *           declaration normalization and other generic settings infrastructure.
 *
 *           Unlike non-empty settings bundles, this specialization:
 *           - cannot be default-constructed;
 *           - cannot be constructed from another settings source;
 *           - stores neither a settings backend pointer nor setting-storage pointers;
 *           - provides no runtime settings access, modification or notification API.
 *
 *           The specialization retains the compile-time metadata interface of non-empty settings bundles,
 *           allowing generic infrastructure to process empty and non-empty sets of setting traits uniformly.
 *
 *           Since the represented set of setting traits is empty, every compatible settings source
 *           trivially provides all of its required setting traits.
 *
 * @note An empty settings bundle is a valid settings bundle type, but cannot represent a runtime settings source.
 * @note Declaring an empty settings bundle does not imply that a component requires settings injection. */

template<>
class SettingsBundleTemplate<>
{
public:
    /*! @brief Prohibits default construction of an empty settings bundle. */
    SettingsBundleTemplate() = delete;

    /*! @brief Explicitly prohibits construction of an empty settings bundle from a settings source.
     *  @details Ensures that attempts to obtain a runtime instance of an empty settings bundle through the
     *           bundle-extraction infrastructure result in a compilation error. */
    SettingsBundleTemplate(void*) = delete;

    /*! @brief Backend type associated with the configured settings infrastructure.
     *  @details Retained for compile-time interface consistency with non-empty settings bundles.
     *           This specialization does not store or provide access to a backend instance. */
    using Backend = typename SettingsSourceTemplate<SettingsBundleTemplate<>>::Backend;

    /*! @brief Returns the number of setting traits represented by this bundle.
     *  @return Always `0`. */
    [[nodiscard]] static constexpr std::size_t traitCount() { return 0; }

    /*! @brief Checks whether the bundle contains a specified setting trait.
     *  @tparam Trait Setting trait to check.
     *  @return Always `false`. */
    template<SettingTraitConcept Trait>
    [[nodiscard]] static constexpr bool contains() { return false; }

    /*! @brief Checks whether the bundle is empty.
     *  @return Always `true`. */
    [[nodiscard]] static constexpr bool isEmpty() { return true; }

    /*! @brief Checks whether all setting traits represented by this bundle are available in the specified settings source.
     *  @tparam SettingsSource Settings source type satisfying @ref SettingsSourceConcept.
     *  @return Always `true`, because this bundle represents an empty set of setting traits.
     * @note This result expresses compile-time trait compatibility only. It does not imply that an empty settings
     *       bundle can be constructed from the supplied settings source or instantiated at runtime. */
    template<SettingsSourceConcept SettingsSource>
    [[nodiscard]] static constexpr bool allTraitsAvailableIn() { return true; }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSBUNDLETEMPLATE_H
