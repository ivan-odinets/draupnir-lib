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

#ifndef FIXEDTABWIDGETTEMPLATE_H
#define FIXEDTABWIDGETTEMPLATE_H

#include "draupnir/ui_bricks/widgets/components/AbstractFixedTabWidget.h"

#include <QAction>

#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"
#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"
#include "draupnir/ui_bricks/widgets/core/WidgetEntryContainerTemplate.h"
#include "draupnir/utils/meta/transformations/filter_if.h"
#include "draupnir/utils/meta/extractors/get_type_by_index_or_void.h"

namespace Draupnir::Ui
{

/*! @class FixedTabWidgetTemplate draupnir/ui/widgets/FixedTabWidgetTemplate.h
 *  @ingroup UiBricks
 *  @brief Fixed tab widget configured through setting and named widget traits.
 *  @tparam Arguments Compile-time configuration arguments consisting of an optional primitive setting trait and named widget traits
 *          describing tabs.
 *
 *  @details `FixedTabWidgetTemplate` builds a fixed set of tabs from arguments satisfying @ref Draupnir::Ui::NamedWidgetTraitConcept.
 *           Each widget trait provides the widget type and its user-facing display name, and may additionally provide a tooltip through
 *           @ref Draupnir::Ui::NamedWidgetWithTooltipTraitConcept.
 *
 *           The argument list may additionally contain at most one primitive setting trait. When present, this setting is used to
 *           persist and restore the current tab index.
 *
 *           All contained widgets are default-constructed during construction and are managed through
 *           @ref Draupnir::Ui::WidgetTraitContainerTemplate.
 *
 *           Settings required by nested widgets are aggregated into @ref SettingsBundle. Calling @ref loadSettings
 *           propagates the supplied settings source to contained widgets exposing a compatible `loadSettings()` method. */

template<class... Arguments>
class FixedTabWidgetTemplate final : public AbstractFixedTabWidget
{
    template<Draupnir::Settings::SettingTraitConcept... SettingTraits>
    struct SettingTraitsExtractorTemplate {
        static_assert(sizeof...(SettingTraits) <= 1,
            "FixedTabWidgetTemplate accepts at most one setting trait for storing the current tab index.");
        using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<SettingTraits...>;
        using MaybeIndexSettingTrait = draupnir::utils::get_type_by_index_or_void_t<0, SettingTraits...>;
    };

    using SettingTraitsExtractor = draupnir::utils::filter_if<
        Draupnir::Settings::PrimitiveSettingTraitConceptAdapter, Arguments...
    >::template to_container<SettingTraitsExtractorTemplate>;

    using InternalSettingsBundle = SettingTraitsExtractor::SettingsBundle;
    using MaybeIndexSettingTrait = SettingTraitsExtractor::MaybeIndexSettingTrait;

    using WidgetEntryContainer = draupnir::utils::filter_if<
        NamedWidgetEntryConceptAdapter, Arguments...
    >::template to_container<WidgetTraitContainerTemplate>;

public:
    /*! @brief Aggregated SettingsBundleTemplate for settings being used within this widget and widgets for its tabs. */
    using SettingsBundle = typename Draupnir::Settings::SettingsTraitsConcatenator<
        InternalSettingsBundle,
        typename WidgetEntryContainer::SettingsBundle
    >::toSettingsBundle;

    /*! @brief Constructs tab widgets from default constructors.
     *  @param parent Optional parent widget. */
    explicit FixedTabWidgetTemplate(QWidget* parent = nullptr) :
        AbstractFixedTabWidget{parent}
    {
        m_widgets.forEachUiElement(
            [this]<NamedWidgetEntryConcept TabTrait, class Widget>(Widget* widget) {
                const int tabIndex = this->addTab(widget, TabTrait::displayName());
                if constexpr (NamedWidgetWithTooltipEntryConcept<TabTrait>)
                    QTabWidget::setTabToolTip(tabIndex, TabTrait::tooltip());
            }
        );
    }

    /*! @brief Destroys the widget and persists the current tab index when an internal index setting is configured.
     *  @details If an internal setting trait was supplied, the current tab index is written to the previously loaded
     *           internal settings bundle.
     *  @pre When an internal index setting is configured, @ref loadSettings must have been called before destruction.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    virtual ~FixedTabWidgetTemplate() override final {
        if constexpr (!InternalSettingsBundle::isEmpty()) {
            Q_ASSERT_X(m_settings.isValid(), Q_FUNC_INFO, "FixedTabWidgetTemplate::loadSettings method must have been called before.");
            m_settings.template set<MaybeIndexSettingTrait>(this->currentIndex());
        }
    }

    /*! @brief Loads settings used by this widget and propagates settings loading to nested widgets.
     *  @tparam SettingsRegistry Settings source type used to populate required settings bundles.
     *  @param registry Pointer to the settings source.
     *  @details If an internal index setting trait is configured, restores the current tab index from it. Afterwards, the supplied
     *           settings source is propagated to contained widgets satisfying @ref Draupnir::Settings::CanLoadSettingsFrom.
     *
     *           The complete settings requirements of this widget and its nested widgets are exposed through @ref SettingsBundle and
     *           checked at compile time against the supplied settings source.
     * @pre `registry` must not be `nullptr`.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro.
     * @todo Important: Add handling of indexes out of range. */
    template<Draupnir::Settings::SettingsSourceConcept SettingsRegistry>
    void loadSettings(SettingsRegistry* registry) requires(!SettingsBundle::isEmpty()) {
        static_assert(SettingsBundle::template canBeFullyPopulatedFrom<SettingsRegistry>(),
            "Provided SettingsRegistry can not populate the SettingsBundle.");
        Q_ASSERT_X(registry, Q_FUNC_INFO, "Specified SettingsRegistry* pointer is nullptr");

        if constexpr (!InternalSettingsBundle::isEmpty()) {
            Q_ASSERT_X(!m_settings.isValid(), Q_FUNC_INFO, "This method must be called only once.");
            m_settings = registry->template getSettingsBundle<InternalSettingsBundle>();
            setCurrentIndex(m_settings.template get<MaybeIndexSettingTrait>());
        }

        if constexpr (Draupnir::Settings::Availability::HasLoadableSettings<WidgetEntryContainer>)
            m_widgets.template loadSettings<SettingsRegistry>(registry);
    }

    /*! @brief Returns the widget stored at the specified tab index.
     *  @tparam Index Zero-based compile-time index of the requested widget.
     *  @tparam Self Deduced object type used to propagate constness to the returned widget pointer.
     *  @return Pointer to the widget stored at `Index`.
     * @pre `Index` must be smaller than the number of configured widget traits. */
    template<std::size_t Index, class Self>
    auto getWidget(this Self&& self) {
        static_assert(Index < WidgetEntryContainer::entriesCount(), "Specified widget index is out of range.");
        return self.m_widgets.template getUiElement<Index>();
    }

    /*! @brief Returns the widget associated with the specified tab trait.
     *  @tparam TabTrait Named widget trait identifying the requested tab widget.
     *  @tparam Self Deduced object type used to propagate constness to the returned widget pointer.
     *  @return Pointer to the widget associated with `TabTrait`.
     * @pre `TabEntry` must be contained in @ref WidgetTraitContainer. */
    template<NamedWidgetEntryConcept TabEntry, class Self>
    auto getWidget(this Self&& self) {
        static_assert(WidgetEntryContainer::template contains<TabEntry>());
        return self.m_widgets.template getUiElement<TabEntry>();
    }

private:
    [[no_unique_address]] InternalSettingsBundle m_settings;
    WidgetEntryContainer m_widgets;

    void _retranslateUi() override final {
        m_widgets.forEachUiElement(
            [this]<NamedWidgetEntryConcept  TabEntry, class Widget>(Widget*) {
                constexpr std::size_t Index = WidgetEntryContainer::template indexOf<TabEntry>();
                QTabWidget::setTabText(Index, TabEntry::displayName());

                if constexpr (NamedWidgetWithTooltipEntryConcept<TabEntry>)
                    QTabWidget::setTabToolTip(Index, TabEntry::tooltip());
            }
        );
    }
};

} // namespace Draupnir::Ui

#endif // FIXEDTABWIDGETTEMPLATE_H
