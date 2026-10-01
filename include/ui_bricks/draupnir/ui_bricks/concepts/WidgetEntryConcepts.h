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

#ifndef WIDGETENTRYCONCEPTS_H
#define WIDGETENTRYCONCEPTS_H

#include "draupnir/ui_bricks/concepts/ComponentConcepts.h"
#include "draupnir/ui_bricks/concepts/UiEntryConcepts.h"
#include "draupnir/utils/meta/macro/concept_adapter.h"

class QWidget;

namespace Draupnir::Ui
{

namespace WidgetEntry
{

template<class Candidate>
concept HasSupportedElementType =
    Draupnir::Ui::UiEntry::HasNestedElementType<Candidate> &&
    Draupnir::Ui::Components::WidgetConcept<typename Candidate::ElementType> &&
    requires { typename Candidate::ElementType; };

} // namespace Draupnir::Ui::WidgetEntry

/*! @concept WidgetEntryConcept draupnir/ui_bricks/concepts/WidgetEntryConcepts.h
 *  @ingroup UiBricks
 *  @brief Describes a trait exposing a `QWidget`-derived widget type.
 *  @tparam Candidate Type checked against the widget trait requirements.
 *
 *  @details A type satisfies this concept if it provides a nested `ElementType` type and that type derives from `QWidget`.
 *           This concept represents the minimal contract required by generic UiBricks utilities that operate on
 *           widget traits. */

template<class Candidate>
concept WidgetEntryConcept =
    WidgetEntry::HasSupportedElementType<Candidate> &&
    (UiEntry::HasCreateElementMethod<Candidate> || std::is_default_constructible_v<typename Candidate::ElementType>) &&
    requires { typename Candidate::ElementType; };

/*! @concept NamedWidgetTraitConcept draupnir/ui_bricks/concepts/WidgetTraitConcepts.h
 *  @ingroup UiBricks
 *  @brief Describes a widget trait providing a display name for its widget.
 *  @tparam Candidate Type checked against the named widget trait requirements.
 *
 *  @details Extends @ref Draupnir::Ui::WidgetTraitConcept by requiring a static `displayName()` method returning `QString`.
 *           The display name is intended for user-facing UI elements such as tabs, labels, menus, or other
 *           representations of the associated widget. */

template<class Candidate>
concept NamedWidgetEntryConcept =
    WidgetEntryConcept<Candidate> &&
    UiEntry::HasDisplayNameMethod<Candidate> &&
    requires {
        typename Candidate::ElementType;
        { Candidate::displayName() } -> std::convertible_to<QString>;
    };

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(NamedWidgetEntryConcept, Adapter);

/*! @concept NamedWidgetWithTooltipTraitConcept draupnir/ui_bricks/concepts/WidgetTraitConcepts.h
 *  @ingroup UiBricks
 *  @brief Describes a named widget trait additionally providing a tooltip.
 *  @tparam Candidate Type checked against the tooltip-enabled widget trait requirements.
 *
 *  @details Extends @ref Draupnir::Ui::NamedWidgetTraitConcept by requiring a static `tooltip()` method whose result is convertible
 *           to `QString`. Such traits can be used by UI components that optionally expose tooltip text together with the widget
 *           display name. */

template<class Candidate>
concept NamedWidgetWithTooltipEntryConcept =
    NamedWidgetEntryConcept<Candidate> &&
    UiEntry::HasTooltipMethod<Candidate> &&
    requires {
        typename Candidate::ElementType;
        { Candidate::tooltip() } -> std::convertible_to<QString>;
    };

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(NamedWidgetWithTooltipEntryConcept, Adapter);

}; // namespace Draupnir::Ui

#endif // WIDGETENTRYCONCEPTS_H
