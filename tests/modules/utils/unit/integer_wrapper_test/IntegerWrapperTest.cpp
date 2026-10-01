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

#include "draupnir/utils/type_wrappers/integer_wrapper.h"
#include "draupnir/utils/concepts/operator_concepts.h"

#include <QtTest>

#include "draupnir-test/helpers/TypeHelpers.h"

DRAUPNIR_DEFINE_WRAPPED_INTEGER(FirstChild, int)
DRAUPNIR_DEFINE_WRAPPED_INTEGER(SecondChild, int)
DRAUPNIR_DEFINE_WRAPPED_INTEGER(ThirdChild, short)

/*! @class IntegerWrapperTest tests/modules/utils/unit/integer_wrapper_test/IntegerWrapperTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for @ref draupnir::utils::integer_wrapper. */

class IntegerWrapperTest final : public QObject
{
    Q_OBJECT
private:
    enum RandomEnum : int { One = 1, Two = 2 };
    enum class RandomEnumClass : int { One = 1, Two = 2 };

    static constexpr int firstArgument  = 0b0001'0001;
    static constexpr int secondArgument = 0b1000'0011;
    static constexpr int firstAndSecond = firstArgument & secondArgument;
    static constexpr int firstOrSecond  = firstArgument | secondArgument;
    static constexpr int firstXorSecond = firstArgument ^ secondArgument;

    static constexpr int firstArgumentShiftedLeft  = firstArgument << 1;
    static constexpr int firstArgumentShiftedRight = firstArgument >> 1;

private slots:
    void test_compile_time_properties() {
        // Underlying type for wrapper children
        TYPE_COMPARE(FirstChild::underlying_type, int);
        TYPE_COMPARE(ThirdChild::underlying_type, short);

        // Type identity, children
        QVERIFY((std::is_same_v<FirstChild, FirstChild>));
        QVERIFY(!(std::is_same_v<FirstChild, int>));
        QVERIFY(!(std::is_same_v<FirstChild, SecondChild>));
    }

    void test_constructor() {
        // What should be constructible
        QVERIFY(std::is_default_constructible_v<FirstChild>);
        QVERIFY((std::is_constructible_v<FirstChild, short>));
        QVERIFY((draupnir::utils::brace_constructible_from<FirstChild, short>));
        QVERIFY((std::is_constructible_v<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::brace_constructible_from<FirstChild, unsigned short>));
        QVERIFY((std::is_constructible_v<FirstChild, int>));
        QVERIFY((draupnir::utils::brace_constructible_from<FirstChild, int>));
        QVERIFY((std::is_constructible_v<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::brace_constructible_from<FirstChild, RandomEnum>));
        QVERIFY((std::is_constructible_v<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::brace_constructible_from<FirstChild, FirstChild>));
        QVERIFY((std::is_constructible_v<ThirdChild, short>));
        QVERIFY((draupnir::utils::brace_constructible_from<ThirdChild, short>));

        // What should be not constructible
        QVERIFY(!(std::is_constructible_v<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::brace_constructible_from<FirstChild, unsigned int>));
        QVERIFY(!(std::is_constructible_v<FirstChild, long>));
        QVERIFY(!(draupnir::utils::brace_constructible_from<FirstChild, long>));
        QVERIFY(!(std::is_constructible_v<FirstChild, float>));
        QVERIFY(!(draupnir::utils::brace_constructible_from<FirstChild, float>));
        QVERIFY(!(std::is_constructible_v<FirstChild, double>));
        QVERIFY(!(draupnir::utils::brace_constructible_from<FirstChild, double>));
        QVERIFY(!(std::is_constructible_v<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::brace_constructible_from<FirstChild, RandomEnumClass>));
        QVERIFY(!(std::is_constructible_v<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::brace_constructible_from<FirstChild, SecondChild>));
        QVERIFY(!(std::is_constructible_v<ThirdChild, int>));
        QVERIFY(!(draupnir::utils::brace_constructible_from<ThirdChild, int>));

        // Constructor w/o arguments
        FirstChild noArguments{};
        QCOMPARE(noArguments.value(), 0);

        // Short literal
        FirstChild shortLiteral(short(42));
        QCOMPARE(shortLiteral.value(), 42);

        // Int literal
        FirstChild intLiteral(42);
        QCOMPARE(intLiteral.value(), 42);

        // FirstChild from another firstChild
        FirstChild subchild(intLiteral);
        QCOMPARE(subchild.value(), 42);

        // FirstChild from enum
        FirstChild enumChild(RandomEnum::One);
        QCOMPARE(enumChild, RandomEnum::One);

        // ThirdChild from short
        ThirdChild thirdLiteral(short(42));
        QCOMPARE(thirdLiteral.value(), 42);
    }

    void test_assignment() {
        // What should be assignable
        QVERIFY((std::is_assignable_v<FirstChild, short>));
        QVERIFY((std::is_assignable_v<FirstChild, unsigned short>));
        QVERIFY((std::is_assignable_v<FirstChild, int>));
        QVERIFY((std::is_assignable_v<FirstChild, RandomEnum>));
        QVERIFY((std::is_assignable_v<FirstChild, FirstChild>));

        // What should be not assignable
        QVERIFY(!(std::is_assignable_v<FirstChild, long>));
        QVERIFY(!(std::is_assignable_v<FirstChild, unsigned int>));
        QVERIFY(!(std::is_assignable_v<FirstChild, RandomEnumClass>));
        QVERIFY(!(std::is_assignable_v<FirstChild, SecondChild>));
        QVERIFY(!(std::is_assignable_v<FirstChild, ThirdChild>));
        // Assigning numeric literal
        FirstChild child{};
        child = 42;
        QCOMPARE(child.value(), 42);

        // Assigning another first child
        FirstChild assignedChild{44};
        assignedChild = child;
        QCOMPARE(assignedChild.value(), 42);

        // Assigning short to ThirdChild
        ThirdChild assignedShort;
        assignedShort = short{42};
        QCOMPARE(assignedShort, short{42});
    }

    void test_comparing() {
        // What should be comparable
        QVERIFY((draupnir::utils::three_way_comparable<FirstChild, short>));
        QVERIFY((draupnir::utils::three_way_comparable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::three_way_comparable<FirstChild, int>));
        QVERIFY((draupnir::utils::three_way_comparable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::three_way_comparable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::three_way_comparable<ThirdChild, short>));

        // What should be not comparable
        QVERIFY(!(draupnir::utils::three_way_comparable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::three_way_comparable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::three_way_comparable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::three_way_comparable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::three_way_comparable<ThirdChild, int>));

        FirstChild one{42};
        FirstChild two{92};
        // Comparing with integer literal
        QVERIFY(one == 42);
        QVERIFY(one != 92);
        QVERIFY(42 == one);
        QVERIFY(92 != one);

        // Comparing with integer variable
        const int v = 50;
        QVERIFY(one < v);
        QVERIFY(v > one);
        QVERIFY(two > v);
        QVERIFY(v < two);

        // Comparing together
        QVERIFY(one == FirstChild{one.value()});
        QVERIFY(one != two);
        QVERIFY(one < two);
        QVERIFY(two > one);

        // Comparing ThirdChild
        ThirdChild shortOne{short(42)};
        ThirdChild shortTwo{short(92)};
        // Comparing with short variable?
        QVERIFY(shortOne == short(42));
        QVERIFY(shortOne != short(92));
        QVERIFY(short(42) == shortOne);
        QVERIFY(short(92) != shortOne);

        // Comparing together
        QVERIFY(shortOne == ThirdChild{shortOne.value()});
        QVERIFY(shortOne != shortTwo);
        QVERIFY(shortOne < shortTwo);
        QVERIFY(shortTwo > shortOne);
    }

    void test_assigning_bitwise_operators_with_integers() {
        // What should be bitwise AND assignable
        QVERIFY((draupnir::utils::bitwise_and_assignable<FirstChild, short>));
        QVERIFY((draupnir::utils::bitwise_and_assignable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::bitwise_and_assignable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::bitwise_and_assignable<FirstChild, FirstChild>));

        // What should be not bitwise AND assignable
        QVERIFY(!(draupnir::utils::bitwise_and_assignable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::bitwise_and_assignable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::bitwise_and_assignable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::bitwise_and_assignable<FirstChild, SecondChild>));

        // What should be bitwise OR assignable
        QVERIFY((draupnir::utils::bitwise_or_assignable<FirstChild, short>));
        QVERIFY((draupnir::utils::bitwise_or_assignable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::bitwise_or_assignable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::bitwise_or_assignable<FirstChild, FirstChild>));

        // What should be not bitwise OR assignable
        QVERIFY(!(draupnir::utils::bitwise_or_assignable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::bitwise_or_assignable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::bitwise_or_assignable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::bitwise_or_assignable<FirstChild, SecondChild>));

        // What should be bitwise XOR assignable
        QVERIFY((draupnir::utils::bitwise_xor_assignable<FirstChild, short>));
        QVERIFY((draupnir::utils::bitwise_xor_assignable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::bitwise_xor_assignable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::bitwise_xor_assignable<FirstChild, FirstChild>));

        // What should be not bitwise XOR assignable
        QVERIFY(!(draupnir::utils::bitwise_xor_assignable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::bitwise_xor_assignable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::bitwise_xor_assignable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::bitwise_xor_assignable<FirstChild, SecondChild>));

        FirstChild child{};
        ThirdChild shortChild{};

        // Test assigning bitwise AND operator for wrapper
        child = firstArgument;
        shortChild = short(firstArgument);
        child &= secondArgument;
        shortChild &= short(secondArgument);
        QCOMPARE(child, firstAndSecond);
        QCOMPARE(shortChild, short(firstAndSecond));

        // Test assigning bitwise OR operator for wrapper
        child = firstArgument;
        shortChild = short(firstArgument);
        child |= secondArgument;
        shortChild |= short(secondArgument);
        QCOMPARE(child, firstOrSecond);
        QCOMPARE(shortChild, short(firstOrSecond));

        // Test assigning bitwise XOR operator for wrapper
        child = firstArgument;
        shortChild = short(firstArgument);
        child ^= secondArgument;
        shortChild ^= short(secondArgument);
        QCOMPARE(child, firstXorSecond);
        QCOMPARE(shortChild, short(firstXorSecond));
    }

    void test_non_assigning_bitwise_operators_with_integers() {
        // What should be bitwise AND appliable
        QVERIFY((draupnir::utils::bitwise_and_appliable<FirstChild, short>));
        QVERIFY((draupnir::utils::bitwise_and_appliable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::bitwise_and_appliable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::bitwise_and_appliable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::bitwise_and_appliable<ThirdChild, short>));

        // What should be not bitwise AND appliable
        QVERIFY(!(draupnir::utils::bitwise_and_appliable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::bitwise_and_appliable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::bitwise_and_appliable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::bitwise_and_appliable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::bitwise_and_appliable<ThirdChild, int>));

        // What should be bitwise OR appliable
        QVERIFY((draupnir::utils::bitwise_or_appliable<FirstChild, short>));
        QVERIFY((draupnir::utils::bitwise_or_appliable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::bitwise_or_appliable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::bitwise_or_appliable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::bitwise_or_appliable<ThirdChild, short>));

        // What should be not bitwise OR appliable
        QVERIFY(!(draupnir::utils::bitwise_or_appliable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::bitwise_or_appliable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::bitwise_or_appliable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::bitwise_or_appliable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::bitwise_or_appliable<ThirdChild, int>));

        // What should be bitwise XOR appliable
        QVERIFY((draupnir::utils::bitwise_xor_appliable<FirstChild, short>));
        QVERIFY((draupnir::utils::bitwise_xor_appliable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::bitwise_xor_appliable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::bitwise_xor_appliable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::bitwise_xor_appliable<ThirdChild, short>));

        // What should be not bitwise XOR appliable
        QVERIFY(!(draupnir::utils::bitwise_xor_appliable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::bitwise_xor_appliable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::bitwise_xor_appliable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::bitwise_xor_appliable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::bitwise_xor_appliable<ThirdChild, int>));

        FirstChild child{};
        ThirdChild shortChild{};

        // Test non-assigning bitwise AND operator for wrapper
        child = firstArgument;
        shortChild = short(firstArgument);
        QCOMPARE(child &            secondArgument,  firstAndSecond);
        QCOMPARE(child & FirstChild{secondArgument}, firstAndSecond);
        QCOMPARE(shortChild &            short(secondArgument),  short(firstAndSecond));
        QCOMPARE(shortChild & ThirdChild{short(secondArgument)}, short(firstAndSecond));

        // Test non-assigning bitwise OR operator for wrapper
        child = firstArgument;
        shortChild = short(firstArgument);
        QCOMPARE(child |            secondArgument,  firstOrSecond);
        QCOMPARE(child | FirstChild{secondArgument}, firstOrSecond);
        QCOMPARE(shortChild |            short(secondArgument),  short(firstOrSecond));
        QCOMPARE(shortChild | ThirdChild{short(secondArgument)}, short(firstOrSecond));

        // Test non-assigning bitwise XOR operator for wrapper
        child = firstArgument;
        shortChild = short(firstArgument);
        QCOMPARE(child ^            secondArgument,  firstXorSecond);
        QCOMPARE(child ^ FirstChild{secondArgument}, firstXorSecond);
        QCOMPARE(shortChild ^            short(secondArgument),  short(firstXorSecond));
        QCOMPARE(shortChild ^ ThirdChild{short(secondArgument)}, short(firstXorSecond));
    }

    void test_assigning_bit_shift_operators() {
        FirstChild child{firstArgument};
        child <<= 1;
        QCOMPARE(child.value(), firstArgumentShiftedLeft);

        child = firstArgument;
        child >>= 1;
        QCOMPARE(child.value(), firstArgumentShiftedRight);
    }

    void test_non_assigning_bit_shift_operators() {
        FirstChild child{firstArgument};
        ThirdChild shortChild{short(firstArgument)};
        QCOMPARE(child << 1, firstArgumentShiftedLeft);
        QCOMPARE(shortChild << 1, short(firstArgumentShiftedLeft));

        child = firstArgument;
        shortChild = short(firstArgument);
        QCOMPARE(child >> 1, firstArgumentShiftedRight);
        QCOMPARE(shortChild >> 1, short(firstArgumentShiftedRight));
    }

    void test_unary_operators() {
        FirstChild child{42};
        ThirdChild shortChild{short{42}};

        QCOMPARE((~child).value(), static_cast<int>(~42));
        QCOMPARE((~shortChild).value(), static_cast<short>(~short{42}));

        QVERIFY(static_cast<bool>(child));
        QVERIFY(!FirstChild{});

        QVERIFY(static_cast<bool>(shortChild));
        QVERIFY(!ThirdChild{});
    }

    void test_non_assigning_arithmetic_operators() {
        // What should be addable
        QVERIFY((draupnir::utils::addable<FirstChild, short>));
        QVERIFY((draupnir::utils::addable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::addable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::addable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::addable<ThirdChild, short>));

        // What should be not addable
        QVERIFY(!(draupnir::utils::addable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::addable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::addable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::addable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::addable<ThirdChild, int>));

        // What should be subtractable
        QVERIFY((draupnir::utils::subtractable<FirstChild, short>));
        QVERIFY((draupnir::utils::subtractable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::subtractable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::subtractable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::subtractable<ThirdChild, short>));

        // What should be not subtractable
        QVERIFY(!(draupnir::utils::subtractable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::subtractable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::subtractable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::subtractable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::subtractable<ThirdChild, int>));

        // What should be multiplyable
        QVERIFY((draupnir::utils::multiplyable<FirstChild, short>));
        QVERIFY((draupnir::utils::multiplyable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::multiplyable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::multiplyable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::multiplyable<ThirdChild, short>));

        // What should be not multiplyable
        QVERIFY(!(draupnir::utils::multiplyable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::multiplyable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::multiplyable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::multiplyable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::multiplyable<ThirdChild, int>));

        // What should be dividable
        QVERIFY((draupnir::utils::dividable<FirstChild, short>));
        QVERIFY((draupnir::utils::dividable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::dividable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::dividable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::dividable<ThirdChild, short>));

        // What should be not dividable
        QVERIFY(!(draupnir::utils::dividable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::dividable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::dividable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::dividable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::dividable<ThirdChild, int>));

        // What should be remainder-dividable
        QVERIFY((draupnir::utils::remainder_dividable<FirstChild, short>));
        QVERIFY((draupnir::utils::remainder_dividable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::remainder_dividable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::remainder_dividable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::remainder_dividable<ThirdChild, short>));

        // What should be not remainder dividable
        QVERIFY(!(draupnir::utils::remainder_dividable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::remainder_dividable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::remainder_dividable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::remainder_dividable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::remainder_dividable<ThirdChild, int>));

        FirstChild child{42};
        QCOMPARE(child + 1, 43);
        QCOMPARE(1 + child, 43);
        QCOMPARE(child - 1, 41);
        QCOMPARE(1 - child, -41);
        QCOMPARE(child * 2, 84);
        QCOMPARE(2 * child, 84);
        QCOMPARE(child / 2, 21);
        QCOMPARE(84 / child, 2);
        QCOMPARE(child % 3, 0);
        QCOMPARE(85 % child, 1);

        ThirdChild shortChild{short(42)};
        QCOMPARE(shortChild + short(1), short(43));
        QCOMPARE(short(1) + shortChild, short(43));
        QCOMPARE(shortChild - short(1), short(41));
        QCOMPARE(short(1) - shortChild, short(-41));
        QCOMPARE(shortChild * short(2), short(84));
        QCOMPARE(short(2) * shortChild, short(84));
        QCOMPARE(shortChild / short(2), short(21));
        QCOMPARE(short(84) / shortChild, short(2));
        QCOMPARE(shortChild % short(3), short(0));
        QCOMPARE(short(86) % shortChild, short(2));

        ThirdChild one{short{42}};
        ThirdChild two{short{2}};

        QCOMPARE((one + two).value(), short{44});
        QCOMPARE((one - two).value(), short{40});
        QCOMPARE((one * two).value(), short{84});
        QCOMPARE((one / two).value(), short{21});
    }

    void test_assigning_arithmetic_operators() {
        // What should be add-assignable
        QVERIFY((draupnir::utils::add_assignable<FirstChild, short>));
        QVERIFY((draupnir::utils::add_assignable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::add_assignable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::add_assignable<FirstChild, FirstChild>));

        // What should be not add-assignable
        QVERIFY(!(draupnir::utils::add_assignable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::add_assignable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::add_assignable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::add_assignable<FirstChild, SecondChild>));

        // What should be subtract-assignable
        QVERIFY((draupnir::utils::subtract_assignable<FirstChild, short>));
        QVERIFY((draupnir::utils::subtract_assignable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::subtract_assignable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::subtract_assignable<FirstChild, FirstChild>));

        // What should be not subtract-assignable
        QVERIFY(!(draupnir::utils::subtract_assignable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::subtract_assignable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::subtract_assignable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::subtract_assignable<FirstChild, SecondChild>));

        // What should be multiply-assignable
        QVERIFY((draupnir::utils::multiply_assignable<FirstChild, short>));
        QVERIFY((draupnir::utils::multiply_assignable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::multiply_assignable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::multiply_assignable<FirstChild, FirstChild>));

        // What should be not multiply-assignable
        QVERIFY(!(draupnir::utils::multiply_assignable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::multiply_assignable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::multiply_assignable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::multiply_assignable<FirstChild, SecondChild>));

        // What should be divide-assignable
        QVERIFY((draupnir::utils::divide_assignable<FirstChild, short>));
        QVERIFY((draupnir::utils::divide_assignable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::divide_assignable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::divide_assignable<FirstChild, FirstChild>));

        // What should be not divide-assignable
        QVERIFY(!(draupnir::utils::divide_assignable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::divide_assignable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::divide_assignable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::divide_assignable<FirstChild, SecondChild>));

        // What should be remainder-divide-assignable
        QVERIFY((draupnir::utils::remainder_divide_assignable<FirstChild, short>));
        QVERIFY((draupnir::utils::remainder_divide_assignable<FirstChild, unsigned short>));
        QVERIFY((draupnir::utils::remainder_divide_assignable<FirstChild, RandomEnum>));
        QVERIFY((draupnir::utils::remainder_divide_assignable<FirstChild, FirstChild>));
        QVERIFY((draupnir::utils::remainder_divide_assignable<ThirdChild, short>));

        // What should be not remainder-divide-assignable
        QVERIFY(!(draupnir::utils::remainder_divide_assignable<FirstChild, unsigned int>));
        QVERIFY(!(draupnir::utils::remainder_divide_assignable<FirstChild, long>));
        QVERIFY(!(draupnir::utils::remainder_divide_assignable<FirstChild, RandomEnumClass>));
        QVERIFY(!(draupnir::utils::remainder_divide_assignable<FirstChild, SecondChild>));
        QVERIFY(!(draupnir::utils::remainder_divide_assignable<ThirdChild, int>));

        FirstChild child{42};
        child += 1;
        QCOMPARE(child, 43);

        child -= 2;
        QCOMPARE(child, 41);

        child *= 2;
        QCOMPARE(child, 82);

        child /= 2;
        QCOMPARE(child, 41);
    }
};

QTEST_APPLESS_MAIN(IntegerWrapperTest)

#include "IntegerWrapperTest.moc"
