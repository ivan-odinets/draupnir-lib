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

#include <tuple>

#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"

namespace Draupnir::Settings
{

/*! @class SettingsBundleTemplate draupnir/qt_settings_registry/core/SettingsBundleTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Non-owning typed view over a fixed set of settings.
 *  @tparam SettingTraits Setting traits represented by this bundle.
 *
 *  @details SettingsBundleTemplate groups non-owning pointers to @ref Draupnir::Settings::SettingStorageTemplate instances
 *           associated with `SettingTraits...` and provides type-safe access to the represented settings.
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
 *           @ref SettingsBundleTemplate does not own either the backend or the setting storages. Their lifetime must
 *           therefore cover all operations performed through the bundle.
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
    /*! @brief Constructs an uninitialized bundle.
     *  @details The backend pointer and all setting-storage pointers are initialized to `nullptr`.
     * @note The bundle remains invalid until replaced or initialized through the internal SettingsRegistry infrastructure.
     *       Operations requiring a valid settings source must not be performed on such a bundle. */
    SettingsBundleTemplate() :
        SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>{nullptr},
        m_settingTemplatePtrTuple{ (static_cast<SettingStorageTemplate<SettingTraits>*>(nullptr))... }
    {}

protected:
    template<class, SettingTraitConcept...>
    friend class SettingsSourceTemplate;

    /*! @brief Constructs a fully populated bundle from another settings source.
     *  @tparam SettingsSource Settings source type used to populate this bundle.
     *  @param source Non-owning pointer to the source providing the backend and setting storages.
     *  @details The bundle reuses the backend associated with `source` and obtains a non-owning pointer to the
     *           @ref SettingStorageTemplate instance corresponding to every setting trait represented by this bundle.
     *
     *           After successful construction, the bundle is fully populated and can immediately be used for settings access.
     *
     *           `SettingsSource` must satisfy @ref SettingsSourceConcept and provide storage for every trait in
     *           `SettingTraits...`.
     * @note Neither the backend nor the setting storages are owned by this bundle. Their lifetime must cover all operations
     *       performed through the constructed bundle.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<Draupnir::Settings::SettingsSourceConcept SettingsSource>
    SettingsBundleTemplate(SettingsSource* source) :
        SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>{source->backend()},
        m_settingTemplatePtrTuple{ source->template getSettingStorage<SettingTraits>()... }
    {}

    /*! @brief Returns the setting storage associated with the specified trait.
     *  @tparam Trait Setting trait whose storage should be retrieved.
     *  @tparam Self Deduced object type used to propagate constness.
     *  @param self Bundle instance from which the storage is retrieved.
     *  @return Non-owning pointer to the corresponding @ref SettingStorageTemplate.
     * @note Constness of the returned storage is propagated from `self`. */
    template<SettingTraitConcept Trait, class Self>
    draupnir::utils::copy_const_from_t<Self, SettingStorageTemplate<Trait>>* getSettingStorageImpl(this Self&& self) {
        return std::get<SettingStorageTemplate<Trait>*>(self.m_settingTemplatePtrTuple);
    }

private:
    /*! @brief Tuple containing non-owning pointers to setting storages for all traits represented by this bundle. */
    std::tuple<SettingStorageTemplate<SettingTraits>*...> m_settingTemplatePtrTuple;
};

/*! @class SettingsBundleTemplate<> draupnir/qt_settings_registry/core/SettingsBundleTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Specialization representing an empty settings bundle.
 *
 *  @details This specialization represents a component that declares no settings.
 *
 *           It contains no setting traits, cannot be populated from another settings source, has no backend, and intentionally
 *           provides no usable setting access or modification operations.
 *
 *           The specialization primarily serves as a compile-time placeholder allowing APIs to represent the absence of
 *           settings without requiring a separate type.
 *
 * @note Queries on the empty bundle resolve as follows:
 *       - `traitCount()` returns `0`;
 *       - `contains<Trait>()` returns `false`;
 *       - `isEmpty()` returns `true`;
 *       - `canBeFullyPopulatedFrom<SettingsSource>()` returns `false`;
 *       - `isValid()` returns `false`;
 *       - `hasBackend()` returns `false`;
 *       - `backend()` returns `nullptr`. */

template<>
class SettingsBundleTemplate<>
{
public:
    /*! @typedef Backend
     *  @brief Backend type used by SettingsRegistry settings sources. */
    using Backend = typename SettingsSourceTemplate<SettingsBundleTemplate<>>::Backend;

    /*! @brief Returns the number of setting traits represented by this bundle.
     *  @return Always `0`. */
    [[nodiscard]] static constexpr std::size_t traitCount() { return 0; }

    /*! @brief Checks whether the bundle contains a specified setting trait.
     *  @tparam Trait Setting trait to check.
     *  @return Always `false`. */
    template<SettingTraitConcept Trait>
    static constexpr bool contains() { return false; }

    /*! @brief Checks whether the bundle is empty.
     *  @return Always `true`. */
    static constexpr bool isEmpty() { return true; }

    /*! @brief Constructs an empty settings bundle. */
    SettingsBundleTemplate() = default;

    /*! @brief Checks whether the empty bundle can be fully populated from a settings source.
     *  @tparam SettingsSource Settings source type to inspect.
     *  @return Always `false`, because the empty bundle contains no settings to populate. */
    template<SettingsSourceConcept SettingsSource>
    static constexpr bool canBeFullyPopulatedFrom() { return false; }

    /*! @brief Checks whether the empty bundle is fully usable as a settings source.
     *  @return Always `false`. */
    [[nodiscard]] bool isValid() const { return false; }

    /*! @brief Checks whether the empty bundle has a bound backend.
     *  @return Always `false`. */
    [[nodiscard]] bool hasBackend() const { return false; }

    /*! @brief Returns the backend associated with this bundle.
     *  @return Always `nullptr`.
     * @note Constness of the returned backend pointer is propagated from the bundle object. */
    template<class Self>
    [[nodiscard]] draupnir::utils::copy_const_from_t<Self, Backend>* backend(this Self&&) { return nullptr; }

    /*! @brief Disabled bundle-extraction interface for the empty specialization.
     *  @tparam Bundle Requested settings bundle type.
     * @note Calling this method is a compile-time error because an empty bundle cannot provide any settings. */
    template<SettingsBundleConcept Bundle>
    [[nodiscard]] Bundle getSettingsBundle() {
        static_assert(false, "Calling of getSettingsBundle() method is not allowed for the empty SettingsBundleTemplate.");
        std::unreachable();
    }

    /*! @brief Disabled trait-subset extraction interface for the empty specialization.
     *  @tparam SubsetOfTraits Requested setting traits.
     * @note Calling this method is a compile-time error because an empty bundle contains no setting traits. */
    template<SettingTraitConcept... SubsetOfTraits>
    [[nodiscard]] SettingsBundleTemplate<SubsetOfTraits...> getSettingsBundle() {
        static_assert(false, "Calling of getSettingsBundleForTraits() method is not allowed for the empty SettingsBundleTemplate.");
        std::unreachable();
    };

    /*! @brief Disabled value-access interface for the empty specialization.
     *  @tparam Trait Setting trait whose value would be requested.
     * @note Calling this method is a compile-time error because an empty bundle contains no setting values. */
    template<SettingTraitConcept Trait>
    [[nodiscard]] auto get() const -> decltype(std::declval<SettingStorageTemplate<Trait>*>()->get()) {
        static_assert(false, "Calling of get() method is not allowed for the empty SettingsBundleTemplate.");
        std::unreachable();
    }

    /*! @brief Disabled value-modification interface for the empty specialization.
     *  @tparam Trait Setting trait whose value would be modified.
     * @note Calling this method is a compile-time error because an empty bundle contains no setting values. */
    template<SettingTraitConcept Trait>
    void set(const typename Trait::Value&) {
        static_assert(false, "Calling of set() method is not allowed for the empty SettingsBundleTemplate.");
        std::unreachable();
    }

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
    /*! @brief Disabled change-subscription interface for the empty specialization.
     *  @tparam Trait Setting trait whose changes would be observed.
     *  @tparam F Callback type.
     * @note Calling this method is a compile-time error because an empty bundle contains no setting storages. */
    template<SettingTraitConcept Trait, class F>
        requires std::invocable<F&, decltype(std::declval<const SettingStorageTemplate<Trait>&>().get())>
    QMetaObject::Connection onChanged(F&&) {
        static_assert(false, "Calling of onChanged() method is not allowed for the empty SettingsBundleTemplate.");
        std::unreachable();
    }

    /*! @brief Disabled QObject-member change-subscription interface for the empty specialization.
     *  @tparam Trait Setting trait whose changes would be observed.
     *  @tparam Target QObject-derived receiver type.
     *  @tparam Method Receiver method type.
     * @note Calling this method is a compile-time error because an empty bundle contains no setting storages. */
    template<SettingTraitConcept Trait, class Target, class Method>
    QMetaObject::Connection onChanged(Target*, Method) requires(
        std::derived_from<Target, QObject> &&
        std::invocable<Method, Target*, typename Trait::Value>
    ) {
        static_assert(false, "Calling of onChanged() method is not allowed for the empty SettingsBundleTemplate.");
        std::unreachable();
    }

#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES

protected:
    friend class SettingsBundleTemplateTest;

    template<SettingTraitConcept...>
    friend class SettingsRegistryTemplate;

    /*! @brief Internal constructor used by SettingsRegistry infrastructure for the empty specialization. */
    SettingsBundleTemplate(void*) {};
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSBUNDLETEMPLATE_H
