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

#ifndef SETTINGSBUNDLETEMPLATE_H
#define SETTINGSBUNDLETEMPLATE_H

#include <tuple>

#include <QDebug>

#include "draupnir/settings_registry/core/SettingsSourceTemplate.h"

namespace Draupnir::Settings
{

/*! @class SettingsBundleTemplate draupnir/settings_registry/core/SettingsBundleTemplate.h
 *  @ingroup SettingsRegistry
 *  @brief Non-owning typed view over a subset of settings.
 *  @tparam SettingTraits Setting traits represented by this bundle.
 *  @details SettingsBundleTemplate groups pointers to @ref Draupnir::Settings::SettingStorageTemplate instances associated with
 *           the specified setting traits and provides type-safe access to their values.
 *
 *           A populated bundle contains:
 *           - A non-owning pointer to the configured settings backend;
 *           - Non-owning pointers to SettingStorageTemplate instances for each trait in SettingTraits...
 *
 *           The bundle provides:
 *           - Type-safe value access and modification;
 *           - Persistence through SettingTraitSerializerTemplate;
 *           - Change notification subscriptions;
 *           - Compile-time trait membership and compatibility checks;
 *           - Runtime validity checks;
 *           - Debug printing of contained settings.
 *
 *           SettingsBundleTemplate does not own either the backend or the setting storages. Their lifetime must therefore exceed
 *           the lifetime of operations performed through the bundle.
 *
 * @todo Feature: Throw compile-time error in case when there are duplicates within Traits... pack.
 * @todo Feature: Add interface for partial updating of the settings. E.g. when the setting has sth like QStringList type -
 *       not replace the variable, but use append method and than write to the backend.
 * @todo Feature: Add some kind of detection mechanism (mostly for the debug builds) of SettingsRegistryTemplate deletion
 * @todo Tests: Add compile tests for this class. */

template<SettingTraitConcept... SettingTraits>
class SettingsBundleTemplate :
    public SettingsSourceTemplate<
        SettingsBundleTemplate<SettingTraits...>,
        SettingTraits...
    >
{
    using _Base = SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>;

public:
    /*! @brief Default constructor. Creates an uninitialized (invalid) bundle. Internally, all pointers are set to nullptr.
     * @note Backend pointer is nullptr and working with such bundle will result in Q_ASSERT in Debug or UB in release. */
    SettingsBundleTemplate() :
        SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>{nullptr},
        m_settingTemplatePtrTuple{ (static_cast<SettingStorageTemplate<SettingTraits>*>(nullptr))... }
    {}

protected:
    template<class, SettingTraitConcept...>
    friend class SettingsSourceTemplate;

    /*! @brief Constructor. Called by SettingsRegistry when initializing the bundle.
     *  @param settings Pointer to the shared backend.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    SettingsBundleTemplate(typename _Base::Backend* backend) :
        SettingsSourceTemplate<SettingsBundleTemplate<SettingTraits...>, SettingTraits...>{backend},
        m_settingTemplatePtrTuple{ (static_cast<SettingStorageTemplate<SettingTraits>*>(nullptr))... }
    {}

    /*! @brief Registers a setting by pointer (called by SettingsRegistry).
     *  @tparam Trait Must be a trait declared in this bundle.
     *  @param setting Pointer to SettingTemplate<Trait> owned by SettingsRegistry.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<SettingTraitConcept Trait>
    void registerSetting(SettingStorageTemplate<Trait>* setting) {
        static_assert(this->template contains<Trait>(), "Specified Trait is not contained within this SettingBundle.");
        Q_ASSERT_X(setting, Q_FUNC_INFO, "setting == nullptr");
        std::get<SettingStorageTemplate<Trait>*>(m_settingTemplatePtrTuple) = setting;
    }

    template<SettingTraitConcept Trait, class Self>
    draupnir::utils::copy_const_from_t<Self, SettingStorageTemplate<Trait>>* getSettingStorageImpl(this Self&& self) {
        return std::get<SettingStorageTemplate<Trait>*>(self.m_settingTemplatePtrTuple);
    }

private:
    /*! @brief Tuple of non-owning pointers to AbstractSetting<Trait> for each registered trait. */
    std::tuple<SettingStorageTemplate<SettingTraits>*...> m_settingTemplatePtrTuple;
};

/*! @class SettingsBundleTemplate<> draupnir/settings_registry/core/SettingsBundleTemplate.h
 *  @brief Specialization for an empty bundle.
 *  @details Represents a bundle with no traits. Used as a placeholder or when a module does not require any settings.
 * @note All queries resolve as follows:
 *       - contains<Trait>() -> false;
 *       - isEmpty() -> true;
 *       - canBePopulatedFrom<Registry>() -> false.
 * @todo User-Friendliness: Add other methods from SettingsBundler here. */

template<>
class SettingsBundleTemplate<>
{
public:
    /*! @brief Checks at compile time whether the bundle contains the given trait.
     *  @tparam Trait A trait to check.
     *  @return always returns false for the empty specialization. */
    template<SettingTraitConcept Trait>
    static constexpr bool contains() { return false; }

    /*! @brief Returns whether the bundle is empty.
     *  @return Always false for general template. Specialization SettingsBundle<> returns true. */
    static constexpr bool isEmpty() { return true; }

    SettingsBundleTemplate() = default;

    /*! @brief Compile-time check: can this bundle be populated from the given SettingsRegistry?
     *  @tparam ignored. Empty bundles can not be populated.
     *  @return false always.
     * @todo Important: As other `loadSettings`-related methods this needs to be standartized. */
    template<class SettingsSource>
    static constexpr bool canBeFullyPopulatedFrom() { return false; }

protected:
    friend class SettingsBundleTemplateTest;

    template<SettingTraitConcept...>
    friend class SettingsRegistryTemplate;

    SettingsBundleTemplate(void*) {};
};

} // namespace Draupnir::Settings

#endif // SETTINGSBUNDLETEMPLATE_H
