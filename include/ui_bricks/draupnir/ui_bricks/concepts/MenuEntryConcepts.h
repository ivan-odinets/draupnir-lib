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

#ifndef MENUENTRYCONCEPTS_H
#define MENUENTRYCONCEPTS_H

#include <QMenu>

#include "draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h"
#include "draupnir/ui_bricks/concepts/UiEntryConcepts.h"
#include "draupnir/utils/meta/macro/concept_adapter.h"
#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation.h"

namespace Draupnir::Ui
{

template<class...>
class MenuTemplate;

class SeparatorEntry;

/*! @namespace MenuEntry draupnir/ui_bricks/concepts/MenuEntryConcept.h
 *  @ingroup UiBricks
 *  @brief This is concept namespace.
 * @todo Document entities within this namespace. */

namespace MenuEntry
{

template<class Candidate>
concept HasSupportedElementType =
    Draupnir::Ui::UiEntry::HasNestedElementType<Candidate> &&
    requires { typename Candidate::ElementType; } && (
        std::is_base_of_v<QMenu,typename Candidate::ElementType> ||
        std::is_same_v<QAction,typename Candidate::ElementType>
    );

template<class Candidate>
concept IsActionEntry =
    std::is_same_v<typename Candidate::ElementType, QAction>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(IsActionEntry, Adapter);

template<class Candidate>
concept IsSubmenuEntry =
    std::is_base_of_v<QMenu,typename Candidate::ElementType>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(IsSubmenuEntry, Adapter);

template<class Candidate>
concept IsMenuTemplateEntry =
    draupnir::utils::is_tp_instantiation_v<Draupnir::Ui::MenuTemplate, typename Candidate::ElementType>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(IsMenuTemplateEntry, Adapter);

template<class Candidate>
concept IsFinalEntry =
    IsActionEntry<Candidate> || (IsSubmenuEntry<Candidate> && !IsMenuTemplateEntry<Candidate>);

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(IsFinalEntry, Adapter);

template<class Candidate>
concept HasOnTriggeredMethod = requires(Candidate& obj) {
    { obj.onTriggered() } -> std::same_as<void>;
};

template<class Candidate>
concept HasOnTriggeredWithBoolMethod = requires(Candidate& obj, bool arg) {
    { obj.onTriggered(arg) } -> std::same_as<void>;
};

}; // namespace Draupnir::Ui::MenuEntry

template<class Candidate>
concept MenuEntryConcept =
    MenuEntry::HasSupportedElementType<Candidate> &&
    // Draupnir::Ui::SeparatorEntry has no diaplayName method, however it is a valid MenuEntryTrait
    (Draupnir::Ui::UiEntry::HasDisplayNameMethod<Candidate> || std::is_same_v<Candidate, SeparatorEntry>) &&
    Draupnir::Ui::UiEntry::HasCreateElementMethod<Candidate>;

template<class Candidate>
concept SettingsMenuEntryConcept =
    MenuEntryConcept<Candidate> &&
    Draupnir::Settings::Availability::HasLoadableSettings<Candidate>;

}; // namespace Draupnir::Ui

#endif // MENUENTRYCONCEPTS_H
