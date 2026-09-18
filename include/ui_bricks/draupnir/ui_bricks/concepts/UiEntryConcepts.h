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

#ifndef UIENTRYCONCEPTS_H
#define UIENTRYCONCEPTS_H

#include <QString>

namespace Draupnir::Ui
{

namespace UiEntry
{

template<class Candidate>
concept HasNestedElementType =
    requires { typename Candidate::ElementType; };

template<class Candidate>
concept HasCreateElementMethod =
    HasNestedElementType<Candidate> &&
    requires { { Candidate::createElement() } -> std::same_as<typename Candidate::ElementType*>; };

template<class Candidate>
concept HasDisplayNameMethod = requires {
    { Candidate::displayName() } -> std::convertible_to<QString>;
};

template<class Candidate, class Value>
concept HasValueToDisplayNameMethod = requires(const Value& value) {
    { Candidate::toDisplayName(value) } -> std::convertible_to<QString>;
};

template<class Candidate>
concept HasTooltipMethod = requires {
    { Candidate::tooltip() } -> std::convertible_to<QString>;
};

template<class Candidate>
concept HasUiElementMethod =
    HasNestedElementType<Candidate> &&
    requires(Candidate& obj) {
        { requires { typename Candidate::ElementType; } };
        { obj.uiElement() } -> std::same_as<typename Candidate::ElementType>;
    };

} // namespace Draupnir::Ui::UiEntry

template<class Candidate>
concept UiEntryConcept =
    UiEntry::HasNestedElementType<Candidate> &&
    (UiEntry::HasCreateElementMethod<Candidate> || std::is_default_constructible_v<typename Candidate::ElementType>);

} // namespace Draupnir::Ui

#endif // UIENTRYCONCEPTS_H
