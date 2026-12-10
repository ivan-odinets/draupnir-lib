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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_VALUE_TOKEN_MAPPING_TEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_VALUE_TOKEN_MAPPING_TEMPLATE_H

#include <optional>

#include <QStringList>

#include "draupnir/utils/adapters/string_source.h"
#include "draupnir/utils/concepts/template_concepts.h"
#include "draupnir/utils/meta/detectors/are_all_same.h"
#include "draupnir/utils/meta/extractors/get_first.h"

namespace Draupnir::Settings
{

/*! @struct ValueTokenEntryTemplate draupnir/qt_settings_registry/utils/ValueTokenMappingTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Describes a mapping between a value and its stable textual token.
 *  @tparam ValueProvider Value represented by this entry, or a nullary callable returning that value.
 *  @tparam TokenSource Compile-time string source providing the token associated with the represented value.
 *
 *  @details The represented value is exposed through @ref value(). If `ValueProvider` is callable, @ref value() returns the result
 *           of calling it; otherwise it returns `ValueProvider` directly.
 *
 *           The corresponding stable token is exposed both as a compile-time `std::string_view` through @ref tokenView() and as
 *           a runtime `QString` through @ref token(). */

template<auto ValueProvider, draupnir::utils::string_source TokenSource>
struct ValueTokenEntryTemplate
{
    /*! @brief Returns the value represented by this entry.
     *  @return Value produced by calling `ValueProvider`. */
    [[nodiscard]] static constexpr auto value() requires(requires { ValueProvider(); }) {
        return ValueProvider();
    }

    /*! @brief Returns the value represented by this entry.
     *  @return Value provided directly through `ValueProvider`. */
    [[nodiscard]] static constexpr auto value() requires(!requires { ValueProvider(); }) {
        return ValueProvider;
    }

    /*! @brief Returns the compile-time token associated with this entry.
     *  @return `std::string_view` containing the stable token represented by `TokenSource`.
     *  @details This representation is intended for compile-time inspection and validation, such as checking token uniqueness
     *           across mapping entries. */
    [[nodiscard]] static constexpr std::string_view tokenView() {
        return TokenSource.to_string_view();
    }

    /*! @brief Returns the Qt string token associated with this entry.
     *  @return `QString` containing the stable token represented by `TokenSource`.
     *  @details The token is materialized from the compile-time string source for use by Qt-facing serialization and lookup code. */
    [[nodiscard]] static QString tokenString() {
        return TokenSource.toQString();
    }

    /*! @typedef ValueType
     *  @brief Value type represented by this entry. */
    using ValueType = std::remove_cvref_t<decltype(value())>;
};

/*! @class ValueTokenMappingTemplate draupnir/qt_settings_registry/utils/ValueTokenMappingTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Defines a compile-time validated bidirectional mapping between values and stable textual tokens.
 *  @tparam Entries @ref ValueTokenEntryTemplate instantiations describing represented values and their tokens.
 *
 *  @details All entries must represent values of the same type. The common value type is exposed through @ref ValueType.
 *
 *           Each token must be unique across the mapping. Token uniqueness is validated at compile time using the compile-time token
 *           representation exposed by the entries.
 *
 *           Mapping is available in both directions:
 *           - @ref fromToken searches for the value associated with a token;
 *           - @ref toToken searches for a token associated with a value.
 *
 *           Both operations return `std::optional` and produce `std::nullopt` when no matching entry exists.
 *
 *           Tokens are guaranteed to identify at most one entry. Represented values are not required to be unique;
 *           if several entries represent the same value, @ref toToken returns the token of the first matching
 *           entry in declaration order.
 *
 *           Entry declaration order is preserved by @ref supportedValues, @ref supportedTokens, and @ref forEachEntry.
 *
 * @todo Tests: Add compilation tests for @ref ValueTokenMappingTemplate.
 * @todo User-friendliness: Improve error message when Entries... pack contain duplicates. */

template<draupnir::utils::a2_instantiated_concept<ValueTokenEntryTemplate>... Entries>
class ValueTokenMappingTemplate
{
    static_assert(sizeof...(Entries) > 0,
        "ValueTokenMappingTemplate requires at least one token entry");

    static_assert(draupnir::utils::are_all_same_v<typename Entries::ValueType...>,
        "All entries in ValueTokenMappingTemplate must represent the same value type");

    template<class A, class B>
    static consteval bool _validateTokenPair() {
        static_assert(A::tokenView() != B::tokenView(),
            "Different Entries use the same tokenView().");
        return true;
    }

    template<class First, class... Rest>
    static consteval bool _validateTokens() {
        if constexpr (sizeof...(Rest) == 0)
            return true;
        else
            return (_validateTokenPair<First, Rest>() && ...) && _validateTokens<Rest...>();
    }

    static_assert(_validateTokens<Entries...>());

    template<class Callable>
    static inline constexpr bool callableWithAllEntries_v =
        (requires(Callable& callable) {
            { callable.template operator()<Entries>() } -> std::same_as<void>;
        } && ...);

public:
    /*! @typedef ValueType
     *  @brief Common value type represented by all mapping entries. */
    using ValueType = draupnir::utils::get_first_t<typename Entries::ValueType...>;

    /*! @var supportedValues
     *  @brief Ordered collection of values represented by this mapping.
     *  @details The order matches the declaration order of `Entries`. */
    static inline constexpr ValueType supportedValues[] = { Entries::value()... };

    /*! @brief Returns all tokens represented by this mapping.
     *  @return Tokens in entry declaration order. */
    [[nodiscard]] static QStringList supportedTokenStrings() {
        return QStringList{ Entries::tokenString()... };
    }

    /*! @brief Invokes a callable for every mapping entry.
     *  @tparam F Callable type.
     *  @param callable Callable object with a templated call operator accepting an entry type as its template argument.
     *  @details The callable must support calls in the form `callable.template operator()<Entry>();`. Every invocation must return
     *           `void`. Entries are visited in declaration order. */
    template<class F>
    static void forEachEntry(F&& callable) {
        static_assert(callableWithAllEntries_v<F>,
            "Callable passed to forEachEntry must be invocable as callable.template operator()<Entry>() for every token entry and return void");
        (callable.template operator()<Entries>(), ...);
    }

    /*! @brief Searches for a value associated with a token.
     *  @param token Token to look up.
     *  @return Associated value when a matching entry exists; otherwise `std::nullopt`.
     *  @details Entries are inspected in declaration order. The first matching entry is used. */
    [[nodiscard]] static std::optional<ValueType> fromToken(const QString& token) {
        return _fromTokenImpl<Entries...>(token);
    }

    /*! @brief Searches for a compile-time token associated with a value.
     *  @param value Value to look up.
     *  @return Associated token view when a matching entry exists; otherwise `std::nullopt`.
     *  @details Entries are inspected in declaration order. The first matching entry is used. */
    [[nodiscard]] static constexpr std::optional<std::string_view> toTokenView(const ValueType& value) {
        return _toTokenViewImpl<Entries...>(value);
    }

    /*! @brief Searches for a Qt string token associated with a value.
     *  @param value Value to look up.
     *  @return Associated token when a matching entry exists; otherwise `std::nullopt`.
     *  @details Entries are inspected in declaration order. The first matching entry is used. */
    [[nodiscard]] static std::optional<QString> toToken(const ValueType& value) {
        return toTokenView(value).transform([](std::string_view view){
            return QString::fromUtf8(view.data(), static_cast<int>(view.size()));
        });
    }

private:
    template<
        draupnir::utils::a2_instantiated_concept<ValueTokenEntryTemplate> First,
        draupnir::utils::a2_instantiated_concept<ValueTokenEntryTemplate>... Rest
        >
    [[nodiscard]] static std::optional<ValueType> _fromTokenImpl(const QString& token) {
        if (token == First::tokenString())
            return First::value();

        if constexpr (sizeof...(Rest) > 0)
            return _fromTokenImpl<Rest...>(token);
        else
            return std::nullopt;
    }

    template<
        draupnir::utils::a2_instantiated_concept<ValueTokenEntryTemplate> First,
        draupnir::utils::a2_instantiated_concept<ValueTokenEntryTemplate>... Rest
        >
    [[nodiscard]] static constexpr std::optional<std::string_view> _toTokenViewImpl(const ValueType& value) {
        if (value == First::value())
            return First::tokenView();

        if constexpr (sizeof...(Rest) > 0)
            return _toTokenViewImpl<Rest...>(value);
        else
            return std::nullopt;
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_VALUE_TOKEN_MAPPING_TEMPLATE_H
