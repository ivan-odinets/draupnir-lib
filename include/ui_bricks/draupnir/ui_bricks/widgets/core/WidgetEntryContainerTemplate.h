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

#ifndef WIDGETTRAITCOLLECTIONTEMPLATE_H
#define WIDGETTRAITCOLLECTIONTEMPLATE_H

#include "draupnir/ui_bricks/concepts/WidgetEntryConcepts.h"
#include "draupnir/ui_bricks/core/UiEntriesContainerTemplate.h"

namespace Draupnir::Ui
{

/*! @class WidgetTraitContainerTemplate draupnir/ui_bricks/utils/WidgetTraitContainerTemplate.h
 *  @ingroup UiBricks
 *  @brief A compile-time-defined collection of widget pointers associated with widget traits.
 *  @tparam WidgetTraits Traits describing widgets stored by this container.
 *
 *  @details Each `WidgetTraits` entry must satisfy @ref Draupnir::Ui::WidgetTraitConcept and expose a nested `Widget` type
 *           derived from `QWidget`. The container creates one default-constructed widget instance for every supplied trait
 *           and stores pointers to these widgets in the same order as the corresponding traits.
 *
 *           The class provides:
 *           - widget lookup by compile-time index;
 *           - widget lookup by widget trait;
 *           - compile-time mapping from trait to index;
 *           - iteration over `(WidgetTrait, Widget*)` pairs using a templated callable;
 *           - aggregation of settings required by contained widgets through @ref SettingsBundle.
 *
 * @note This class does not delete stored widgets. Their lifetime must be managed externally, typically through Qt parent-child
 *       ownership. */

template<WidgetEntryConcept... WidgetEntries>
class WidgetTraitContainerTemplate : public UiEntriesContainerTemplate<WidgetEntries...>
{
    static_assert(sizeof...(WidgetEntries) > 0, "Empty list of widgets is not allowed.");
    static_assert(((std::is_default_constructible_v<typename WidgetEntries::ElementType> || UiEntry::HasCreateElementMethod<WidgetEntries>) && ...));

    Q_DISABLE_COPY_MOVE(WidgetTraitContainerTemplate);

public:
    /*! @brief Creates one default-constructed widget instance for every supplied widget trait. */
    WidgetTraitContainerTemplate() = default;

    /*! @brief Destroys the container without deleting stored widgets.
     * @note Stored widgets must be deleted elsewhere, typically by Qt parent ownership. */
    ~WidgetTraitContainerTemplate() = default;
};

} // namespace Draupnir::Ui

#endif // WIDGETTRAITCOLLECTIONTEMPLATE_H
