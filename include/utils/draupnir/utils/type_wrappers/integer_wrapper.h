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

#ifndef DRAUPNIR_UTILS_TYPE_WRAPPERS_INTEGER_WRAPPER_H
#define DRAUPNIR_UTILS_TYPE_WRAPPERS_INTEGER_WRAPPER_H

#include "draupnir/utils/concepts/constructibility_concepts.h"
#include "draupnir/utils/concepts/integer_concept.h"
#include "draupnir/utils/concepts/enum_or_integer_concept.h"
#include "draupnir/utils/meta/detectors/templates/is_tp_base_of.h"

namespace draupnir::utils
{

/*! @class integer_wrapper
 *  @headerfile draupnir/utils/type_wrappers/integer_wrapper.h
 *  @ingroup Utils
 *  @brief CRTP-based type-safe wrapper over an integer type.
 *  @tparam Integer Underlying integer storage type. Must satisfy @ref draupnir::utils::integer_concept.
 *  @tparam Derived Final wrapper type inheriting from this template.
 *
 *  @details `integer_wrapper<Integer, Derived>` provides an integer-like API while preserving type safety between different
 *           wrapper types. Objects of the same `Derived` type can be compared and combined with each other and can also
 *           interact with integer and unscoped enum values that can be brace-initialized into `Integer` without narrowing.
 *
 *           Different wrapper types are intentionally not interoperable.
 *
 *           Non-assignment arithmetic, bitwise, and shift operations follow the usual C++ integral promotion rules during
 *           evaluation. Their results are explicitly converted back to `Integer` before the resulting `Derived` object is
 *           constructed.
 *
 *           Usage:
 *           @code
 *           DRAUPNIR_DEFINE_WRAPPED_INTEGER(UserId, int)
 *           DRAUPNIR_DEFINE_WRAPPED_INTEGER(DeviceId, int)
 *
 *           UserId a{1};
 *           UserId b{2};
 *           DeviceId d{3};
 *
 *           a |= b;     // OK
 *           a |= 4;     // OK
 *           // a |= d;  // Error: different wrapper type
 *           @endcode
 *
 * @note This wrapper intentionally does not provide implicit conversion to the underlying integer type.
 * @note Scoped enumerations (`enum class`) are not implicitly accepted, consistently with the built-in integer types.
 * @todo Tests: Improve compile-time tests for this class to detect exact error strings. */

template<integer_concept Integer, class Derived>
class integer_wrapper
{
public:
    /*! @brief Alias for the underlying integer storage type. */
    using underlying_type = Integer;

    /*! @brief Constructs wrapper with zero value. */
    constexpr integer_wrapper() noexcept = default;

    /*! @brief Constructs the wrapper from a non-narrowing compatible integer or unscoped enum value.
     *  @tparam Other Source type. Must satisfy @ref draupnir::utils::enum_or_integer_concept and be brace-constructible into
     *          `Integer` without narrowing.
     *  @param value Initial value to store.
     *  @details The constructor participates in overload resolution only when `Integer{value}` is well-formed.
     *           Consequently, non-narrowing integer conversions are allowed while narrowing conversions are rejected at compile
     *           time. Scoped enumerations (`enum class`) are not implicitly accepted. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr integer_wrapper(Other value) noexcept:
        m_value{value} {}

    /*! @brief Assigns a non-narrowing compatible integer or unscoped enum value to the wrapper.
     *  @tparam Other Source type. Must satisfy @ref draupnir::utils::enum_or_integer_concept and be brace-constructible into
     *          `Integer` without narrowing.
     *  @param value New value to store.
     *  @return Reference to the derived wrapper object.
     *  @details The operator participates in overload resolution only when `Integer{value}` is well-formed, preventing implicit
     *           narrowing assignments such as assigning a `long` value to an `int`-backed wrapper. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator=(Other value) noexcept { m_value = value; return static_cast<Derived&>(*this); };

    /*! @brief Explicit conversion to `bool`. Returns `true` if `m_value != 0`, and `false` if `m_value == 0`. */
    constexpr explicit operator bool() const noexcept { return m_value != 0; }

    /*! @brief Returns the stored underlying value.
     *  @return Current wrapped integer value. */
    [[nodiscard]] constexpr Integer value() const noexcept { return m_value; }

    /*! @brief Compares the wrapper with a compatible integer or unscoped enum value for equality.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand integer or unscoped enum value.
     *  @return `true` if both operands compare equal, `false` otherwise. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    friend constexpr bool operator==(Derived lhs, Other rhs) noexcept { return lhs.m_value == rhs; }

    /*! @brief Compares a compatible integer or unscoped enum value with the wrapper for equality.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand integer or unscoped enum value.
     *  @param rhs Right-hand wrapper.
     *  @return `true` if both operands compare equal, `false` otherwise. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    friend constexpr bool operator==(Other lhs, Derived rhs) noexcept { return lhs == rhs.m_value; }

    /*! @brief Compares two wrappers of the same derived type for equality.
     *  @param lhs Left-hand side wrapper.
     *  @param rhs Right-hand side wrapper.
     *  @return `true` if both wrappers store the same underlying value, `false` otherwise. */
    friend constexpr bool operator==(Derived lhs, Derived rhs) noexcept { return lhs.m_value == rhs.m_value; }

    /*! @brief Performs three-way comparison between the wrapper and a compatible integer or unscoped enum value.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand integer or unscoped enum value.
     *  @return Result of the three-way comparison between the stored value and `rhs`. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    friend constexpr auto operator<=>(Derived lhs, Other rhs) noexcept { return lhs.m_value <=> rhs; }

    /*! @brief Performs three-way comparison between a compatible integer or unscoped enum value and the wrapper.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand integer or unscoped enum value.
     *  @param rhs Right-hand wrapper.
     *  @return Result of the three-way comparison between `lhs` and the stored value. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    friend constexpr auto operator<=>(Other lhs, Derived rhs) noexcept { return lhs <=> rhs.m_value; }

    /*! @brief Performs three-way comparison between two wrappers of the same derived type.
     *  @param lhs Left-hand side wrapper.
     *  @param rhs Right-hand side wrapper.
     *  @return Result of comparing the stored underlying values of both wrappers. */
    friend constexpr auto operator<=>(Derived lhs, Derived rhs) noexcept { return lhs.m_value <=> rhs.m_value; }

///@name Bitwise assignment operators.
///@{
    /*! @brief Applies bitwise AND with an integer or enum mask.
     *  @tparam Other Mask type.
     *  @param mask Right-hand side mask.
     *  @return Reference to the derived wrapper object. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator&=(const Other& mask) noexcept { m_value &= mask; return static_cast<Derived&>(*this); }

    /*! @brief Applies bitwise AND with another wrapper of the same derived type.
     *  @param mask Right-hand side wrapper.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator&=(const Derived& mask) noexcept { m_value &= mask.m_value; return static_cast<Derived&>(*this); }

    /*! @brief Applies bitwise OR with an integer or enum mask.
     *  @tparam Other Mask type.
     *  @param mask Right-hand side mask.
     *  @return Reference to the derived wrapper object. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator|=(const Other& mask) noexcept { m_value |= mask; return static_cast<Derived&>(*this); }

    /*! @brief Applies bitwise OR with another wrapper of the same derived type.
     *  @param mask Right-hand side wrapper.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator|=(const Derived& mask) noexcept { m_value |= mask.m_value; return static_cast<Derived&>(*this); }

    /*! @brief Applies bitwise XOR with an integer or enum mask.
     *  @tparam Other Mask type.
     *  @param mask Right-hand side mask.
     *  @return Reference to the derived wrapper object. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator^=(const Other& mask) noexcept { m_value ^= mask; return static_cast<Derived&>(*this); }

    /*! @brief Applies bitwise XOR with another wrapper of the same derived type.
     *  @param mask Right-hand side wrapper.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator^=(const Derived& mask) noexcept { m_value ^= mask.m_value; return static_cast<Derived&>(*this); }
///@}

///@name Bitwise non-assignment operators.
///@{
    /*! @brief Applies bitwise AND between a compatible integer or unscoped enum value and a wrapper.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand integer or unscoped enum value.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator&(Other lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs & rhs.m_value)}; }

    /*! @brief Applies bitwise AND between a wrapper and a compatible integer or unscoped enum value.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand integer or unscoped enum value.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator&(Derived lhs, Other rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value & rhs)}; }

    /*! @brief Applies bitwise AND between two wrappers of the same derived type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    [[nodiscard]] friend constexpr Derived operator&(Derived lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value & rhs.m_value)}; }

    /*! @brief Applies bitwise OR between a compatible integer or unscoped enum value and a wrapper.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand integer or unscoped enum value.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator|(Other lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs | rhs.m_value)}; }

    /*! @brief Applies bitwise OR between a wrapper and a compatible integer or unscoped enum value.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand integer or unscoped enum value.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator|(Derived lhs, Other rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value | rhs)}; }

    /*! @brief Applies bitwise OR between two wrappers of the same derived type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    [[nodiscard]] friend constexpr Derived operator|(Derived lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value | rhs.m_value)}; }

    /*! @brief Applies bitwise XOR between a compatible integer or unscoped enum value and a wrapper.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand integer or unscoped enum value.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator^(Other lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs ^ rhs.m_value)}; }

    /*! @brief Applies bitwise XOR between a wrapper and a compatible integer or unscoped enum value.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand integer or unscoped enum value.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator^(Derived lhs, Other rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value ^ rhs)}; }

    /*! @brief Applies bitwise XOR between two wrappers of the same derived type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result converted back to the underlying `Integer` type. */
    [[nodiscard]] friend constexpr Derived operator^(Derived lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value ^ rhs.m_value)}; }

    /*! @brief Returns the bitwise negation of the stored value.
     *  @return New wrapper containing the bitwise-negated value converted back to the underlying `Integer` type.
     *  @details Integral promotions may change the type of the intermediate expression. The result is explicitly converted back to
     *           `Integer` before constructing the returned wrapper. */
    [[nodiscard]] constexpr Derived operator~() const noexcept { return Derived{static_cast<Integer>(~m_value)}; }

    /*! @brief Checks whether the stored value is zero.
     *  @return `true` if stored value is zero, `false` otherwise. */
    constexpr bool operator!() const noexcept { return !m_value; }
///@}

///@name Assignment shift operators.
///@{
    /*! @brief Left-shifts the stored value by `shift` bits.
     *  @param shift Number of bits to shift to the left.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator<<=(int shift) noexcept { m_value <<= shift; return static_cast<Derived&>(*this); }

    /*! @brief Right-shifts the stored value by `shift` bits.
     *  @param shift Number of bits to shift to the right.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator>>=(int shift) noexcept { m_value >>= shift; return static_cast<Derived&>(*this); }
///@}

///@name Non-assignment shift operators.
///@{
    /*! @brief Returns a new wrapper with the stored value left-shifted by `shift` bits.
     *  @param shift Number of bits to shift to the left.
     *  @return New wrapper containing the shifted result converted back to the underlying `Integer` type.
     *  @details The shift expression follows the usual C++ integral promotion rules. Its result is explicitly converted back
     *           to `Integer` before constructing the returned wrapper. */
    [[nodiscard]] constexpr Derived operator<<(int shift) const noexcept { return Derived{static_cast<Integer>(m_value << shift)}; }

    /*! @brief Returns a new wrapper with the stored value right-shifted by `shift` bits.
     *  @param shift Number of bits to shift to the right.
     *  @return New wrapper containing the shifted result converted back to the underlying `Integer` type.
     *  @details The shift expression follows the usual C++ integral promotion rules. Its result is explicitly converted back
     *           to `Integer` before constructing the returned wrapper. */
    [[nodiscard]] constexpr Derived operator>>(int shift) const noexcept { return Derived{static_cast<Integer>(m_value >> shift)}; }
///@}

/// @name Arithmetic assignment operators
/// @details Compound assignment operators follow the semantics of the corresponding built-in integer compound assignment
///          operations, including conversion of the computed result back to the type of the left-hand operand.
/// @{
    /*! @brief Adds a raw integer-like value to the stored value.
     *  @tparam Other Right-hand operand type.
     *  @param value Right-hand operand.
     *  @return Reference to the derived wrapper object. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator+=(const Other& value) noexcept { m_value += value; return static_cast<Derived&>(*this); }

    /*! @brief Adds another wrapper of the same derived type to the stored value.
     *  @param value Right-hand wrapper.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator+=(const Derived& value) noexcept { m_value += value.m_value; return static_cast<Derived&>(*this); }

    /*! @brief Subtracts a raw integer-like value from the stored value.
     *  @tparam Other Right-hand operand type.
     *  @param value Right-hand operand.
     *  @return Reference to the derived wrapper object. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator-=(const Other& value) noexcept { m_value -= value; return static_cast<Derived&>(*this); }

    /*! @brief Subtracts another wrapper of the same derived type from the stored value.
     *  @param value Right-hand wrapper.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator-=(const Derived& value) noexcept { m_value -= value.m_value; return static_cast<Derived&>(*this); }

    /*! @brief Multiplies the stored value by a raw integer-like value.
     *  @tparam Other Right-hand operand type.
     *  @param value Right-hand operand.
     *  @return Reference to the derived wrapper object. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator*=(const Other& value) noexcept { m_value *= value; return static_cast<Derived&>(*this); }

    /*! @brief Multiplies the stored value by another wrapper of the same derived type.
     *  @param value Right-hand wrapper.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator*=(const Derived& value) noexcept { m_value *= value.m_value; return static_cast<Derived&>(*this); }

    /*! @brief Divides the stored value by a raw integer-like value.
     *  @tparam Other Right-hand operand type.
     *  @param value Right-hand operand.
     *  @return Reference to the derived wrapper object. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator/=(const Other& value) noexcept { m_value /= value; return static_cast<Derived&>(*this); }

    /*! @brief Divides the stored value by another wrapper of the same derived type.
     *  @param value Right-hand wrapper.
     *  @return Reference to the derived wrapper object. */
    constexpr Derived& operator/=(const Derived& value) noexcept { m_value /= value.m_value; return static_cast<Derived&>(*this); }

    /*! @brief Applies remainder assignment using a compatible integer or unscoped enum value.
     *  @tparam Other Right-hand operand type.
     *  @param value Divisor.
     *  @return Reference to the derived wrapper object.
     *  @details The operator participates in overload resolution only when `Other` can be brace-initialized into `Integer`
     *           without narrowing. The stored value is replaced with the remainder of division by `value`. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    constexpr Derived& operator%=(const Other& value) noexcept { m_value %= value; return static_cast<Derived&>(*this); }

    /*! @brief Applies remainder assignment using another wrapper of the same derived type.
     *  @param value Divisor wrapper.
     *  @return Reference to the derived wrapper object.
     *  @details The stored value is replaced with the remainder of division by the underlying value stored in `value`. */
    constexpr Derived& operator%=(const Derived& value) noexcept { m_value %= value.m_value; return static_cast<Derived&>(*this); }
///@}

/// @name Arithmetic non-assignment operators
/// @details Arithmetic expressions follow the usual C++ integral promotion and arithmetic conversion rules. The resulting
///          value is explicitly converted back to the underlying `Integer` type before the returned wrapper is constructed.
/// @{
    /*! @brief Returns the sum of a raw integer-like value and a wrapper.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand raw integer-like value.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator+(Other lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs + rhs.m_value)}; }

    /*! @brief Returns the sum of a wrapper and a raw integer-like value.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand raw integer-like value.
     *  @return New wrapper containing the result. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator+(Derived lhs, Other rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value + rhs)}; }

    /*! @brief Returns the sum of two wrappers of the same derived type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result. */
    [[nodiscard]] friend constexpr Derived operator+(Derived lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value + rhs.m_value)}; }

    /*! @brief Returns the result of subtracting a wrapper from a raw integer-like value.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand raw integer-like value.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator-(Other lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs - rhs.m_value)}; }

    /*! @brief Returns the result of subtracting a raw integer-like value from a wrapper.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand raw integer-like value.
     *  @return New wrapper containing the result. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator-(Derived lhs, Other rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value - rhs)}; }

    /*! @brief Returns the result of subtracting one wrapper from another wrapper of the same derived type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result. */
    [[nodiscard]] friend constexpr Derived operator-(Derived lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value - rhs.m_value)}; }

    /*! @brief Returns the product of a raw integer-like value and a wrapper.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand raw integer-like value.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator*(Other lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs * rhs.m_value)}; }

    /*! @brief Returns the product of a wrapper and a raw integer-like value.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand raw integer-like value.
     *  @return New wrapper containing the result. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator*(Derived lhs, Other rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value * rhs)}; }

    /*! @brief Returns the product of two wrappers of the same derived type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result. */
    [[nodiscard]] friend constexpr Derived operator*(Derived lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value * rhs.m_value)}; }

    /*! @brief Returns the result of dividing a raw integer-like value by a wrapper.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand raw integer-like value.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator/(Other lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs / rhs.m_value)}; }

    /*! @brief Returns the result of dividing a wrapper by a raw integer-like value.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand raw integer-like value.
     *  @return New wrapper containing the result. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator/(Derived lhs, Other rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value / rhs)}; }

    /*! @brief Returns the result of dividing one wrapper by another wrapper of the same derived type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the result. */
    [[nodiscard]] friend constexpr Derived operator/(Derived lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value / rhs.m_value)}; }

    /*! @brief Returns the remainder of dividing a compatible integer or unscoped enum value by a wrapper.
     *  @tparam Other Left-hand operand type.
     *  @param lhs Left-hand integer or unscoped enum value.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the remainder converted back to the underlying `Integer` type. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator%(Other lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs % rhs.m_value)}; }

    /*! @brief Returns the remainder of dividing a wrapper by a compatible integer or unscoped enum value.
     *  @tparam Other Right-hand operand type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand integer or unscoped enum value.
     *  @return New wrapper containing the remainder converted back to the underlying `Integer` type. */
    template<enum_or_integer_concept Other>
        requires(brace_constructible_from<Integer, Other>)
    [[nodiscard]] friend constexpr Derived operator%(Derived lhs, Other rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value % rhs)}; }

    /*! @brief Returns the remainder of dividing two wrappers of the same derived type.
     *  @param lhs Left-hand wrapper.
     *  @param rhs Right-hand wrapper.
     *  @return New wrapper containing the remainder converted back to the underlying `Integer` type. */
    [[nodiscard]] friend constexpr Derived operator%(Derived lhs, Derived rhs) noexcept { return Derived{static_cast<Integer>(lhs.m_value % rhs.m_value)}; }
///@}

protected:
    Integer m_value{};
};

/*! @concept integer_wrapper_concept draupnir/utils/type_wrappers/integer_wrapper.h
 *  @brief Concept satisfied by instantiations of @ref draupnir::utils::integer_wrapper.
 *  @tparam Candidate Type to test. */

template<class Candidate>
concept integer_wrapper_concept =
    draupnir::utils::is_tp_base_of_v<integer_wrapper,Candidate>;

}; // namespace draupnir::utils

/*! @brief Declares a named integer wrapper type based on @ref draupnir::utils::integer_wrapper.
 *  @param name Name of the wrapper class to declare.
 *  @param primitive Underlying integer storage type. */

#define DRAUPNIR_DEFINE_WRAPPED_INTEGER(name, primitive) \
class name : public draupnir::utils::integer_wrapper<primitive, name>          \
{                                                                              \
public:                                                                        \
    using draupnir::utils::integer_wrapper<primitive, name>::integer_wrapper;  \
    using draupnir::utils::integer_wrapper<primitive, name>::operator=;        \
};

#endif // DRAUPNIR_UTILS_TYPE_WRAPPERS_INTEGER_WRAPPER_H
