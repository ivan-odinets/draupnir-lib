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

#ifndef DRAUPNIR_UTILS_ADAPTERS_STRING_SOURCE_H
#define DRAUPNIR_UTILS_ADAPTERS_STRING_SOURCE_H

#include <string_view>

#if defined(QT_CORE_LIB)
    #include <QString>
#endif // QT_CORE_LIB

#include "draupnir/utils/meta/macro/expression_detection_macros.h"

namespace draupnir::utils
{

/*! @struct string_source draupnir/utils/adapters/string_source.h
 *  @ingroup Utils
 *  @brief Adapts string literals and string-producing providers to a uniform string source.
 *  @tparam Provider Provider type used to produce the represented string, or `void` for the string-literal specialization.
 *  @tparam N Size of the stored character array for the string-literal specialization, including the terminating null character.
 *
 *  @details `string_source` is primarily intended for use as a deduced class-type non-type template parameter. It allows templates
 *           to accept either a string literal or a callable string provider through the same template parameter interface.
 *
 *           Callable providers must be nullary and return either `std::string_view` or `const char*`.
 *
 *           Example:
 *           @code{.cpp}
 *           template<string_source Source>
 *           struct example {};
 *
 *           using Literal = example<"literal">;
 *           using StringViewProvider = example<[] { return std::string_view{"provided"}; } >;
 *           using CStringProvider = example<[] { return "provided"; } >;
 *           @endcode
 *
 *           All supported forms expose their contents through @ref to_string_view().
 *
 *           Character data is expected to contain UTF-8 encoded text when converted to `QString`. When Qt Core is available, @ref
 *           toQString() materializes the represented string as a `QString`. */

template<class Provider = void, std::size_t N = 0>
struct string_source;

/*! @brief Callable-provider specialization of @ref string_source.
 *  @tparam Provider Nullary callable type returning either `std::string_view` or `const char*`.
 *
 *  @details The provider is stored directly and invoked whenever the represented string is requested.
 *
 *           Providers returning `const char*` must return a non-null pointer to a null-terminated character sequence.
 *           Any storage referenced by the returned pointer or `std::string_view` must remain valid for the duration of its use. */

template<class Provider>
struct string_source<Provider, 0>
{
    static_assert(
        DRAUPNIR_CALLABLE(Provider, std::string_view) || DRAUPNIR_CALLABLE(Provider, const char*),
        "string_source provider must be callable without arguments and return either std::string_view or const char*"
    );

    /*! @var provider
     *  @brief Callable object used to provide the represented string. */
    Provider provider;

    /*! @brief Constructs a string source from a callable provider.
     *  @param provider Callable object to store. */
    constexpr string_source(Provider provider) : provider(provider) {}

    /*! @brief Returns the string produced by a `std::string_view` provider.
     *  @return String view returned by the stored provider. */
    [[nodiscard]] constexpr std::string_view to_string_view() const
        requires(DRAUPNIR_CALLABLE(Provider, std::string_view)) { return provider(); }

    /*! @brief Returns a string view over the string produced by a C-string provider.
     *  @return String view constructed from the null-terminated character sequence returned by the provider.
     * @pre The provider must return a non-null pointer to a null-terminated character sequence. */
    [[nodiscard]] constexpr std::string_view to_string_view() const
        requires(DRAUPNIR_CALLABLE(Provider, const char*)) { return std::string_view(provider()); }

#if defined(QT_CORE_LIB)
    /*! @brief Materializes the represented string as a `QString`.
     *  @return QString containing the UTF-8 decoded contents of the represented string. */
    [[nodiscard]] QString toQString() const {
        const std::string_view view = to_string_view();
        return QString::fromUtf8(view.data(), static_cast<int>(view.size()));
    }
#endif // QT_CORE_LIB
};

/*! @brief String-literal specialization of @ref string_source.
 *  @tparam N Size of the stored character array, including its terminating null character.
 *
 *  @details This specialization owns a copy of the supplied character array.
 *           The terminating null character is preserved in storage but excluded from the view returned by
 *           @ref to_string_view(). */

template<std::size_t N>
struct string_source<void, N>
{
    /*! @var data
     *  @brief Character storage containing the represented string including its terminating null character. */
    char data[N];

    /*! @brief Constructs a string source from a character array.
     *  @param string Character array to copy into internal storage. */
    constexpr string_source(const char (&string)[N]) {
        std::copy_n(string, N, data);
    }

    /*! @brief Returns a view of the stored string.
     *  @return String view spanning the stored characters excluding the terminating null character. */
    [[nodiscard]] constexpr std::string_view to_string_view() const {
        return {data, N - 1};
    }

#if defined(QT_CORE_LIB)
    /*! @brief Materializes the stored string as a `QString`.
     *  @return QString containing the UTF-8 decoded contents of the stored character sequence. */
    [[nodiscard]] QString toQString() const {
        return QString::fromUtf8(data, static_cast<int>(N - 1));
    }
#endif // QT_CORE_LIB
};

/*! @brief Deduction guide for constructing @ref string_source from a character array.
 *  @tparam N Size of the source character array including its terminating null character. */
template<std::size_t N>
string_source(const char (&)[N])
    -> string_source<void, N>;

/*! @brief Deduction guide for constructing @ref string_source from a callable provider.
 *  @tparam Provider Callable provider type. */

template<class Provider>
string_source(Provider)
    -> string_source<Provider, 0>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_ADAPTERS_STRING_SOURCE_H
