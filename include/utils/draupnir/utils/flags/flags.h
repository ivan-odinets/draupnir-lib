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

#ifndef DRAUPNIR_UTILS_FLAGS_FLAGS_BASE_H
#define DRAUPNIR_UTILS_FLAGS_FLAGS_BASE_H

#include <array>

#include "draupnir/utils/concepts/enum_or_integer_like_concept.h"
#include "draupnir/utils/meta/detectors/templates/is_t1ap_instantiation.h"
#include "draupnir/utils/meta/detectors/templates/is_t1ap_base_of.h"

namespace draupnir::utils
{

/*! @class flags draupnir/utils/flags/flags.h
 *  @ingroup Utils
 *  @brief Strongly constrained bitmask container for enum and integer-like types.
 *  @tparam Type Public mask type. Must satisfy @ref draupnir::utils::enum_or_integer_like_concept.
 *  @tparam SupportedFlags Optional compile-time set of known flag values.
 *
 *  @details The mask is stored internally using a primitive integer type derived from `Type`:
 *           - the underlying integer type for enum types;
 *           - the type itself for built-in integer types;
 *           - the declared underlying type for integer-wrapper types.
 *
 *           Construction and operations accept only values considered compatible with `Type`. Narrowing conversions and `bool` are
 *           rejected by the corresponding constraints.
 *
 *           `SupportedFlags` defines an optional compile-time registry used by @ref is_flag_known and @ref get_supported_flags. It
 *           does not restrict the bit patterns that may be stored in the object.
 *
 * @todo Feature: Add validation of arguments for test_flag / set_flag. */

template<enum_or_integer_like_concept Type, auto... SupportedFlags>
class flags
{
protected:
    using ThisType = flags<Type, SupportedFlags...>;

    template<class I>
    struct internal_storage_type_deductor;

    template<enum_concept I>
    struct internal_storage_type_deductor<I> { using type = std::underlying_type_t<I>; };

    template<integer_concept I>
    struct internal_storage_type_deductor<I> { using type = I; };

    template<integer_wrapper_concept I>
    struct internal_storage_type_deductor<I> { using type = I::underlying_type; };

    using internal_storage_type = internal_storage_type_deductor<Type>::type;

    template<class Other>
        requires(integer_concept<Type>)
    static consteval bool is_other_fitting() {
        if constexpr (integer_wrapper_concept<Other> || std::same_as<bool, Other>)
            return false;

        return brace_constructible_from<internal_storage_type, Other>;
    }

    template<class Other>
        requires(enum_concept<Type>)
    static consteval bool is_other_fitting() {
        if constexpr (enum_concept<Other>)
            return std::same_as<Type, Other>;

        if constexpr (std::same_as<bool, Other>)
            return false;

        if constexpr (integer_concept<Other>)
            return brace_constructible_from<internal_storage_type, Other>;;

        return brace_constructible_from<Type, Other>;
    }

    template<class Other>
        requires integer_wrapper_concept<Type>
    static consteval bool is_other_fitting() {
        if constexpr (integer_wrapper_concept<Other>)
            return std::same_as<Type, Other>;

        if constexpr (std::same_as<bool, Other>)
            return false;

        if constexpr (enum_or_integer_concept<Other>)
            return brace_constructible_from<internal_storage_type, Other>;

        return false;
    }

    template<class Other>
    static inline constexpr bool is_other_fitting_v = is_other_fitting<Other>();

    template<class Other>
    static inline constexpr internal_storage_type to_internal_storage(Other value) noexcept {
        if constexpr (std::is_same_v<Other, ThisType>) {
            return value.m_mask;
        } else if constexpr (integer_wrapper_concept<Other>) {
            return value.value();
        } else if constexpr (std::derived_from<Other, ThisType>){
            return value.value();
        } else {
            return value;
        }
    }

public:
    /*! @brief Primitive built-in integer type underlying the mask representation. */
    using primitive_integer = internal_storage_type;

    /*! @brief Type to be used as single flag representation. */
    using flag_type = Type;

    /*! @brief Contains `true` when at least one supported flag is provided to this @ref flags instantiation. */
    static constexpr bool has_supported_flags_v = sizeof...(SupportedFlags) > 0;

    /*! @brief Checks whether a value is present in the compile-time set of supported flags.
     *  @tparam Other Type of the flag value to inspect.
     *  @param flag Flag value to search for.
     *  @return `true` if `flag` compares equal to at least one value in `SupportedFlags...`, and `false` otherwise.
     *  @details This function is available only when at least one supported flag is specified and `Other` is compatible with the
     *           mask type. */
    template<typename Other>
        requires(is_other_fitting_v<Other> && has_supported_flags_v)
    static constexpr bool is_flag_known(Other flag) {
        return ((flag == SupportedFlags) || ...);
    }

    /*! @brief Checks whether a mask contains only compile-time supported flag bits.
     *  @tparam Other Type of the mask value to inspect.
     *  @param other Mask value to validate.
     *  @return `true` if every bit set in `other` is present in the combined mask formed by
     *          `SupportedFlags...`; `false` if `other` contains at least one unsupported bit.
     *  @details All values from `SupportedFlags...` are combined into a single supported-bits mask. The supplied value is then
     *           converted to the unsigned internal storage representation and checked for bits outside that mask.
     *
     *           Composite masks are valid when every set bit belongs to the supported set. Therefore, unlike @ref is_flag_known,
     *           this function does not require `other` to compare equal to one individual value from `SupportedFlags...`.
     *
     *           A zero mask is considered valid because it contains no unsupported bits.
     *
     *           The function is available only when `SupportedFlags...` is non-empty and `Other` is either compatible with the
     *           flag representation, the current flags specialization, or a type publicly derived from it. */
    template<typename Other>
        requires(
            has_supported_flags_v &&
            (is_other_fitting_v<Other> || std::same_as<Other, ThisType> || std::derived_from<Other, ThisType>)
        )
    static constexpr bool is_valid_mask(Other other) {
        using unsigned_storage = std::make_unsigned_t<internal_storage_type>;
        const auto mask = static_cast<unsigned_storage>(to_internal_storage(other));

        static constexpr auto supported_mask =
            (static_cast<unsigned_storage>(to_internal_storage(SupportedFlags)) | ...);

        return (mask & ~supported_mask) == 0;
    }

    /*! @brief Returns a mask containing all supported flags.
     *  @return Flags mask with every value from `SupportedFlags...` set.
     *  @details The mask is computed once per `flags` instantiation and reused on subsequent calls.
     *           This function is available only when `SupportedFlags...` is non-empty. */
    static constexpr flags get_supported_flags_mask()
        requires(has_supported_flags_v)
    {
        static constexpr flags result = [] {
            flags mask{};
            (mask.set_flag(SupportedFlags), ...);
            return mask;
        }();
        return result;
    }

    /*! @brief Returns the compile-time set of supported flags.
     *  @return `std::array<Type, sizeof...(SupportedFlags)>` containing the supported flag values in declaration order.
     *  @details This function is available only when `SupportedFlags...` is non-empty. */
    static constexpr std::array<Type, sizeof...(SupportedFlags)> get_supported_flags_array()
        requires(has_supported_flags_v)
    {
        return std::array{SupportedFlags...};
    }

///@name Constructors.
///@{
    /*! @brief Constructs an empty flags object.
     *  @details Initializes the underlying mask to `0`. */
    constexpr flags() noexcept = default;

    /*! @brief Constructs a flags object from a compatible mask value.
     *  @tparam Other Type of the source mask value.
     *  @param mask Initial mask value.
     *  @details `Other` must either satisfy the compatibility rules for `Type` or be the same flags type. Compatible values
     *           are converted to the internal primitive storage type without permitted narrowing conversions. */
    template<typename Other>
        requires(is_other_fitting_v<Other> || std::same_as<Other, ThisType> || std::derived_from<Other, ThisType>)
    constexpr flags(const Other& mask) noexcept:
        m_mask{to_internal_storage(mask)} {}
///@}

///@name Helpers.
///@{
    /*! @brief Explicit conversion to `bool`.
     *  @return `true` if `m_mask != 0`, and `false` if `m_mask == 0`. */
    [[nodiscard]] constexpr explicit operator bool() const noexcept { return bool(m_mask); }

    /*! @brief Returns the underlying mask value explicitly.
     *  @return Stored mask value */
    [[nodiscard]] constexpr primitive_integer value() const noexcept { return m_mask; }

    /*! @brief Checks whether any bit is set.
     *  @return `true` if mask is non-zero, `false` otherwise. */
    [[nodiscard]] constexpr bool any() const noexcept { return m_mask != primitive_integer{}; }

    /*! @brief Checks whether no bits are set.
     *  @return `true` if mask is zero, `false` otherwise. */
    [[nodiscard]] constexpr bool none() const noexcept { return m_mask == primitive_integer{}; }

    /*! @brief Checks if only one bit is set.
     *  @return `true` if mask contains only one bit set, `false` otherwise. */
    [[nodiscard]] constexpr bool is_single_bit_set() const noexcept {
        using unsigned_storage = std::make_unsigned_t<internal_storage_type>;
        const auto mask = static_cast<unsigned_storage>(m_mask);
        return mask != 0 && ((mask & (mask - 1)) == 0);
    }

    /*! @brief Checks whether this mask is a superset of another compatible mask.
     *  @tparam Other Type of the mask value to compare against.
     *  @param other Mask whose set bits must all be present in this mask.
     *  @return `true` if every bit set in `other` is also set in this mask, and `false` otherwise.
     * @note The empty mask is a subset of every mask, therefore `is_superset(0)` evaluates to `true`. */
    template<typename Other>
        requires(is_other_fitting_v<Other> || std::same_as<Other, ThisType> || std::derived_from<Other, ThisType>)
    [[nodiscard]] constexpr bool is_superset(Other other) const noexcept {
        const auto other_mask = to_internal_storage(other);
        return (this->m_mask & other_mask) == other_mask;
    }

    /*! @brief Checks whether this mask is a subset of another compatible mask.
     *  @tparam Other Type of the mask value to compare against.
     *  @param other Mask that must contain every bit set in this mask.
     *  @return `true` if every bit set in this mask is also set in `other`, and `false` otherwise.
     * @note An empty current mask is a subset of every mask and therefore always produces `true`. */
    template<typename Other>
        requires(is_other_fitting_v<Other> || std::same_as<Other, ThisType> || std::derived_from<Other, ThisType>)
    [[nodiscard]] constexpr bool is_subset(Other other) const noexcept {
        return (this->m_mask & to_internal_storage(other)) == this->m_mask;
    }

    /*! @brief Tests whether all bits from `flag` are set in the current mask.
     *  @param flag Bit pattern to test.
     *  @return `true` if all bits from `flag` are set.
     * @note Special case: if `flag == 0`, this returns `true` only if the stored mask is also zero. */
    template<typename Other>
        requires(is_other_fitting_v<Other>)
    constexpr bool test_flag(Other flag) const noexcept {
        const auto flag_mask = to_internal_storage(flag);
        return (m_mask & flag_mask) == flag_mask && (flag_mask != internal_storage_type{} || m_mask == flag_mask );
    }

    /*! @brief Sets or clears bits from `flag`.
     *  @param flag Bit pattern to modify.
     *  @param on If `true`, sets bits (`OR`). If `false`, clears bits (`AND` with `~flag`).
     *  @return `*this`. */
    template<typename Other>
        requires(is_other_fitting_v<Other>)
    constexpr flags& set_flag(Other flag, bool on = true) noexcept {
        const auto flag_mask = to_internal_storage(flag);
        return on ? (*this |= flag_mask) : (*this &= static_cast<internal_storage_type>(~flag_mask));
    }
///@}

///@name Comparison operators.
///@{
    /*! @brief Compares two compatible mask values for equality.
     *  @tparam Lhs Type of the left-hand operand.
     *  @tparam Rhs Type of the right-hand operand.
     *  @param lhs Left-hand mask value.@param rhs Right-hand mask value.
     *  @return `true` if both operands represent the same underlying mask value, and `false` otherwise. */
    template<typename Lhs, typename Rhs>
        requires(
            (is_other_fitting_v<Lhs>  || std::same_as<Lhs, ThisType> || std::derived_from<Lhs, ThisType>) &&
            (is_other_fitting_v<Rhs>  || std::same_as<Rhs, ThisType> || std::derived_from<Rhs, ThisType>)
        )
    [[nodiscard]] friend constexpr bool operator==(const Lhs& lhs, const Rhs& rhs) noexcept {
        const auto lhs_mask = to_internal_storage(lhs);
        const auto rhs_mask = to_internal_storage(rhs);
        return lhs_mask == rhs_mask;
    }

    /*! @brief Performs three-way comparison of two compatible mask values.
     *  @tparam Lhs Type of the left-hand operand.
     *  @tparam Rhs Type of the right-hand operand.
     *  @param lhs Left-hand mask value.
     *  @param rhs Right-hand mask value.
     *  @return Result of three-way comparison of the corresponding underlying mask values. */
    template<typename Lhs, typename Rhs>
        requires(
            (is_other_fitting_v<Lhs>  || std::same_as<Lhs, ThisType> || std::derived_from<Lhs, ThisType>) &&
            (is_other_fitting_v<Rhs>  || std::same_as<Rhs, ThisType> || std::derived_from<Rhs, ThisType>)
        )
    [[nodiscard]] friend constexpr auto operator<=>(const Lhs& lhs, const Rhs& rhs) noexcept {
        const auto lhs_mask = to_internal_storage(lhs);
        const auto rhs_mask = to_internal_storage(rhs);
        return lhs_mask <=> rhs_mask;
    }
///@}

///@name Bitwise assignment operators.
///@{
    /*! @brief ANDs the stored mask with another compatible mask value.
     *  @param mask Mask value to AND with.
     *  @return `*this`. */
    template<typename Other>
        requires(is_other_fitting_v<Other> || std::same_as<Other, ThisType> || std::derived_from<Other, ThisType>)
    constexpr flags& operator&=(Other mask) noexcept {
        m_mask &= to_internal_storage(mask);
        return *this;
    }

    /*! @brief ORs the stored mask with another compatible mask value.
     *  @param mask Mask value to OR with.
     *  @return `*this`. */
    template<typename Other>
        requires(is_other_fitting_v<Other> || std::same_as<Other, ThisType> || std::derived_from<Other, ThisType>)
    constexpr flags& operator|=(Other mask) noexcept {
        m_mask |= to_internal_storage(mask);
        return *this;
    }

    /*! @brief XORs the stored mask with another compatible mask value.
     *  @param mask Mask value to XOR with.
     *  @return `*this`. */
    template<typename Other>
        requires(is_other_fitting_v<Other> || std::same_as<Other, ThisType> || std::derived_from<Other, ThisType>)
    constexpr flags& operator^=(Other mask) noexcept {
        m_mask ^= to_internal_storage(mask);
        return *this;
    }
///@}

///@name Bitwise non-assignment operators.
///@{
    /*! @brief Returns result of bitwise AND with an another compatible mask value. */
    template<typename Lhs, typename Rhs>
        requires(
            (is_other_fitting_v<Lhs>  || std::same_as<Lhs, ThisType> || std::derived_from<Lhs, ThisType>) &&
            (is_other_fitting_v<Rhs>  || std::same_as<Rhs, ThisType> || std::derived_from<Rhs, ThisType>)
        )
    [[nodiscard]] friend constexpr flags operator&(Lhs lhs, Rhs rhs) noexcept {
        const auto lhs_mask = to_internal_storage(lhs);
        const auto rhs_mask = to_internal_storage(rhs);
        return flags{static_cast<internal_storage_type>(lhs_mask & rhs_mask)};
    }

    /*! @brief Returns result of bitwise OR with an another compatible mask value. */
    template<typename Lhs, typename Rhs>
        requires(
            (is_other_fitting_v<Lhs>  || std::same_as<Lhs, ThisType> || std::derived_from<Lhs, ThisType>) &&
            (is_other_fitting_v<Rhs>  || std::same_as<Rhs, ThisType> || std::derived_from<Rhs, ThisType>)
        )
    [[nodiscard]] friend constexpr flags operator|(Lhs lhs, Rhs rhs) noexcept {
        const auto lhs_mask = to_internal_storage(lhs);
        const auto rhs_mask = to_internal_storage(rhs);
        return flags{static_cast<internal_storage_type>(lhs_mask | rhs_mask)};
    }

    /*! @brief Returns result of bitwise XOR with an another compatible mask value. */
    template<typename Lhs, typename Rhs>
        requires(
            (is_other_fitting_v<Lhs>  || std::same_as<Lhs, ThisType> || std::derived_from<Lhs, ThisType>) &&
            (is_other_fitting_v<Rhs>  || std::same_as<Rhs, ThisType> || std::derived_from<Rhs, ThisType>)
        )
    [[nodiscard]] friend constexpr flags operator^(Lhs lhs, Rhs rhs) noexcept {
        const auto lhs_mask = to_internal_storage(lhs);
        const auto rhs_mask = to_internal_storage(rhs);
        return flags{static_cast<internal_storage_type>(lhs_mask ^ rhs_mask)};
    }
///@}

    /*! @brief Returns bitwise negation of the stored value. */
    [[nodiscard]] constexpr flags operator~() const noexcept { return flags{static_cast<internal_storage_type>(~m_mask)}; }

    /*! @brief Checks whether the stored mask is zero.
     *  @return `true` if the stored mask is zero, `false` otherwise. */
    [[nodiscard]] constexpr bool operator!() const noexcept { return !m_mask; }

private:
    internal_storage_type m_mask{};
};

/*! @concept flags_concept
 *  @brief Concept satisfied by instantiations of @ref draupnir::utils::flags.
 *  @ingroup Utils
 *  @tparam Candidate Type to test. */

template<class Candidate>
concept flags_concept = draupnir::utils::is_t1ap_instantiation_v<flags, Candidate>;

/*! @concept flags_based_concept
 *  @brief Concept satisfied by children of @ref draupnir::utils::flags instantiations.
 *  @ingroup Utils
 *  @tparam Candidate Type to test. */

template<class Candidate>
concept flags_based_concept = draupnir::utils::is_t1ap_base_of_v<flags, Candidate>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_FLAGS_FLAGS_BASE_H
