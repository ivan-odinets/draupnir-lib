/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#include "draupnir/logging/messages/MessageViewItemFields.h"
#include "draupnir/settings_registry/serialization/values/EnumFlagsSerializerTemplate.h"

#include <QtTest>

using namespace Draupnir::Logging;

/*! @class MessageViewItemFieldsTest tests/modules/messages/unit/MessageViewItemFieldsTest.cpp
 *  @ingroup MessagesTests
 *  @brief Unit test for @ref Draupnir::Messages::MessageViewItemFields class. */

class MessageViewItemFieldsTest final : public QObject
{
    Q_OBJECT
private slots:
    void test_to_config_string_data() {
        QTest::addColumn<MessageViewItemFields>("value");
        QTest::addColumn<QString>("result");

        QTest::newRow("0") <<
            MessageViewItemFields(MessageViewItemField::Value::What) <<
            QString("what");
        QTest::newRow("1") <<
            MessageViewItemFields(MessageViewItemField::Value::Brief) <<
            QString("brief");
        QTest::newRow("2") <<
            MessageViewItemFields(MessageViewItemField::Value::Icon) <<
            QString("icon");
        QTest::newRow("3") <<
            MessageViewItemFields(MessageViewItemField::Value::DateTime) <<
            QString("date-time");
        QTest::newRow("4") <<
            MessageViewItemFields(MessageViewItemFields::All) <<
            QString(MessageViewItemFields::allConfigToken());
        QTest::newRow("5") <<
            MessageViewItemFields(static_cast<MessageViewItemFields::primitive_integer>(
                MessageViewItemField::Brief | MessageViewItemField::What)) <<
            QString("brief,what");
    }

    void test_to_config_string() {
        QFETCH(MessageViewItemFields, value);
        QFETCH(QString, result);

        const auto actual = MessageViewItemFields::toConfigString(value);
        QCOMPARE(actual, result);
    }

    void test_from_config_string_success_data() {
        QTest::addColumn<QString>("value");
        QTest::addColumn<MessageViewItemFields>("result");

        QTest::newRow("0") <<
            QString("brief") <<
            MessageViewItemFields(MessageViewItemField::Brief);
        QTest::newRow("1") <<
            QString("what") <<
            MessageViewItemFields(MessageViewItemField::What);
        QTest::newRow("2") <<
            QString("icon") <<
            MessageViewItemFields(MessageViewItemField::Icon);
        QTest::newRow("3") <<
            QString("date-time") <<
            MessageViewItemFields(MessageViewItemField::DateTime);
        QTest::newRow("4") <<
            QString("brief,what") <<
            MessageViewItemFields(static_cast<MessageViewItemFields::primitive_integer>(
                MessageViewItemField::Brief | MessageViewItemField::What));
        QTest::newRow("5") <<
            QString("what,brief") <<
            MessageViewItemFields(static_cast<MessageViewItemFields::primitive_integer>(
                MessageViewItemField::Brief | MessageViewItemField::What));
        QTest::newRow("6") <<
            QString("brief,what,icon,date-time") <<
            MessageViewItemFields(MessageViewItemFields::All);
        QTest::newRow("7") <<
            QString("all") <<
            MessageViewItemFields(MessageViewItemFields::All);
    }

    void test_from_config_string_success() {
        QFETCH(QString, value);
        QFETCH(MessageViewItemFields, result);

        const auto actual = MessageViewItemFields::fromConfigString(value);
        QVERIFY(actual.has_value());
        QCOMPARE(actual.value(), result);
    }

    void test_from_config_string_failure_data() {
        QTest::addColumn<QString>("value");

        QTest::newRow("0") << QString("blah");
        QTest::newRow("1") << QString("icon,all");
        QTest::newRow("2") << QString("all,all");
        QTest::newRow("3") << QString("brief,brief");
        QTest::newRow("4") << QString("brief,");
        QTest::newRow("5") << QString(",");
        QTest::newRow("5") << QString(",brief");
        QTest::newRow("6") << QString(",brief,");
        QTest::newRow("7") << QString("blah,brief");
    }

    void test_from_config_string_failure() {
        QFETCH(QString, value);
        QVERIFY(MessageViewItemFields::fromConfigString(value).has_value() == false);
    }
};

QTEST_MAIN(MessageViewItemFieldsTest)

#include "MessageViewItemFieldsTest.moc"
