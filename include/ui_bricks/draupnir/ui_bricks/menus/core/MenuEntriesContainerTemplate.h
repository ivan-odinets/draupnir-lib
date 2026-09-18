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

#ifndef MENUENTRIESCONTAINERTEMPLATE_H
#define MENUENTRIESCONTAINERTEMPLATE_H

#include "draupnir/ui_bricks/core/UiEntriesContainerTemplate.h"

#include <QAction>

#include "draupnir/ui_bricks/concepts/MenuEntryConcepts.h"

class QMenu;

namespace Draupnir::Ui
{

template<class...>
class MenuTemplate;

/*! @class MenuEntriesContainerTemplate draupnir/ui_bricks/core/MenuEntriesContainerTemplate.h
 *  @ingroup UiBricks
 *  @brief Template-based container for GUI menu entries such as `QMenu` and `QAction`.
 *  @tparam Entries Variadic template parameter pack describing traits/classes for menu entries.
 *
 *  @details MenuEntriesContainerTemplate is a generic compile-time container that manages the creation, access, translation,
 *           and destruction of menu entry elements (QMenu/QAction or their descendants). It is designed to be used within
 *           MenuTemplate, MenuBarTemplate, or similar classes to provide DRY logic for nested menu structures. */

template<MenuEntryConcept... Entries>
class MenuEntriesContainer : public UiEntriesContainerTemplate<Entries...>
{
    Q_DISABLE_COPY_MOVE(MenuEntriesContainer);

public:
    /*! @brief Constructor. Creates all menu elements specified in the Entries parameter pack. The elements are created
     *         via the Entry::createElement() static method. */
    MenuEntriesContainer() = default;

    /*! @brief Destructor. Deletes all menu elements owned by this container. */
    ~MenuEntriesContainer() = default;

    /*! @brief Connects the `QAction::triggered` signal of the specified `Entry` to the provided Qt slot/functor.
     *  @tparam Entry Entry trait type to connect (must describe QAction or a QAction-derived Type).
     *  @tparam Args Arguments forwarded to QObject::connect (receiver, method, functor, connection type, ...).
     *  @return QMetaObject::Connection handle returned by QObject::connect.
     * @note Only QAction-based entries are supported. Compilation fails for non-QAction entries. */
    template<MenuEntry::IsActionEntry Entry, class... Args>
    QMetaObject::Connection on(Args&&... args) {
        return QObject::connect(this->template getUiElement<Entry>(), &QAction::triggered, std::forward<Args>(args)...);
    }

protected:
    friend class MenuEntriesContainerTemplateTest;

    /*! @brief Adds all elements stored in this container to the given Qt UI container (QMenu, QMenuBar, etc.).
     *         Correct addMenu/addAction is automatically chosen based on element type.
     *  @tparam UiElement Type of Qt container (e.g., QMenu, QMenuBar).
     *  @param dest Pointer to the UI container. */
    template<class UiElement>
    void populateUiElement(UiElement* dest) {
        _populateUiElementImpl<UiElement, 0, Entries...>(dest);
    }

    /*! @brief Retranslates (updates) display texts/titles for all elements in the container. Calls Entry::displayName()
     *         for each entry and sets appropriate title/text. */
    void retranslateEntries() {
        _retranslateEntriesImpl<0, Entries...>();
    }

private:
    template<class UiElement, std::size_t Index, class First, class... Rest>
    inline void _populateUiElementImpl(UiElement* dest) {
        auto element = this->template getUiElement<Index>();

        if constexpr (std::is_same_v<typename First::ElementType, QMenu> || std::is_base_of_v<QMenu, typename First::ElementType>) {
            dest->addMenu(element);
        } else if constexpr (std::is_same_v<typename First::ElementType, QAction> || std::is_base_of_v<QAction, typename First::ElementType>) {
            dest->addAction(element);
        }

        if constexpr (sizeof...(Rest) > 0)
            _populateUiElementImpl<UiElement, Index+1, Rest...>(dest);
    }

    template<std::size_t Index, class First, class... Rest>
    inline void _retranslateEntriesImpl() {
        if constexpr (std::is_same_v<typename First::ElementType, QMenu> || std::is_base_of_v<QMenu, typename First::ElementType>) {
            this->template getUiElement<Index>()->setTitle(First::displayName());
        } else if constexpr (std::is_same_v<typename First::ElementType, QAction> || std::is_base_of_v<QAction, typename First::ElementType>) {
            if constexpr (UiEntry::HasDisplayNameMethod<First>)
                this->template getUiElement<Index>()->setText(First::displayName());
        }

        if constexpr (sizeof...(Rest) > 0)
            _retranslateEntriesImpl<Index+1, Rest...>();
    }
};

} // namespace Draupnir::Ui

#endif // MENUENTRIESCONTAINERTEMPLATE_H
