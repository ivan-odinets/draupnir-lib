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

#ifndef FEATUREDWINDOWTEMPLATE_H
#define FEATUREDWINDOWTEMPLATE_H

class QEvent;
class QCloseEvent;

#include "draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h"
#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"
#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"
#include "draupnir/ui_bricks/concepts/WindowFeatureHookConcepts.h"
#include "draupnir/ui_bricks/features/windows/MinimizableOnCloseTemplate.h"
#include "draupnir/ui_bricks/features/windows/MinimizableToTrayBaseTemplate.h"
#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation_present.h"
#include "draupnir/utils/meta/extractors/templates/get_first_tp_instantiation.h"

namespace Draupnir::Ui
{

/*! @class FeaturedWindowTemplate
 *  @brief This is a class
 * @todo Refractor showing / hiding of the window in a better manner. */

template<class BaseClass, class... WindowFeatures>
class FeaturedWindowTemplate : public BaseClass
{
    using _ThisType = FeaturedWindowTemplate<BaseClass, WindowFeatures...>;

    using _StatefullFeatureTuple = std::tuple<WindowFeatures...>;

public:
    using Base = BaseClass;

    using SettingsBundle = typename Draupnir::Settings::SettingsTraitsConcatenator<
        WindowFeatures...
    >::toSettingsBundle;

    template<class Feature>
    static constexpr bool isFeaturePresent() { return draupnir::utils::is_one_of_v<Feature, WindowFeatures...>; }

    template<template<class...> class FeatureTemplate>
    static constexpr bool isFeaturePresent() {
        return draupnir::utils::is_tp_instantiation_present_v<FeatureTemplate, WindowFeatures...>;
    }

    ~FeaturedWindowTemplate() override {
        _onDestructionImpl<WindowFeatures...>();
    }

    /*! @brief This is a method
     * @todo Add loading of settings to the MenuBar.
     * @todo As other `loadSettings`-methods this needs to be standartized. */
    template<Draupnir::Settings::SettingsSourceConcept SettingsSource>
    void loadSettings(SettingsSource* source) requires(!SettingsBundle::isEmpty()) {
        static_assert(SettingsBundle::template canBeFullyPopulatedFrom<SettingsSource>(),
            "SettingsSource specified can not populate the SettingsBundle within this MainWindowTemplate.");;
        Q_ASSERT_X(source, Q_FUNC_INFO, "SettingsSource* pointer specified is nullptr.");

        _loadFeaturesSettings<SettingsSource, WindowFeatures...>(source);
    }

    template<template<class...> class FeatureTemplate>
    using getFeatureTemplateInstantiation = draupnir::utils::get_first_tp_instantiation_t<FeatureTemplate, WindowFeatures...>;

    template<template<class...> class FeatureTemplate>
    auto& getFeatureTemplate() {
        return std::get<getFeatureTemplateInstantiation<FeatureTemplate>>(m_statefullFeatures);
    }

    template<class Feature>
    auto& getFeature() {
        return std::get<Feature>(m_statefullFeatures);
    }

    [[nodiscard]] bool minimizeOnClose() requires(
        draupnir::utils::is_tp_instantiation_present_v<Features::MinimizableOnCloseTemplate>
    ) {
        return getFeatureTemplate<Features::MinimizableOnCloseTemplate>().minimizeOnClose();
    }

    void setMinimizeOnClose(bool state) requires(
        draupnir::utils::is_tp_instantiation_present_v<Features::MinimizableOnCloseTemplate>
    ) {
        getFeatureTemplate<Features::MinimizableOnCloseTemplate>().setMinimizeOnClose(state);
    }

    [[nodiscard]] bool minimizeToTray() requires(
        draupnir::utils::is_tp_instantiation_present_v<Features::MinimizableToTrayBaseTemplate, WindowFeatures...>
    ) {
        return getFeatureTemplate<Features::MinimizableToTrayBaseTemplate>().minimizeToTray();
    }

    void setMinimizeToTray(bool state) requires(
        draupnir::utils::is_tp_instantiation_present_v<Features::MinimizableToTrayBaseTemplate, WindowFeatures...>
    ) {
        return getFeatureTemplate<Features::MinimizableToTrayBaseTemplate>().setMinimizeToTray(state);
    }

protected:
    FeaturedWindowTemplate(QWidget* parent = nullptr) :
        BaseClass{parent}
    {
        _onConstructionImpl<WindowFeatures...>();
    }

    void changeEvent(QEvent* event) override {
        if (_onChangeEventImpl<WindowFeatures...>(event) == Features::FeatureBase::Intercepted)
            return;

        BaseClass::changeEvent(event);
    };

    void closeEvent(QCloseEvent* event) override {
        if (_onCloseEventImpl<WindowFeatures...>(event) == Features::FeatureBase::Intercepted) {
            return;
        }

        BaseClass::closeEvent(event);
    }

private:
    _StatefullFeatureTuple m_statefullFeatures;

    template<class First, class... Rest>
    void _onConstructionImpl() {
        if constexpr (Draupnir::Ui::Features::HasOnConstructionHook<First, _ThisType>)
            std::get<First>(m_statefullFeatures).onConstruction(this);

        if constexpr (sizeof...(Rest) > 0)
            _onConstructionImpl<Rest...>();
    }

    template<class First, class... Rest>
    void _onDestructionImpl() {
        if constexpr (Draupnir::Ui::Features::HasOnDestructionHook<First, _ThisType>)
            std::get<First>(m_statefullFeatures).onDestruction(this);

        if constexpr (sizeof...(Rest) > 0)
            _onDestructionImpl<Rest...>();
    }

    template<Draupnir::Settings::SettingsSourceConcept SettingsSource, class First, class... Rest>
    void _loadFeaturesSettings(SettingsSource* source) {
        if constexpr (Draupnir::Settings::Availability::HasLoadableSettings<First>)
            std::get<First>(m_statefullFeatures).template loadSettings<SettingsSource>(source);

        if constexpr (Features::HasOnSettingsLoadedHook<First,_ThisType>)
            std::get<First>(m_statefullFeatures).template onSettingsLoaded<_ThisType>(this);

        if constexpr (sizeof...(Rest) > 0)
            _loadFeaturesSettings<SettingsSource, Rest...>(source);
    }

    template<class First, class... Rest>
    Features::FeatureBase::HookResult _onChangeEventImpl(QEvent* event) {
        if constexpr (Features::HasOnChangeEventHook<First,_ThisType>) {
            const auto result = std::get<First>(m_statefullFeatures).template onChangeEvent<_ThisType>(this, event);
            if (result == Features::FeatureBase::Intercepted)
                return Features::FeatureBase::Intercepted;
        }

        if constexpr (sizeof...(Rest) > 0) {
            return _onChangeEventImpl<Rest...>(event);
        } else {
            return Features::FeatureBase::Continue;
        }
    }

    template<class First, class... Rest>
    Features::FeatureBase::HookResult _onCloseEventImpl(QCloseEvent* event) {
        if constexpr (Features::HasOnCloseEventHook<First,_ThisType>) {
            const auto result = std::get<First>(m_statefullFeatures).template onCloseEvent<_ThisType>(this, event);
            if (result == Features::FeatureBase::Intercepted)
                return Features::FeatureBase::Intercepted;
        }

        if constexpr (sizeof...(Rest) > 0) {
            return _onCloseEventImpl<Rest...>(event);
        } else {
            return Features::FeatureBase::Continue;
        }
    }
};

};

#endif // FEATUREDWINDOWTEMPLATE_H
