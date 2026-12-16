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

#ifndef DRAUPNIR_UTILS_MAPPINGS_VALUE_TOKEN_MAPPING_TEMPLATE_H
#define DRAUPNIR_UTILS_MAPPINGS_VALUE_TOKEN_MAPPING_TEMPLATE_H

#include <optional>

#if defined(QT_CORE_LIB)
    #include <QStringList>
#endif // QT_CORE_LIB

#include "draupnir/utils/adapters/string_source.h"
#include "draupnir/utils/concepts/template_concepts.h"
#include "draupnir/utils/meta/detectors/are_all_same.h"
#include "draupnir/utils/meta/extractors/get_first.h"

namespace draupnir::utils
{

/*! @struct value_token_entry_template draupnir/utils/mappings/value_token_mapping_template.h
 *  @ingroup Utils
 *  @brief Associates a value with a stable textual token.
 *  @tparam ValueProvider Value represented by this entry, or a nullary callable returning that value.
 *  @tparam TokenSource String source providing the token associated with the represented value.
 *
 *  @details The represented value is exposed through @ref value(). If `ValueProvider` is callable without arguments,
 *           its result is returned. Otherwise, `ValueProvider` itself is returned.
 *
 *           The associated token is exposed through @ref token_view() as a `std::basic_string_view` whose character
 *           and character traits types are determined by `TokenSource`.
 *
 *           When Qt Core is available, @ref token_qstring() additionally provides the token as a `QString`.
 *
 * @note When used in @ref value_token_mapping_template, both providers must support constant evaluation and produce
 *       stable results regardless of the evaluation context and invocation count.
 * @note Character storage referenced by the returned token view must remain valid for the duration of its use. */

template<auto ValueProvider, draupnir::utils::string_source TokenSource>
struct value_token_entry_template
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

    /*! @brief Returns a non-owning view of the textual token associated with this entry.
     *  @return String view representing the token provided by `TokenSource`.
     *  @details The character and character traits types of the resulting view are determined by the string source.
     *
     *           This representation supports compile-time token inspection, uniqueness validation and allocation-free
     *           token lookup.
     * @note The returned view does not own the referenced character storage. */
    [[nodiscard]] static constexpr auto token_view() {
        return TokenSource.to_string_view();
    }

    /*! @brief Type of the value represented by this entry. */
    using value_type = std::remove_cvref_t<decltype(value())>;

    /*! @brief String view type used to represent the associated token. */
    using token_view_type = decltype(TokenSource.to_string_view());

    /*! @brief Character type used by the associated token. */
    using char_type = token_view_type::value_type;

    /*! @brief Character traits type used by the associated token. */
    using traits_type = token_view_type::traits_type;

#if defined(QT_CORE_LIB)
    /*! @brief Materializes the associated textual token as a `QString`.
     *  @return QString representation of the token provided by `TokenSource`.
     *  @details Conversion is performed through @ref draupnir::utils::string_source::to_qstring(), using the character encoding
     *           associated with the underlying string source.
     * @note This method is available only when `QT_CORE_LIB` is defined. */
    [[nodiscard]] static QString token_qstring() {
        return TokenSource.to_qstring();
    }
#endif // QT_CORE_LIB
};

/*! @class value_token_mapping_template draupnir/utils/mappings/value_token_mapping_template.h
 *  @ingroup Utils
 *  @brief Defines a compile-time validated bidirectional mapping between values and stable textual tokens.
 *  @tparam Entries Instantiations of @ref value_token_entry_template describing the represented values and their tokens.
 *
 *  @details A mapping must contain at least one entry. All entries must represent values of the same type and expose
 *           tokens through the same string view type.
 *
 *           Each token must be unique across the mapping. Token uniqueness is validated at compile time using the
 *           string view representation exposed by the entries.
 *
 *           Represented values are not required to be unique. Multiple tokens may represent the same value.
 *           When searching for a token associated with such a value, the first matching entry in declaration
 *           order is used.
 *
 *           The mapping supports lookup in both directions:
 *           - @ref from_token() searches for the value associated with a token;
 *           - @ref to_token() searches for a token associated with a value.
 *
 *           Both lookup operations return `std::optional` and produce `std::nullopt` when no matching entry exists.
 *
 *           Supported token representations are:
 *           - @ref token_view_type, representing a non-owning string view;
 *           - @ref string_type, representing an owning string;
 *           - `QString`, when Qt Core is available.
 *
 *           Lookup is implemented through template recursion, inspecting entries in declaration order and stopping
 *           at the first matching entry. Non-Qt lookup operations support constant evaluation when the corresponding
 *           value and string operations permit it.
 *
 *           The represented values and token views are additionally exposed through @ref supported_values and
 *           @ref supported_token_views. Individual entry types can be visited through @ref for_each_entry().
 *
 * @note Some members of this class are available only when `QT_CORE_LIB` is defined.
 * @note Value and token providers must produce stable results regardless of the evaluation context and invocation count.
 * @note Character storage referenced by token views must remain valid for the lifetime of those views, including
 *       the views stored in @ref supported_token_views.
 * @note Token uniqueness is validated using @ref token_view_type. When using the Qt interface, tokens must contain
 *       correctly encoded text and remain distinct after conversion to `QString`.
 * @todo Tests: Add compilation tests for @ref value_token_mapping_template.
 * @todo User-friendliness: Improve error message when Entries... pack contain duplicates. */

template<draupnir::utils::a2_instantiated_concept<value_token_entry_template>... Entries>
class value_token_mapping_template
{
    static_assert(sizeof...(Entries) > 0,
        "value_token_mapping_template requires at least one token entry");

public:
    /*! @brief Common value type represented by all mapping entries. */
    using value_type = get_first_t<typename Entries::value_type...>;

    /*! @brief Common string view type used by all mapping entries. */
    using token_view_type = get_first_t<typename Entries::token_view_type...>;

    /*! @brief Character type used by the represented tokens. */
    using char_type = token_view_type::value_type;

    /*! @brief Character traits type used by the represented tokens. */
    using traits_type = token_view_type::traits_type;

    /*! @brief Owning string type corresponding to @ref token_view_type. */
    using string_type = std::basic_string<char_type, traits_type>;

private:
    static_assert(draupnir::utils::are_all_same_v<typename Entries::value_type...>,
        "All entries in value_token_mapping_template must represent the same value type");

    static_assert(are_all_same_v<typename Entries::token_view_type...>,
        "All entries must use the same token view type.");

    /*! @brief Validates that two mapping entries expose distinct tokens.
     *  @tparam A First mapping entry.
     *  @tparam B Second mapping entry.
     *  @return `true` if the tokens are distinct.
     *  @details If both entries expose equal token views, compilation fails through a `static_assert`. */
    template<class A, class B>
    static consteval bool _validate_token_pair() {
        static_assert(A::token_view() != B::token_view(), "Different Entries use the same token_view().");
        return true;
    }

    /*! @brief Recursively validates token uniqueness across the supplied mapping entries.
     *  @tparam First First entry in the remaining sequence.
     *  @tparam Rest Remaining mapping entries.
     *  @return `true` if all token views are pairwise distinct.
     *  @details Each entry is compared against every subsequent entry through @ref _validate_token_pair().
     *
     *           Duplicate tokens cause a compilation error. */
    template<class First, class... Rest>
    static consteval bool _validate_tokens() {
        if constexpr (sizeof...(Rest) == 0)
            return true;
        else
            return (_validate_token_pair<First, Rest>() && ...) && _validate_tokens<Rest...>();
    }

    static_assert(_validate_tokens<Entries...>());

    /*! @brief Checks whether a callable can be invoked for every mapping entry.
     *  @tparam Callable Callable type to inspect.
     *  @details The callable must expose a templated call operator accepting each entry type as its template argument.
     *           Every invocation must be well-formed on a non-const lvalue of `Callable` and return `void`. */
    template<class Callable>
    static inline constexpr bool _callable_with_all_entries_v =
        (requires(Callable& callable) {
            { callable.template operator()<Entries>() } -> std::same_as<void>;
        } && ...);

    /*! @brief Checks whether a type is a supported token representation.
     *  @tparam Candidate Type to inspect.
     *  @details Accepted types are exactly @ref token_view_type, @ref string_type and, when Qt Core is available,
     *           `QString`.
     *
     *           Other types are not accepted solely on the basis of their convertibility to a supported representation. */
    template<class Candidate>
    static inline constexpr bool _is_supported_token_class =
        std::same_as<token_view_type, Candidate> || std::same_as<string_type, Candidate>
#if defined(QT_CORE_LIB)
        || std::same_as<Candidate, QString>
#endif // QT_CORE_LIB
        ;

public:
    /*! @var supported_values
     *  @brief Compile-time array containing the values represented by this mapping.
     *  @details Values are stored in entry declaration order. Duplicate values are preserved. */
    static inline constexpr std::array<value_type, sizeof...(Entries)> supported_values{ Entries::value()... };

    /*! @var supported_token_views
     *  @brief Compile-time array containing views of all tokens represented by this mapping.
     *  @details Token views are stored in entry declaration order. Each element corresponds to the element at the
     *           same index in @ref supported_values.
     * @note The stored views do not own their referenced character storage. */
    static inline constexpr std::array<token_view_type, sizeof...(Entries)> supported_token_views{ Entries::token_view()... };

#if defined(QT_CORE_LIB)
    /*! @brief Returns all represented tokens as a list of Qt strings.
     *  @return QStringList containing the tokens in entry declaration order.
     *  @details Each token is materialized through the corresponding entry's `token_qstring()` method.
     *
     *           Unlike @ref supported_token_views, this function constructs owning string representations of the tokens.
     * @note This method is available only when `QT_CORE_LIB` is defined. */
    [[nodiscard]] static QStringList supported_token_qstring_list() {
        return QStringList{ Entries::token_qstring()... };
    }
#endif // QT_CORE_LIB

    /*! @brief Invokes a callable for every mapping entry.
     *  @tparam F Callable type exposing a templated call operator accepting a mapping entry type.
     *  @param callable Callable object to invoke.
     *  @details For every entry `Entry`, the callable is invoked as `callable.template operator()<Entry>()`.
     *           Every invocation must return `void`.
     *
     *           Entries are visited in declaration order, including entries representing duplicate values.
     * @note The callable is invoked as an lvalue regardless of the value category of the supplied argument. */
    template<class F>
    static void for_each_entry(F&& callable) {
        static_assert(_callable_with_all_entries_v<F>,
            "Callable passed to for_each_entry must be invocable as callable.template operator()<Entry>() for every token entry and return void");
        (callable.template operator()<Entries>(), ...);
    }

    /*! @brief Searches for the value associated with a textual token.
     *  @tparam Token Token representation type. Must be @ref token_view_type, @ref string_type or, when Qt Core
     *          is available, `QString`.
     *  @param token Token to look up.
     *  @return Associated value when a matching entry exists; otherwise `std::nullopt`.
     *  @details Entries are inspected in declaration order. Lookup stops at the first matching entry.
     *
     *           Standard string representations are compared using @ref token_view_type. Qt string representations
     *           are compared against the `QString` representation of each entry's token.
     * @note Support for Qt-specific types is available only when `QT_CORE_LIB` is defined.
     * @note Only the explicitly supported token types satisfy this function's template constraints. Other string types,
     *       including character arrays and string literals, must be converted to a supported representation before
     *       being passed to this function. */
    template<class Token>
        requires(_is_supported_token_class<Token>)
    [[nodiscard]] static constexpr std::optional<value_type> from_token(const Token& token) {
        return _from_token_impl<Token, Entries...>(token);
    }

    /*! @brief Searches for a textual token associated with the specified value.
     *  @tparam Token Requested token representation type. Must be @ref token_view_type, @ref string_type or,
     *          when Qt Core is available, `QString`.
     *  @param value Value to look up.
     *  @return Associated token in the requested representation when a matching entry exists; otherwise `std::nullopt`.
     *  @details Entries are inspected in declaration order. If multiple entries represent equal values, the token
     *           associated with the first matching entry is returned.
     *
     *           The resulting token representation is constructed only after a matching entry has been found.
     * @note Support for Qt-specific types is available only when `QT_CORE_LIB` is defined.
     * @note Requesting @ref token_view_type returns a non-owning view. Requesting @ref string_type or `QString`
     *       produces an owning string representation. */
    template<class Token>
        requires(_is_supported_token_class<Token>)
    [[nodiscard]] static constexpr std::optional<Token> to_token(const value_type& value) {
        return _to_token_impl<Token, Entries...>(value);
    }

private:
    /*! @brief Recursively searches for a mapping entry matching the supplied token.
     *  @tparam Token Token representation type.
     *  @tparam First First entry in the remaining search sequence.
     *  @tparam Rest Remaining mapping entries.
     *  @param token Token to look up.
     *  @return Value represented by the first matching entry, or `std::nullopt` if no match is found.
     *  @details Token comparison is performed using a string representation compatible with `Token`.
     *           Recursion terminates immediately when a matching entry is found. */
    template<class Token, class First, class... Rest>
    [[nodiscard]] inline static constexpr std::optional<value_type> _from_token_impl(const Token& token) {
        if constexpr (std::convertible_to<const Token&, token_view_type>) {
            if (token_view_type(token) == First::token_view()) return First::value();
        }
#if defined(QT_CORE_LIB)
        else if constexpr (std::is_same_v<Token, QString>) {
            if (token == First::token_qstring()) return First::value();
        }
#endif // QT_CORE_LIB
        else {
            static_assert(false);
        }

        if constexpr (sizeof...(Rest) > 0)
            return _from_token_impl<Token, Rest...>(token);
        else
            return std::nullopt;
    }

    /*! @brief Recursively searches for a token associated with the supplied value.
     *  @tparam Token Requested token representation type.
     *  @tparam First First entry in the remaining search sequence.
     *  @tparam Rest Remaining mapping entries.
     *  @param value Value to look up.
     *  @return Token associated with the first matching entry, or `std::nullopt` if no match is found.
     *  @details When a matching entry is found, its token is converted to the requested representation
     *           and returned without inspecting subsequent entries. */
    template<class Token, class First, class... Rest>
    [[nodiscard]] static constexpr std::optional<Token> _to_token_impl(const value_type& value) {
        if (value == First::value()) {
            if constexpr (std::constructible_from<Token, token_view_type>) {
                return std::optional<Token>(First::token_view());
            }
#if defined(QT_CORE_LIB)
            else if constexpr (std::is_same_v<Token, QString>) {
                return std::optional<QString>(First::token_qstring());
            }
#endif // QT_CORE_LIB
            else {
                static_assert(false);
            }
        }

        if constexpr (sizeof...(Rest) > 0)
            return _to_token_impl<Token, Rest...>(value);
        else
            return std::nullopt;
    }
};

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_MAPPINGS_VALUE_TOKEN_MAPPING_TEMPLATE_H
