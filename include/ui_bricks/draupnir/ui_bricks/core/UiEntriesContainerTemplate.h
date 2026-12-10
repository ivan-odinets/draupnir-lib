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

#ifndef UIENTRIESCONTAINERTEMPLATE_H
#define UIENTRIESCONTAINERTEMPLATE_H

#include "draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h"
#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"
#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"
#include "draupnir/ui_bricks/concepts/UiEntryConcepts.h"
#include "draupnir/utils/meta/extractors/index_of.h"
#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation_present.h"
#include "draupnir/utils/meta/detectors/templates/is_tp_base_of.h"
#include "draupnir/utils/meta/detectors/templates/is_a1tp_instantiation.h"

namespace Draupnir::Ui
{

/*! @class UiEntriesContainerTemplate draupnir/ui_bricks/core/UiEntriesContainerTemplate.h
 *  @ingroup UiBricks
 *  @brief Compile-time-defined container owning a fixed set of UI entries.
 *  @tparam Entries UiEntry types stored by the container.
 *
 *  @details `UiEntriesContainerTemplate` owns one instance of every type from `Entries...` and provides compile-time and runtime
 *           facilities for inspecting and accessing the corresponding UI elements.
 *
 *           The order of `Entries...` defines the traversal order of the container.
 *
 *           An entry whose `ElementType` derives from an instantiation of `UiEntriesContainerTemplate` is treated as a nested
 *           entry container. Recursive operations traverse such containers depth-first while preserving the order declared by each
 *           `Entries...` parameter pack.
 *
 *           The container also aggregates settings requirements declared by its entries into `SettingsBundle` and forwards settings
 *           loading to entries supporting the settings-loading interface.
 *
 * @note Shallow operations affect only entries stored directly by this container. Methods prefixed with `recursive` additionally
 *       traverse nested UiEntriesContainerTemplate-based elements. */

template<Draupnir::Ui::UiEntryConcept... Entries>
class UiEntriesContainerTemplate
{
    static_assert(sizeof...(Entries) > 0);

    using EntriesTuple = std::tuple<Entries...>;

    Q_DISABLE_COPY_MOVE(UiEntriesContainerTemplate);
public:
    using SettingsBundle = Draupnir::Settings::SettingsTraitsConcatenator<Entries...>::toSettingsBundle;

    /*! @brief Returns the number of entries stored directly by this container.
     *  @return Number of types in `Entries...`.
     * @note Nested entry containers are counted as single direct entries. */
    [[nodiscard]] static constexpr std::size_t entriesCount() { return sizeof...(Entries); }

    /*! @brief Returns the total number of entries in this container and all nested entry containers.
     *  @return Total number of entries in the complete entry tree.
     *  @details Every entry is counted exactly once, including entries whose UI element is itself a nested `UiEntriesContainerTemplate`
     *           -based container. */
    [[nodiscard]] static constexpr std::size_t recursiveEntriesCount() { return _recursiveEntriesCount<Entries...>(); }

    /*! @brief Returns the number of direct occurrences of the specified entry type.
     *  @tparam Entry Entry type to count.
     *  @return Number of occurrences of `Entry` directly within `Entries...`.
     * @note Nested entry containers are not searched. */
    template<UiEntryConcept Entry>
    [[nodiscard]] static inline constexpr std::size_t countOf() { return _countOfImpl<Entry, Entries...>(); }

    /*! @brief Returns the number of occurrences of the specified entry type in the complete entry tree.
     *  @tparam Entry Entry type to count.
     *  @return Number of occurrences of `Entry` in this container and all nested entry containers.
     *  @details The current container is searched first and nested containers are traversed recursively in `Entries...` order. */
    template<UiEntryConcept Entry>
    [[nodiscard]] static inline constexpr std::size_t recursiveCountOf() { return _recursiveCountOfImpl<Entry, Entries...>(); }

    /*! @brief Checks whether the specified entry type is stored directly by this container.
     *  @tparam Entry Entry type to check.
     *  @return `true` if `Entry` occurs directly within `Entries...`; otherwise `false`.
     * @note This is a shallow check and does not inspect nested containers. */
    template<UiEntryConcept Entry>
    [[nodiscard]] static constexpr bool contains() {
        return draupnir::utils::is_one_of_v<Entry,Entries...>;
    }

    /*! @brief Checks whether an instantiation of the specified entry template is stored directly by this container.
     *  @tparam EntryTemplate Entry class template to search for.
     *  @return `true` if any type in `Entries...` is an instantiation of `EntryTemplate`; otherwise `false`.
     * @note This is a shallow check. */
    template<template<class...> class EntryTemplate>
    [[nodiscard]] static constexpr bool containsInstantiationOf() {
        return draupnir::utils::is_tp_instantiation_present_v<EntryTemplate, Entries...>;
    }

    /*! @brief Checks whether the specified entry type occurs anywhere in the entry tree.
     *  @tparam Entry Entry type to check.
     *  @return `true` if `Entry` is present directly or inside any nested entry container; otherwise `false`. */
    template<UiEntryConcept Entry>
    [[nodiscard]] static constexpr bool recursiveContains() { return _containsRecursiveImpl<Entry,Entries...>(); }

    template<UiEntryConcept Entry>
    [[nodiscard]] static constexpr std::size_t indexOf() {
        static_assert(contains<Entry>());
        return draupnir::utils::index_of_v<Entry, Entries...>;
    }

    UiEntriesContainerTemplate() = default;
    ~UiEntriesContainerTemplate() = default;

    /*! @brief Loads settings required by settings-aware entries.
     *  @tparam SettingsSource Settings source type.
     *  @param source Source from which entry settings are loaded.
     *  @details Iterates over directly stored entries and forwards `source` to entries satisfying @ref Settings::Availability::HasLoadableSettings.
     *
     *           Nested settings requirements are expected to be handled by the corresponding entry implementation when applicable.
     * @pre `source` must not be null.
     * @note This method is available only when SettingsBundle is non-empty. */
    template<Draupnir::Settings::SettingsSourceConcept SettingsSource>
        requires(SettingsBundle::isEmpty() == false)
    void loadSettings(SettingsSource* source) {
        _loadSettingsImpl<SettingsSource, Entries...>(source);
    }

    /*! @brief Returns the UI element corresponding to an entry at the specified compile-time index.
     *  @tparam Index Zero-based index within `Entries...`.
     *  @return Pointer to the UI element owned by the corresponding entry.
     * @pre `Index < entriesCount()`.
     * @note Constness of the returned UI element follows constness of the container object. */
    template<std::size_t Index, class Self>
    [[nodiscard]] decltype(auto) getUiElement(this Self&& self) {
        static_assert(Index < sizeof...(Entries));
        return std::get<Index>(self.m_entriesTuple).uiElement();
    }

    /*! @brief Returns the UI element corresponding to the specified direct entry type.
     *  @tparam Entry Entry type to locate.
     *  @return Pointer to the UI element owned by `Entry`.
     * @pre `contains<Entry>()` must be `true`.
     * @note This performs a shallow lookup only.
     * @note Constness of the returned UI element follows constness of the container object. */
    template<UiEntryConcept Entry, class Self>
    [[nodiscard]] decltype(auto) getUiElement(this Self&& self) {
        static_assert(contains<Entry>());
        return std::get<Entry>(self.m_entriesTuple).uiElement();
    }

    /*! @brief Returns the UI element corresponding to the first direct entry that is an instantiation of the specified class
     *         template.
     *  @tparam EntryTemplate Entry class template to locate.
     *  @return Pointer to the UI element owned by the matching entry.
     * @pre `containsInstantiationOf<EntryTemplate>()` must be `true`.
     * @note This performs a shallow lookup only. */
    template<template<class...> class EntryTemplate>
    [[nodiscard]] decltype(auto) getUiElement(this auto&& self) {
        static_assert(containsInstantiationOf<EntryTemplate>());
        return self.template _getUiElementImpl<EntryTemplate, 0, Entries...>();
    }

    /*! @brief Returns the UI element corresponding to the first direct entry that is an instantiation of the specified non-type/type
     *         parameter template.
     *  @tparam EntryTemplate Entry class template to locate.
     *  @return Pointer to the UI element owned by the matching entry.
     * @pre `containsInstantiationOf<EntryTemplate>()` must be `true`.
     * @note This performs a shallow lookup only. */
    template<template<auto, class...> class EntryTemplate>
    [[nodiscard]] auto getUiElement(this auto&& self) {
        static_assert(containsInstantiationOf<EntryTemplate>());
        return self.template _getUiElementImpl<EntryTemplate, 0, Entries...>();
    }

    /*! @brief Returns the first UI element represented by the specified entry type in the complete entry tree.
     *  @tparam Entry Entry type to locate.
     *  @return Pointer to the first matching UI element in traversal order.
     *  @details Searches direct entries in declaration order and recursively traverses nested `UiEntriesContainerTemplate`-based
     *           elements.
     * @pre `recursiveContains<Entry>()` must be `true`.
     * @note If multiple occurrences of `Entry` exist, only the first one is returned.
     * @note Constness of the returned UI element follows constness of the container object. */
    template<UiEntryConcept Entry>
    [[nodiscard]] decltype(auto) getUiElementRecursive(this auto&& self) {
        static_assert(recursiveContains<Entry>());
        return self.template _getUiElementRecursive<Entry, Entries...>();
    }

    /*! @brief Returns UI elements of all direct entries satisfying a compile-time condition.
     *  @tparam Condition Unary type-trait template evaluated as `Condition<Entry>::value`.
     *  @return Tuple containing pointers to matching UI elements in `Entries...` order.
     *  @details Every matching direct entry contributes one pointer to the resulting tuple. Non-matching entries contribute nothing.
     * @note This is a shallow query and does not inspect nested entry containers.
     * @note The resulting tuple type is determined entirely at compile time. */
    template<template<class> class Condition, class Self>
    [[nodiscard]] auto getAllUiElementsIf(this Self&& self) {
        return std::tuple_cat(self.template _getTupleOfMatched<Condition, Entries>()...);
    }

    /*! @brief Returns UI elements of all direct occurrences of the specified entry type.
     *  @tparam Entry Entry type to select.
     *  @return Tuple containing pointers to all directly stored UI elements represented by `Entry`.
     * @note This is a shallow query. */
    template<UiEntryConcept Entry>
    [[nodiscard]] auto getAllUiElements(this auto&& self) {
        return self.template getAllUiElementsIf<draupnir::utils::the_same<Entry>::template as>();
    }

    /*! @brief Returns UI elements of all entries satisfying a compile-time condition throughout the complete entry tree.
     *  @tparam Condition Unary type-trait template evaluated as `Condition<Entry>::value`.
     *  @return Tuple containing pointers to all matching UI elements in traversal order.
     *  @details Performs a depth-first traversal in declaration order. Each entry is considered for matching before recursively
     *           processing a nested `UiEntriesContainerTemplate`-based element.
     *
     *           Every matching entry contributes exactly one pointer to the resulting tuple, including entries whose UI element
     *           is itself a nested entry container.
     * @note The resulting tuple type and traversal structure are determined at compile time. */
    template<template<class> class Condition>
    [[nodiscard]] decltype(auto) recursiveGetAllUiElementsIf(this auto&& self) {
        return std::tuple_cat(self.template _recursiveGetTupleOfMatched<Condition, Entries>()...);
    }

    /*! @brief Returns all UI elements represented by the specified entry type throughout the complete entry tree.
     *  @tparam Entry Entry type to select.
     *  @return Tuple containing pointers to every UI element represented by `Entry` in recursive traversal order. */
    template<UiEntryConcept Entry>
    [[nodiscard]] decltype(auto) recursiveGetAllUiElements(this auto&& self) {
        return self.template recursiveGetAllUiElementsIf<draupnir::utils::the_same<Entry>::template as>();
    }

    /*! @brief Invokes a callable for every UI element stored directly by this container.
     *  @tparam F Callable type.
     *  @param callable Callable invoked once for every direct entry.
     *  @details The callable must provide a templated call operator compatible with: `callable.template operator()<Entry>(element);`
     *           where `Entry` is the corresponding entry type and `element` is a pointer to its `Entry::ElementType`.
     *
     *           Entries are visited in the same order as `Entries...`.
     * @note This performs a shallow traversal only.
     * @todo Feature: Add overload of this method for generic callables receiving `QObject` pointers. */
    template<class F>
    void forEachUiElement(F&& callable) {
        std::apply([&](auto&... entries) {
            ( callable.template operator()<Entries>(entries.uiElement() ), ... );
        }, m_entriesTuple);
    }

    /*! @brief Invokes a callable for every UI element in the complete entry tree.
     *  @tparam F Callable type.
     *  @param callable Callable invoked once for every visited entry.
     *  @details Performs a depth-first traversal in declaration order. Each entry is visited before recursively traversing its nested
     *           `UiEntriesContainerTemplate`-based UI element. The callable must provide a templated call operator compatible with:
     *           `callable.template operator()<Entry>(element);` where `Entry` is the corresponding entry type and `element` is a pointer
     *           to its `Entry::ElementType`.
     *
     *           Every entry is visited exactly once, including entries whose UI element is itself a nested entry container.
     * @todo Feature: Add overload of this method for generic callables receiving `QObject` pointers. */
    template<class F>
    void recursiveForEachUiElement(F&& callable) {
        _recursiveForEachUiElement<F, Entries...>(callable);
    }

private:
    EntriesTuple m_entriesTuple;

    template<UiEntryConcept First, UiEntryConcept... Rest>
    [[nodiscard]] static constexpr std::size_t _recursiveEntriesCount() {
        std::size_t count = 1; // We count entry itself

        if constexpr (draupnir::utils::is_tp_base_of_v<UiEntriesContainerTemplate, typename First::ElementType>)
            count += First::ElementType::recursiveEntriesCount();
        if constexpr (sizeof...(Rest) > 0)
            count += _recursiveEntriesCount<Rest...>();

        return count;
    }

    template<UiEntryConcept Entry, UiEntryConcept First, UiEntryConcept... Rest>
    [[nodiscard]] static constexpr std::size_t _countOfImpl() {
        std::size_t increment = 0;
        if constexpr (std::is_same_v<Entry,First>)
            increment = 1;

        if constexpr (sizeof...(Rest) > 0)
            return increment + _countOfImpl<Entry,Rest...>();
        else
            return increment;
    }

    template<UiEntryConcept Entry, UiEntryConcept First, UiEntryConcept... Rest>
    [[nodiscard]] static constexpr std::size_t _recursiveCountOfImpl() {
        std::size_t count = std::is_same_v<Entry, First> ? 1 : 0;;

        if constexpr (draupnir::utils::is_tp_base_of_v<UiEntriesContainerTemplate, typename First::ElementType>)
            count += First::ElementType::template recursiveCountOf<Entry>();
        if constexpr (sizeof...(Rest) > 0)
            count += _recursiveCountOfImpl<Entry, Rest...>();

        return count;
    }

    template<UiEntryConcept Entry, UiEntryConcept First, UiEntryConcept... Rest>
    [[nodiscard]] static constexpr bool _containsRecursiveImpl() {
        if constexpr (draupnir::utils::is_tp_base_of_v<UiEntriesContainerTemplate, typename First::ElementType>)
            if constexpr (First::ElementType::template recursiveContains<Entry>()) return true;
        if constexpr (std::is_same_v<Entry,First>)
            return true;

        if constexpr (sizeof...(Rest) > 0)
            return _containsRecursiveImpl<Entry,Rest...>();
        else
            return false;
    }

    template<
        Draupnir::Settings::SettingsSourceConcept SettingsSource,
        Draupnir::Ui::UiEntryConcept First,
        Draupnir::Ui::UiEntryConcept... Rest
    > requires(SettingsBundle::isEmpty() == false)
    void _loadSettingsImpl(SettingsSource* source) {
        if constexpr (Draupnir::Settings::Availability::HasLoadableSettings<First>)
            std::get<First>(m_entriesTuple).template loadSettings<SettingsSource>(source);

        if constexpr (sizeof...(Rest) > 0)
            _loadSettingsImpl<SettingsSource, Rest...>(source);
    }

    template<template<class...> class EntryTemplate, std::size_t Index, class First, class... Rest>
    decltype(auto) _getUiElementImpl(this auto&& self) {
        if constexpr (draupnir::utils::is_tp_instantiation_v<EntryTemplate, First>) {
            return self.template getUiElement<Index>();
        } else if constexpr (sizeof...(Rest) > 0) {
            return self.template _getUiElementImpl<EntryTemplate,Index+1,Rest...>();
        } else {
            static_assert(sizeof...(Rest) > 0, "Entries... pack does not contain EntryTemplate instantiation.");
            return nullptr;
        }
    }

    template<template<auto, class...> class EntryTemplate, std::size_t Index, class First, class... Rest>
    auto _getUiElementImpl(this auto&& self) {
        if constexpr (draupnir::utils::is_a1tp_instantiation_v<EntryTemplate, First>) {
            return self.template getUiElement<Index>();
        } else if constexpr (sizeof...(Rest) > 0) {
            return self.template _getUiElementImpl<EntryTemplate,Index+1,Rest...>();
        } else {
            static_assert(sizeof...(Rest) > 0, "Entries... pack does not contain EntryTemplate instantiation.");
            return nullptr;
        }
    }

    template<UiEntryConcept Entry, UiEntryConcept First, UiEntryConcept... Rest>
    decltype(auto) _getUiElementRecursive(this auto&& self) {
        if constexpr (std::is_same_v<First, Entry>) {
            return self.template getUiElement<Entry>();
        } else if constexpr (draupnir::utils::is_tp_base_of_v<UiEntriesContainerTemplate, typename First::ElementType>) {
            if constexpr (First::ElementType::template recursiveContains<Entry>()) {
                return self.template getUiElement<First>()->template getUiElementRecursive<Entry>();
            } else if constexpr (sizeof...(Rest) > 0) {
                return self.template _getUiElementRecursive<Entry, Rest...>();
            } else {
                return static_cast<typename Entry::Type*>(nullptr);
            }
        } else if constexpr (sizeof...(Rest) > 0) {
            return self.template _getUiElementRecursive<Entry, Rest...>();
        } else {
            return static_cast<typename Entry::ElementType*>(nullptr);
        }
    }

    template<template<class> class Condition, UiEntryConcept Entry>
    decltype(auto) _getTupleOfMatched(this auto&& self) {
        if constexpr (Condition<Entry>::value) {
            return std::tuple{ self.template getUiElement<Entry>() };
        } else {
            return std::tuple{};
        }
    }

    template<template<class> class Condition, UiEntryConcept Entry>
    decltype(auto) _recursiveGetTupleOfMatched(this auto&& self) {
        if constexpr (draupnir::utils::is_tp_base_of_v<UiEntriesContainerTemplate, typename Entry::ElementType>) {
            return self.template getUiElement<Entry>()->template recursiveGetAllUiElementsIf<Condition>();
        } else if constexpr (Condition<Entry>::value) {
            return std::tuple{ self.template getUiElement<Entry>() };
        } else {
            return std::tuple{};
        }
    }

    template<class F, UiEntryConcept First, UiEntryConcept... Rest>
    inline void _recursiveForEachUiElement(F& callable) {
        if constexpr (draupnir::utils::is_tp_base_of_v<UiEntriesContainerTemplate, typename First::ElementType>)
            getUiElement<First>()->recursiveForEachUiElement(callable);
        else
            callable.template operator()<First>(getUiElement<First>());

        if constexpr (sizeof...(Rest))
            _recursiveForEachUiElement<F, Rest...>(callable);
    }
};

} // namespace Draupnir::Ui

#endif // UIENTRIESCONTAINERTEMPLATE_H
