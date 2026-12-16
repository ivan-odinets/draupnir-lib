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

#include "draupnir/utils/adapters/string_source.h"

#include <QtTest>

template<draupnir::utils::string_source String>
class TemplateString
{
public:
    static constexpr auto toStringView() { return String.to_string_view(); }
    static auto toString()               { return String.to_string(); }
    static QString toQString()           { return String.to_qstring(); }
};

/*! @class StringSourceTest tests/modules/utils/unit/string_source/StringSourceTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for @ref draupnir::utils::string_source. */

class StringSourceTest : public QObject
{
    Q_OBJECT
private slots:
    void test_fixed_string_nttp() {
        QCOMPARE(TemplateString<"One">::toQString(), QString("One"));
        QCOMPARE(TemplateString<L"Two">::toQString(), QString("Two"));
        QCOMPARE(TemplateString<u8"Three">::toQString(), QString("Three"));
        QCOMPARE(TemplateString<u"Four">::toQString(), QString("Four"));
        QCOMPARE(TemplateString<U"Five">::toQString(), QString("Five"));

        QCOMPARE(TemplateString<"">::toQString(), QString(""));

        using Explicit = TemplateString<draupnir::utils::fixed_string{"Six"}>;
        QCOMPARE(Explicit::toQString(), QString("Six"));
    }

    void test_callable_nttp() {
        using CString = TemplateString<[] { return "One"; }>;
        using StringView = TemplateString<[] { return std::string_view{"Two"}; }>;
        using WideCString = TemplateString<[] { return L"Three"; }>;
        using WideStringView = TemplateString<[] { return std::wstring_view{L"Four"}; }>;
        using Utf16StringView = TemplateString<[] { return std::u16string_view{u"Five"}; }>;

        QCOMPARE(CString::toQString(), QString("One"));
        QCOMPARE(StringView::toQString(), QString("Two"));
        QCOMPARE(WideCString::toQString(), QString("Three"));
        QCOMPARE(WideStringView::toQString(), QString("Four"));
        QCOMPARE(Utf16StringView::toQString(), QString("Five"));
    }

    void test_unicode_conversion() {
        const QString expected = QString("\u00E4\U0001F642");

        QCOMPARE(TemplateString<u8"\u00E4\U0001F642">::toQString(), expected);
        QCOMPARE(TemplateString<u"\u00E4\U0001F642">::toQString(), expected);
        QCOMPARE(TemplateString<U"\u00E4\U0001F642">::toQString(), expected);
        QCOMPARE(TemplateString<L"\u00E4\U0001F642">::toQString(), expected);
    }

    void test_stl_interface() {
        QCOMPARE(TemplateString<"One">::toStringView(), "One");
        QCOMPARE(TemplateString<L"Two">::toStringView(), L"Two");
        QCOMPARE(TemplateString<u8"Three">::toStringView(), u8"Three");
        QCOMPARE(TemplateString<u"Four">::toStringView(), u"Four");
        QCOMPARE(TemplateString<U"Five">::toStringView(), U"Five");

        static_assert(std::same_as<decltype(TemplateString<"One">::toStringView()), std::string_view>);
        static_assert(std::same_as<decltype(TemplateString<L"Two">::toStringView()), std::wstring_view>);
        static_assert(std::same_as<decltype(TemplateString<u"Three">::toString()), std::u16string>);

        QVERIFY(TemplateString<"One">::toString() == "One");
        QVERIFY(TemplateString<L"Two">::toString() == L"Two");
        QVERIFY(TemplateString<u"Three">::toString() == u"Three");
    }

    void test_runtime_provider() {
        std::string value = "First";
        const draupnir::utils::string_source source{ [&value] { return std::string_view{value}; } };

        QVERIFY(source.to_string_view() == "First");
        QCOMPARE(source.to_qstring(), QString("First"));

        const auto snapshot = source.to_string();
        value = "Second";

        QVERIFY(source.to_string_view() == "Second");
        QCOMPARE(source.to_qstring(), QString("Second"));
        QVERIFY(snapshot == "First");
    }
};

QTEST_APPLESS_MAIN(StringSourceTest)

#include "StringSourceTest.moc"
