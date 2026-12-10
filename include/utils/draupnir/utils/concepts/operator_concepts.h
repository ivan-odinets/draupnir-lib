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

#ifndef DRAUPNIR_UTILS_CONCEPTS_OPERATOR_CONCEPTS_H
#define DRAUPNIR_UTILS_CONCEPTS_OPERATOR_CONCEPTS_H

#include <concepts>
#include <compare>

/*! @file draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Provides concepts for constraining types by supported operators and their result types.
 *
 *  @details This file defines generic concepts for checking support for comparison, bitwise, arithmetic, shift, and
 *           compound-assignment operators.
 *
 *           Depending on the concept, constraints may require an operator to be available in one or both operand orders
 *           and may additionally require the resulting expression to have an exact specified type.
 *
 *           Non-mutating operator concepts are evaluated using const operands, while compound-assignment concepts require
 *           a mutable left-hand operand.
 * @todo Question: Finalize policy / naming for math and bitwise operators. */

namespace draupnir::utils
{

/*! @concept equal_comparable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when two types support equality and inequality comparison in both directions.
 *  @tparam First First compared type.
 *  @tparam Second Second compared type.
 *
 *  @details Satisfied when the expressions `first == second`, `second == first`, `first != second`, and `second != first` are all
 *           well-formed for `const First& first` and `const Second& second`, and each result type is exactly `bool`. */

template<class First, class Second>
concept equal_comparable =
    requires(const First& first, const Second& second) {
        { first == second } -> std::same_as<bool>;
        { second == first } -> std::same_as<bool>;
        { first != second } -> std::same_as<bool>;
        { second != first } -> std::same_as<bool>;
    };

/*! @concept strong_three_way_comparable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when two types support strong three-way comparison in both directions.
 *  @tparam First First compared type.
 *  @tparam Second Second compared type.
 *
 *  @details Satisfied when the expressions `first <=> second` and `second <=> first` are both well-formed for `const First& first` and
 *           `const Second& second`, and each result type is exactly `std::strong_ordering`. */

template<class First, class Second>
concept strong_three_way_comparable =
    requires(const First& first, const Second& second) {
        { first <=> second } -> std::same_as<std::strong_ordering>;
        { second <=> first } -> std::same_as<std::strong_ordering>;
    };

/*! @concept weak_three_way_comparable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when two types support weak three-way comparison in both directions.
 *  @tparam First First compared type.
 *  @tparam Second Second compared type.
 *
 *  @details Satisfied when the expressions `first <=> second` and `second <=> first` are both well-formed for `const First& first` and
 *           `const Second& second`, and each result type is exactly `std::weak_ordering`. */

template<class First, class Second>
concept weak_three_way_comparable =
    requires(const First& first, const Second& second) {
        { first <=> second } -> std::same_as<std::weak_ordering>;
        { second <=> first } -> std::same_as<std::weak_ordering>;
    };

/*! @concept partial_three_way_comparable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when two types support partial three-way comparison in both directions.
 *  @tparam First First compared type.
 *  @tparam Second Second compared type.
 *
 *  @details Satisfied when the expressions `first <=> second` and `second <=> first` are both well-formed for `const First& first`
 *           and `const Second& second`, and each result type is exactly `std::partial_ordering`. */

template<class First, class Second>
concept partial_three_way_comparable =
    requires(const First& first, const Second& second) {
        { first <=> second } -> std::same_as<std::partial_ordering>;
        { second <=> first } -> std::same_as<std::partial_ordering>;
    };

/*! @concept three_way_comparable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Checks whether two types support any three-way comparison in both directions.
 *  @tparam First The first compared type.
 *  @tparam Second The second compared type.
 *
 *  @details This concept requires that expressions `first <=> second` and `second <=> first` are both valid and return
 *           either `std::weak_ordering`, `std::strong_ordering` or `std::partial_ordering`. */

template<class First, class Second>
concept three_way_comparable =
    strong_three_way_comparable<First,Second> ||
    weak_three_way_comparable<First,Second> ||
    partial_three_way_comparable<First, Second>;

/*! @concept less_than_comparable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when two types support less-than comparison in both directions.
 *  @tparam First First compared type.
 *  @tparam Second Second compared type.
 *
 *  @details Satisfied when the expressions `first < second` and `second < first` are both well-formed for
 *           `const First& first` and `const Second& second`, and each result type is exactly `bool`. */

template<class First, class Second>
concept less_than_comparable =
    requires(const First& first, const Second& second) {
        { first < second } -> std::same_as<bool>;
        { second < first } -> std::same_as<bool>;
    };

/*! @concept bitwise_and_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when a value of `Second` can be bitwise-AND assigned to a value of `First`.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first &= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept bitwise_and_assignable =
    requires(First& first, const Second& second) {
        { first &= second } -> std::same_as<First&>;
    };

/*! @concept bitwise_or_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when a value of `Second` can be bitwise-OR assigned to a value of `First`.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first |= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept bitwise_or_assignable =
    requires(First& first, const Second& second) {
        { first |= second } -> std::same_as<First&>;
    };

/*! @concept bitwise_xor_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when a value of `Second` can be bitwise-XOR assigned to a value of `First`.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first ^= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept bitwise_xor_assignable =
    requires(First& first, const Second& second) {
        { first ^= second } -> std::same_as<First&>;
    };

/*! @concept bitwise_and_appliable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when bitwise AND can be applied to two types in both operand orders.
 *  @tparam First First operand type.
 *  @tparam Second Second operand type.
 *  @tparam Result Expected result type. Defaults to `First`.
 *
 *  @details Satisfied when both expressions `first & second` and `second & first` are well-formed for `const First& first`
 *           and `const Second& second`, and both result types are exactly `Result`. */

template<class First, class Second, class Result = First>
concept bitwise_and_appliable = requires(const First& first, const Second& second) {
    { first & second } -> std::same_as<Result>;
    { second & first } -> std::same_as<Result>;
};

/*! @concept bitwise_or_appliable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when bitwise OR can be applied to two types in both operand orders.
 *  @tparam First First operand type.
 *  @tparam Second Second operand type.
 *  @tparam Result Expected result type. Defaults to `First`.
 *
 *  @details Satisfied when both expressions `first | second` and `second | first` are well-formed for `const First& first`
 *           and `const Second& second`, and both result types are exactly `Result`. */

template<class First, class Second, class Result = First>
concept bitwise_or_appliable = requires(const First& first, const Second& second) {
    { first | second } -> std::same_as<Result>;
    { second | first } -> std::same_as<Result>;
};

/*! @concept bitwise_xor_appliable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when bitwise XOR can be applied to two types in both operand orders.
 *  @tparam First First operand type.
 *  @tparam Second Second operand type.
 *  @tparam Result Expected result type. Defaults to `First`.
 *
 *  @details Satisfied when both expressions `first ^ second` and `second ^ first` are well-formed for `const First& first`
 *           and `const Second& second`, and both result types are exactly `Result`. */

template<class First, class Second, class Result = First>
concept bitwise_xor_appliable = requires(const First& first, const Second& second) {
    { first ^ second } -> std::same_as<Result>;
    { second ^ first } -> std::same_as<Result>;
};

/*! @concept addable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when values of two types can be added and the result has the type of the left-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first + second` is well-formed for `const First& first`
 *           and `const Second& second`, and its result type is exactly `First`. */

template<class First, class Second>
concept addable =
    requires(const First& first, const Second& second) {
        { first + second } -> std::same_as<First>;
    };

/*! @concept subtractable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when values of two types can be subtracted and the result has the type of the left-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first - second` is well-formed for `const First& first` and `const Second& second`,
 *           and its result type is exactly `First`. */

template<class First, class Second>
concept subtractable =
    requires(const First& first, const Second& second) {
        { first - second } -> std::same_as<First>;
    };

/*! @concept multiplyable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when values of two types can be multiplied and the result has the type of the left-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first * second` is well-formed for `const First& first` and `const Second& second`,
 *           and its result type is exactly `First`. */

template<class First, class Second>
concept multiplyable =
    requires(const First& first, const Second& second) {
        { first * second } -> std::same_as<First>;
    };

/*! @concept dividable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when values of two types can be divided and the result has the type of the left-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first / second` is well-formed for `const First& first` and `const Second& second`,
 *           and its result type is exactly `First`. */

template<class First, class Second>
concept dividable =
    requires(const First& first, const Second& second) {
        { first / second } -> std::same_as<First>;
    };

/*! @concept remainder_dividable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the remainder operator can be applied to values of two types and the result has the type
 *         of the left-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first % second` is well-formed for `const First& first` and `const Second& second`,
 *           and its result type is exactly `First`. */

template<class First, class Second>
concept remainder_dividable =
    requires(const First& first, const Second& second) {
        { first % second } -> std::same_as<First>;
    };

/*! @concept left_shiftable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the left-hand operand can be left-shifted by the right-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first << second` is well-formed for `const First& first` and `const Second& second`,
 *           and its result type is exactly `First`. */

template<class First, class Second>
concept left_shiftable =
    requires(const First& first, const Second& second) {
        { first << second } -> std::same_as<First>;
    };

/*! @concept right_shiftable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the left-hand operand can be right-shifted by the right-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first >> second` is well-formed for `const First& first` and `const Second& second`,
 *           and its result type is exactly `First`. */

template<class First, class Second>
concept right_shiftable =
    requires(const First& first, const Second& second) {
        { first >> second } -> std::same_as<First>;
    };

/*! @concept add_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the right-hand operand can be added to and assigned into the left-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first += second` is well-formed for `First& first and `const Second& second`, and
 *           its result type is exactly `First&`. */

template<class First, class Second>
concept add_assignable =
    requires(First& first, const Second& second) {
        { first += second } -> std::same_as<First&>;
    };

/*! @concept subtract_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the right-hand operand can be subtracted from and assigned into the left-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first -= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept subtract_assignable =
    requires(First& first, const Second& second) {
        { first -= second } -> std::same_as<First&>;
    };

/*! @concept multiply_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the left-hand operand can be multiplied by and assigned using the right-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first *= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept multiply_assignable =
    requires(First& first, const Second& second) {
        { first *= second } -> std::same_as<First&>;
    };

/*! @concept divide_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the left-hand operand can be divided by and assigned using the right-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first /= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept divide_assignable =
    requires(First& first, const Second& second) {
        { first /= second } -> std::same_as<First&>;
    };

/*! @concept remainder_divide_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when remainder assignment can be applied to values of two types.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first %= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept remainder_divide_assignable =
    requires(First& first, const Second& second) {
        { first %= second } -> std::same_as<First&>;
    };

/*! @concept left_shift_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the left-hand operand can be left-shifted and assigned using the right-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first <<= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept left_shift_assignable =
    requires(First& first, const Second& second) {
        { first <<= second } -> std::same_as<First&>;
    };

/*! @concept right_shift_assignable draupnir/utils/concepts/operator_concepts.h
 *  @ingroup Utils
 *  @brief Concept satisfied when the left-hand operand can be right-shifted and assigned using the right-hand operand.
 *  @tparam First Left-hand operand type.
 *  @tparam Second Right-hand operand type.
 *
 *  @details Satisfied when the expression `first >>= second` is well-formed for `First& first` and `const Second& second`,
 *           and its result type is exactly `First&`. */

template<class First, class Second>
concept right_shift_assignable =
    requires(First& first, const Second& second) {
        { first >>= second } -> std::same_as<First&>;
    };

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_CONCEPTS_OPERATOR_CONCEPTS_H
