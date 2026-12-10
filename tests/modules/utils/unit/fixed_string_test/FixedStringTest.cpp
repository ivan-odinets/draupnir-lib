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

#include "draupnir/utils/type_wrappers/fixed_string.h"
#include "draupnir/utils/meta/detectors/templates/is_a1tp_instantiation.h"

#include <QtTest>

using namespace draupnir::utils;

template<draupnir::utils::fixed_string String>
class TemplateString
{
public:
    static QString toQString() {
        return QString::fromUtf8(std::string_view(String).data(), std::string_view(String).size());
    }
};

/*! @class FixedStringTest tests/modules/utils/unit/fixed_string/FixedStringTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for @ref draupnir::utils::fixed_string. */

class FixedStringTest : public QObject
{
    Q_OBJECT
private slots:
    void test_type_properties() {
        using EmptyString = fixed_string<0>;
        using OneString = decltype(fixed_string("one"));
        using OneStorage = decltype(fixed_string("one").data);

        // Deduction guide: "one" contains 3 characters, not 4.
        QVERIFY((std::is_same_v<OneString, fixed_string<3>>));

        // Storage contains one additional null terminator.
        QVERIFY(std::extent_v<OneStorage> == 4);
        QVERIFY(std::is_const_v<std::remove_extent_t<OneStorage>>);

        // Only the zero-sized string can be default-constructed.
        QVERIFY(std::is_default_constructible_v<EmptyString>);
        QVERIFY(!std::is_default_constructible_v<fixed_string<1>>);
        QVERIFY(!std::is_default_constructible_v<fixed_string<42>>);

        // Immutable value semantics.
        QVERIFY(std::is_copy_constructible_v<fixed_string<3>>);
        QVERIFY(!std::is_copy_assignable_v<fixed_string<3>>);

        // Array construction and concatenation are non-throwing.
        QVERIFY(noexcept(fixed_string("foo")));
        QVERIFY(noexcept(fixed_string("foo") + fixed_string("bar")));
        QVERIFY(noexcept(fixed_string("foo") + "bar"));

        // View construction performs runtime validation.
        QVERIFY(!noexcept(fixed_string<3>{std::string_view{"foo"}}));
    }

    void test_fixed_string_nttp() {
        // Direct construction from a string literal as NTTP.
        { using TemplatedString = TemplateString<"One">;
          QCOMPARE(TemplatedString::toQString(), QString("One")); }

        // Concatenated fixed_string remains suitable as an NTTP.
        { constexpr auto string = fixed_string("foo") + "_" + fixed_string("bar");
          using TemplatedString = TemplateString<string>;
          QCOMPARE(TemplatedString::toQString(),QString("foo_bar")); }

        // Kind-of-example: materialization from constexpr string_views, concatenation and subsequent use as an NTTP.
        { constexpr std::string_view category = "network";
          constexpr std::string_view level = "warning";
          constexpr auto settingKey = fixed_string<category.size()>{category} + "_" +
                fixed_string<level.size()>{level};
          using TemplatedString = TemplateString<settingKey>;
          QCOMPARE(TemplatedString::toQString(), QString("network_warning")); }
    }

    void test_constructors() {
        // Empty string.
        { constexpr fixed_string<0> string{};
          QVERIFY(string.size() == 0);
          QVERIFY(string.empty());
          QVERIFY(string.c_str()[0] == '\0');
          QVERIFY(string.to_string_view().empty()); }

        // Character array / string literal.
        { constexpr auto string = fixed_string("foobar");
          QVERIFY(string.size() == 6);
          QVERIFY(!string.empty());
          QVERIFY(string.to_string_view() == "foobar");
          QVERIFY(string.c_str()[6] == '\0'); }

        // Explicit character array.
        { constexpr char array[] = { 'f', 'o', 'o', '\0' };
          constexpr fixed_string<3> string{array};

          QVERIFY(string.size() == 3);
          QVERIFY(string.to_string_view() == "foo");
          QVERIFY(string.c_str()[3] == '\0'); }

        // Compile-time string_view.
        { constexpr std::string_view view = "foobar";
          constexpr fixed_string<view.size()> string{view};
          QVERIFY(string.size() == view.size());
          QVERIFY(string.to_string_view() == view);
          QVERIFY(string.c_str()[string.size()] == '\0'); }

        // Runtime string_view.
        { const std::string source = "foobar";
          const std::string_view view = source;
          const fixed_string<6> string{view};

          QVERIFY(string.to_string_view() == view);
          QCOMPARE(string.c_str()[string.size()], '\0'); }

        // fixed_string owns its contents rather than referencing the source.
        { std::string source = "foobar";
          const fixed_string<6> string(std::string_view{source});
          source[0] = 'X';
          source[1] = 'X';
          QVERIFY(string.to_string_view() == std::string_view{"foobar"}); }
    }

    void test_observers() {
        constexpr auto string = fixed_string("foobar");

        QVERIFY(string.size() == 6);
        QVERIFY(!string.empty());

        QVERIFY(string.data[0] == 'f');
        QVERIFY(string.data[1] == 'o');
        QVERIFY(string.data[2] == 'o');
        QVERIFY(string.data[3] == 'b');
        QVERIFY(string.data[4] == 'a');
        QVERIFY(string.data[5] == 'r');
        QVERIFY(string.data[6] == '\0');

        QVERIFY(string.to_string_view() == "foobar");
    }

    void test_fixed_string_literals() {
        using namespace draupnir::utils::literals;

        // Ordinary literal.
        { constexpr auto string = "one"_fs;
          using result_t = std::remove_cvref_t<decltype(string)>;
          QVERIFY((draupnir::utils::is_a1tp_instantiation_v<basic_fixed_string, result_t>));
          QVERIFY(string.size() == 3);
          QVERIFY(string.to_string_view() == "one");
          QVERIFY(string.c_str()[3] == '\0'); }

        // Empty literal.
        { constexpr auto string = ""_fs;
          QVERIFY(string.size() == 0);
          QVERIFY(string.empty());
          QVERIFY(string.c_str()[0] == '\0'); }

        // Embedded null characters must not truncate the fixed string.
        { constexpr auto string = "a\0b"_fs;
          QVERIFY(string.size() == 3);
          QVERIFY((string.to_string_view() == std::string_view{"a\0b", 3}));
          QVERIFY(string.data[0] == 'a');
          QVERIFY(string.data[1] == '\0');
          QVERIFY(string.data[2] == 'b');
          QVERIFY(string.data[3] == '\0'); }
    }

    void test_fixed_string_concatenation() {
        // Two fixed_strings.
        { constexpr auto concatenated = fixed_string("one") + fixed_string("two");
          QVERIFY((std::is_same_v<decltype(concatenated), const fixed_string<6>>));
          QVERIFY(concatenated.to_string_view() == "onetwo" );
          QVERIFY(concatenated.c_str()[6] == '\0'); }

        // fixed_string + C-style string.
        { constexpr auto concatenated = fixed_string("foo") + "bar";
          QVERIFY(concatenated.to_string_view() == "foobar");
          QVERIFY(concatenated.size() == 6); }

        // C-style string + fixed_string.
        { constexpr auto concatenated = "bar" + fixed_string("foo");
          QVERIFY(concatenated.to_string_view() == "barfoo");
          QVERIFY(concatenated.size() == 6); }

        // Empty + empty.
        { constexpr auto concatenated = fixed_string("") + fixed_string("");
          QVERIFY(concatenated.empty());
          QVERIFY(concatenated.size() == 0);
          QVERIFY(concatenated.c_str()[0] == '\0'); }

        // Empty + non-empty.
        { constexpr auto concatenated = fixed_string("") + fixed_string("foo");
          QVERIFY(concatenated.to_string_view() == "foo"); }

        // Non-empty + empty.
        { constexpr auto concatenated = fixed_string("foo") + fixed_string("");
          static_assert(concatenated.to_string_view() == "foo"); }

        // Chained concatenation.
        { constexpr auto concatenated = fixed_string("one") + "_" + fixed_string("two") + "_" + "three";
          QVERIFY(concatenated.to_string_view() == "one_two_three");
          QVERIFY(concatenated.size() == 13); }

        // Embedded nulls must survive concatenation.
        { constexpr auto concatenated = fixed_string("a\0b") + fixed_string("c\0d");
          QVERIFY(concatenated.size() == 6);
          QVERIFY((concatenated.to_string_view() == std::string_view{"a\0bc\0d", 6}));
          QVERIFY(concatenated.c_str()[6] == '\0'); }
    }

    void test_append() {
        // Compile-time string_view.
        { constexpr std::string_view suffix = "bar";
          constexpr auto appended = fixed_string("foo").append<suffix.size()>(suffix);
          QVERIFY(appended.size() == 6);
          QVERIFY(appended.to_string_view() == "foobar");
          QVERIFY(appended.c_str()[6] == '\0'); }

        // Empty string_view.
        { constexpr std::string_view suffix{};
          constexpr auto appended = fixed_string("foo").append<suffix.size()>(suffix);
          QVERIFY(appended.to_string_view() == "foo"); }

        // Runtime string_view with compile-time size.
        { const std::string suffixStorage = "bar";
          const std::string_view suffix = suffixStorage;
          const auto appended = fixed_string("foo").append<3>(suffix);
          QVERIFY(appended.to_string_view() == std::string_view{"foobar"}); }
    }

    void test_character_types() {
        // wchar_t construction.
        { constexpr auto string =
          basic_fixed_string(L"foobar");
          QVERIFY(string.size() == 6);
          QVERIFY(string.to_string_view() == std::wstring_view{L"foobar"});
          QVERIFY(string.c_str()[6] == L'\0'); }

        // wchar_t concatenation.
        { constexpr auto concatenated = basic_fixed_string(L"foo") + L"bar";
          QVERIFY(concatenated.to_string_view() == std::wstring_view(L"foobar")); }

        // char16_t.
        { constexpr auto concatenated = basic_fixed_string(u"foo") + u"bar";
          QVERIFY(concatenated.to_string_view() == std::u16string_view(u"foobar")); }
    }
};

QTEST_APPLESS_MAIN(FixedStringTest)

#include "FixedStringTest.moc"
