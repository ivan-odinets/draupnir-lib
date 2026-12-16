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

#include "draupnir/utils/type_wrappers/fixed_string.h"

namespace draupnir::utils
{

/*! @struct string_source draupnir/utils/adapters/string_source.h
 *  @ingroup Utils
 *  @brief Adapts different string representations and string-producing providers to a uniform string-view interface.
 *  @tparam Source Type of the stored string representation or callable provider.
 *
 *  @details The supported source representations are:
 *           - @ref basic_fixed_string;
 *           - `std::basic_string_view`;
 *           - a pointer to a null-terminated character sequence;
 *           - a nullary callable returning a compatible string representation.
 *
 *           String literals are automatically converted into @ref basic_fixed_string instances through class template
 *           argument deduction. Callable providers are stored directly and invoked whenever the represented string
 *           is requested.
 *
 *           All supported representations are normalized into a corresponding `std::basic_string_view`, preserving
 *           the character type and character traits of the source representation.
 *
 *           When `Source` satisfies the structural type requirements and the remaining non-type template argument
 *           requirements are met, `string_source` can be used as a deduced class-type non-type template parameter.
 *
 *           Example:
 *           @code{.cpp}
 *           template<string_source Text>
 *           struct example {};
 *
 *           using Literal = example<"literal">;
 *           using WideLiteral = example<L"literal">;
 *           using Utf16Literal = example<u"literal">;
 *           using StringViewProvider = example<[] { return std::string_view{"provided"}; }>;
 *           using CStringProvider = example<[] { return "provided"; }>;
 *           @endcode
 *
 *           When Qt Core is available, @ref to_qstring() additionally provides conversion into an owning `QString`.
 *
 * @note The represented string is not necessarily owned by this adapter. Ownership and lifetime depend on the stored source
 *       representation.
 * @note Callable providers must be invocable without arguments on a const object.
 * @note Compile-time string access requires the underlying source and its operations to be usable in constant expressions. */

template<class Source>
struct string_source
{
private:
    /*! @brief Returns the supplied string view without modification.
     *  @tparam Char Character type of the supplied view.
     *  @tparam Traits Character traits type of the supplied view.
     *  @param view String view to normalize.
     *  @return A copy of the supplied string view. */
    template<class Char, class Traits>
    [[nodiscard]] static constexpr auto _as_view(std::basic_string_view<Char, Traits> view) { return view; }

    /*! @brief Constructs a string view over a null-terminated character sequence.
     *  @tparam Char Character type of the supplied sequence.
     *  @param source Pointer to the character sequence.
     *  @return Non-owning string view over the supplied sequence, excluding its terminating null character.
     * @pre `source` must point to a valid null-terminated character sequence. */
    template<class Char>
    [[nodiscard]] static constexpr auto _as_view(const Char* source) { return std::basic_string_view<Char>{source}; }

    /*! @brief Obtains a string view over the supplied fixed string.
     *  @tparam N Number of character code units represented by the fixed string.
     *  @tparam Char Character type of the fixed string.
     *  @tparam Traits Character traits type of the fixed string.
     *  @param value Fixed string to normalize.
     *  @return Non-owning view of the character storage owned by `value`. */
    template<std::size_t N, class Char, class Traits>
    [[nodiscard]] static constexpr auto _as_view(const basic_fixed_string<N, Char, Traits>& value) {
        return value.to_string_view();
    }

    /*! @brief Prohibits obtaining a string view from a temporary fixed string.
     *  @details Prevents a callable returning a fixed string by value from producing a view referring to an already destroyed
     *           temporary object. */
    template<std::size_t N, class Char, class Traits>
    static auto _as_view(const basic_fixed_string<N, Char, Traits>&&) = delete;

    /*! @brief Invokes a callable provider and normalizes its result into a string view.
     *  @tparam Provider Callable provider type.
     *  @param value Provider to invoke.
     *  @return String view obtained from the result of invoking `value`.
     *  @details This overload is available only when the result of invoking the provider can be handled by a compatible @ref
     *           _as_view() overload.
     *
     *           Providers returning fixed strings by value are intentionally rejected. */
    template<class Provider>
    [[nodiscard]] static constexpr auto _as_view(const Provider& value)
        requires requires { _as_view(value()); }
    {
        return _as_view(value());
    }

    static_assert(requires(const Source& value) { _as_view(value); },
        "string_source requires a compatible string source.");

public:
    /*! @brief String view type produced by the stored source representation. */
    using view_type = decltype(_as_view(std::declval<const Source&>()));

    /*! @brief Character type of the represented string. */
    using char_type = view_type::value_type;

    /*! @brief Character traits type of the represented string. */
    using traits_type = view_type::traits_type;

    /*! @brief Size type used by the represented string view. */
    using size_type = view_type::size_type;

    /*! @brief Owning string type corresponding to the character type and character traits of the represented string. */
    using string_type = std::basic_string<char_type, traits_type>;

    /*! @var source
     *  @brief Stored string representation or callable source.
     *  @details The stored object is used to obtain the represented string whenever string access is requested.
     *
     *           This member is public to preserve structural type compatibility when `Source` satisfies
     *           the corresponding structural type requirements. */
    Source source;

    /*! @brief Constructs a string source from a character array.
     *  @tparam Char Character type of the supplied array.
     *  @tparam N Size of the supplied array, including its terminating null character.
     *  @param string Character array used to initialize the stored source.
     *  @details This constructor is available when `Source` is constructible from the supplied character array.
     *           In combination with the character-array deduction guide, it allows string literals to be
     *           passed directly as non-type template arguments. */
    template<class Char, std::size_t N>
        requires std::constructible_from<Source, const Char (&)[N]>
    constexpr string_source(const Char (&string)[N]) : source(string) {}

    /*! @brief Constructs a string source from a compatible source object.
     *  @param provider String representation or callable provider to store.
     *  @details The supplied object is copied into the adapter. The represented character data is not necessarily
     *           copied, depending on the semantics of `Source`. */
    constexpr string_source(Source provider) : source(provider) {}

    /*! @brief Returns a string view over the represented string.
     *  @return Non-owning string view preserving the character type and character traits of the source.
     *  @details The stored source representation is normalized through the appropriate @ref _as_view() overload. If the stored
     *           source is a callable provider, it is invoked on every call to this method.
     * @pre Any character pointer obtained from the source must point to a valid null-terminated character sequence.
     * @warning The returned view does not extend the lifetime of the underlying character storage. The referenced character data
     *          must remain valid for the duration of its use. */
    [[nodiscard]] constexpr view_type to_string_view() const { return _as_view(source); }

    /*! @brief Materializes the represented string as an owning `std::basic_string`.
     *  @return An owning copy of the represented string, preserving its character type and character traits.
     *  @details The represented string is obtained through @ref to_string_view() and copied into a new
     *           @ref string_type instance without performing any character encoding conversion.
     *
     *           If the stored source is a callable provider, it is invoked on every call to this method.
     * @note The returned string is independent of the lifetime of the underlying character storage. */
    [[nodiscard]] string_type to_string() const { return string_type{to_string_view()}; }

#if defined(QT_CORE_LIB)
    /*! @brief Materializes the represented string as an owning `QString`.
     *  @return QString containing the converted contents of the represented string.
     *  @details The represented string is first obtained through @ref to_string_view() and then converted
     *           according to its character type:
     *           - `char` and `char8_t` are interpreted as UTF-8;
     *           - `char16_t` is interpreted as UTF-16;
     *           - `char32_t` is interpreted as UTF-32;
     *           - `wchar_t` is interpreted according to the platform-dependent wide-character representation
     *             supported by Qt.
     *
     *           Character types outside this supported set are rejected at compile time when this method
     *           is instantiated.
     *
     *           Conversion follows the corresponding QString conversion semantics and does not provide
     *           independent validation of the supplied Unicode data.
     * @pre The size of the represented string view must be representable as an `int`.
     * @note This method is available only when `QT_CORE_LIB` is defined. */
    [[nodiscard]] QString to_qstring() const {
        const auto view = to_string_view();
        Q_ASSERT(std::in_range<int>(view.size()));
        const auto size = static_cast<int>(view.size());

        if constexpr (std::same_as<char_type, char>)
            return QString::fromUtf8(view.data(), size);
        else if constexpr (std::same_as<char_type, char8_t>)
            return QString::fromUtf8(reinterpret_cast<const char*>(view.data()), size);
        else if constexpr (std::same_as<char_type, char16_t>)
            return QString::fromUtf16(view.data(), size);
        else if constexpr (std::same_as<char_type, char32_t>)
            return QString::fromUcs4(view.data(), size);
        else if constexpr (std::same_as<char_type, wchar_t>)
            return QString::fromWCharArray(view.data(), size);
        else
            static_assert(false, "Unsupported character type.");
    }
#endif // QT_CORE_LIB
};

/*! @brief Deduction guide for constructing @ref string_source from a character array.
 *  @tparam Char Character type of the supplied array.
 *  @tparam ArraySize Size of the supplied array, including its terminating null character.
 *
 *  @details The deduced source type is a @ref basic_fixed_string representing `ArraySize - 1`
 *           character code units, excluding the terminating null character. */
template<class Char, std::size_t ArraySize>
string_source(const Char (&)[ArraySize])
    -> string_source<draupnir::utils::basic_fixed_string<ArraySize - 1, Char>>;

/*! @brief Deduction guide for constructing @ref string_source from a compatible source object.
 *  @tparam Provider Type of the supplied string representation or callable provider.
 *  @details The supplied object type is used directly as the stored source type. */

template<class Provider>
string_source(Provider)
    -> string_source<Provider>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_ADAPTERS_STRING_SOURCE_H
