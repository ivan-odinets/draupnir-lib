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

#ifndef DRAUPNIR_UTILS_TYPE_WRAPPERS_FIXED_STRING_H
#define DRAUPNIR_UTILS_TYPE_WRAPPERS_FIXED_STRING_H

#include <cassert>
#include <string_view>
#include <stdexcept>

namespace draupnir::utils
{

/*! @class basic_fixed_string draupnir/utils/type_wrappers/fixed_string.h
 *  @ingroup Utils
 *  @brief Fixed-size structural string wrapper suitable for use as a non-type template parameter.
 *  @tparam N Number of characters in the wrapped string, excluding the terminating null character.
 *  @tparam Char Character type.
 *  @tparam Traits Character traits type used for character operations.
 *
 *  @details `basic_fixed_string` stores a string in inline character storage while preserving its compile-time value.
 *           Its structural representation allows instances to be used as non-type template parameters.
 *
 *           The internal storage contains `N + 1` characters including the terminating null character, while `size()` and
 *           conversion to `view_type` operate on the `N` string characters only.
 *
 *           Example:
 *           @code{.cpp}
 *           template<fixed_string String>
 *           struct tagged_string {};
 *
 *           using Example = tagged_string<"example">;
 *           @endcode
 *
 * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
 *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */

template<std::size_t N, class Char, class Traits = std::char_traits<Char>>
class basic_fixed_string
{
public:
    using value_type  = Char;
    using traits_type = Traits;
    using view_type   = std::basic_string_view<Char, Traits>;
    using size_type   = std::size_t;

    /*! @var data
     *  @brief Character storage containing the wrapped string including its terminating null character. */
    const Char data[N + 1]{};

    /*! @brief Constructs an empty fixed string. */
    constexpr basic_fixed_string() noexcept requires (N == 0) = default;

    /*! @brief Constructs a fixed string from a character array.
     *  @param string Character array to copy into internal storage.
     *  @details The complete array is copied, including its terminating null character. */
    constexpr basic_fixed_string(const Char (&string)[N + 1]) noexcept :
        basic_fixed_string(_validatedArray(string), std::make_index_sequence<N + 1>{})
    {}

    /*! @brief Constructs a fixed string from a string view.
     *  @param view String view containing exactly `N` characters.
     *  @details The view contents are copied into internal storage and followed by a terminating null character. */
    constexpr basic_fixed_string(const view_type& view) :
        basic_fixed_string(_validatedView(view), std::make_index_sequence<N>{})
    {}

    /*! @brief Returns the number of characters excluding the terminating null character. */
    [[nodiscard]] static constexpr size_type size() noexcept { return N; }

    /*! @brief Checks whether the wrapped string is empty. */
    [[nodiscard]] static constexpr bool empty() noexcept { return size() == 0; }

    /*! @brief Returns a pointer to the null-terminated character storage. */
    [[nodiscard]] constexpr const Char* c_str() const noexcept { return data; }

    /*! @brief Returns a non-owning view of the wrapped string.
     *  @return View spanning the stored characters excluding the terminating null character. */
    [[nodiscard]] constexpr operator view_type() const noexcept { return view_type(data, size()); }

    /*! @brief Returns a non-owning view of the wrapped string.
     *  @return View spanning the stored characters excluding the terminating null character. */
    [[nodiscard]] constexpr view_type to_string_view() const noexcept { return view_type(data, size()); }

    /*! @brief Appends a string view with a compile-time specified size.
     *  @tparam M Number of characters expected in the appended view.
     *  @param view String view to append.
     *  @return Fixed string containing this string followed by `view`.
     * @throws std::length_error If `view` does not contain exactly `M` characters. */
    template<std::size_t M>
    [[nodiscard]] constexpr auto append(const view_type& view) const {
        return *this + basic_fixed_string<M, Char, Traits>{view};
    }

    /*! @brief Concatenates this fixed string with another fixed string.
     *  @tparam M Number of characters in the appended fixed string.
     *  @param other Fixed string to append.
     *  @return Fixed string containing both operands. */
    template<std::size_t M>
    [[nodiscard]] constexpr auto operator+(const basic_fixed_string<M, Char, Traits>& other) const noexcept {
        return basic_fixed_string<N + M, Char, Traits>{*this, other};
    }

    /*! @brief Concatenates this fixed string with another fixed string.
     *  @tparam R Number of characters in the appended fixed string.
     *  @param other Char array to append.
     *  @return Fixed string containing both operands. */
    template<std::size_t R>
    [[nodiscard]] constexpr auto operator+(const Char (&right)[R]) const noexcept {
        return *this + basic_fixed_string<R - 1, Char, Traits>{right};
    }

private:
    template<std::size_t, class, class>
    friend class basic_fixed_string;

    [[nodiscard]] static constexpr view_type _validatedView(const view_type& view) {
        if (view.size() != N) {
            assert(false && "basic_fixed_string: string view size does not match fixed string size.");
            if consteval {
                throw std::length_error("basic_fixed_string: string view size does not match fixed string size.");
            };
        }
        return view;
    }

    [[nodiscard]] static constexpr decltype(auto) _validatedArray(const Char (&string)[N + 1]) {
        if (!Traits::eq(string[N], Char{})) {
            assert(Traits::eq(string[N], Char{}) && "basic_fixed_string: character array is not null-terminated.");
            if consteval {
                throw std::invalid_argument{ "basic_fixed_string: character array is not null-terminated."};
            }
        }
        return (string);
    }

    template<std::size_t LeftN, std::size_t RightN>
        requires (N == LeftN + RightN)
    constexpr basic_fixed_string(const basic_fixed_string<LeftN, Char, Traits>& left, const basic_fixed_string<RightN, Char, Traits>& right) noexcept :
        basic_fixed_string(left, right, std::make_index_sequence<LeftN>{}, std::make_index_sequence<RightN + 1>{})
    {}

    template<std::size_t... I>
    constexpr basic_fixed_string(const Char (&string)[N + 1], std::index_sequence<I...>) noexcept :
        data(string[I]...)
    {}

    template<std::size_t LeftN, std::size_t RightN, std::size_t... LeftIndex, std::size_t... RightIndex>
    constexpr basic_fixed_string(
        const basic_fixed_string<LeftN, Char, Traits>& left,
        const basic_fixed_string<RightN, Char, Traits>& right,
        std::index_sequence<LeftIndex...>,
        std::index_sequence<RightIndex...>
    ) noexcept :
        data(left.data[LeftIndex]..., right.data[RightIndex]...)
    {}

    template<std::size_t... I>
    constexpr basic_fixed_string(const view_type& view, std::index_sequence<I...>) noexcept :
        data(view[I]..., Char{})
    {}
};

template<std::size_t L, std::size_t R, class Char, class Traits>
[[nodiscard]] constexpr auto operator+(const Char (&left)[L], const basic_fixed_string<R, Char, Traits>& right) noexcept {
    return basic_fixed_string<L - 1, Char, Traits>(left) + right;
}

/*! @brief Deduction guide for constructing @ref basic_fixed_string from a character array.
 *  @tparam Char Character type.
 *  @tparam N Size of the source character array including its terminating null character. */

template<class Char, std::size_t N>
basic_fixed_string(const Char (&)[N])
    -> basic_fixed_string<N - 1, Char, std::char_traits<Char>>;

/*! @brief Convenience alias for a `char`-based @ref basic_fixed_string.
 *  @tparam N Number of characters in the wrapped string, excluding the terminating null character. */

template<std::size_t N>
using fixed_string = basic_fixed_string<N, char, std::char_traits<char>>;

namespace literals
{

template<basic_fixed_string String>
[[nodiscard]] consteval auto operator""_fs() noexcept { return String; }

} // namespace draupnir::utils::literals

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_TYPE_WRAPPERS_FIXED_STRING_H
