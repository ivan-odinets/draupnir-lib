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

#include <QtTest>
#include <QCoreApplication>

#include "draupnir/logging/utils/MessageCategoriesRuntimeConfiguratorTemplate.h"
#include "draupnir/logging/traits/categories/DefaultMessageCategoryTrait.h"
#include "draupnir/logging/traits/categories/NetworkMessageCategoryTrait.h"

using namespace Draupnir::Logging;
using namespace Draupnir::Settings;

/*! @class MessageCategoriesSerializationIT tests/modules/messages/integration/MessageCategoriesSerializationIT.cpp
 *  @ingroup LoggingTests
 *  @brief Integration test for serialization of the @ref Draupnir::Messages::MessageCategories masks. */

class MessageCategoriesSerializationIT final : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase() {
        MessageCategoriesRuntimeConfiguratorTemplate<
            DefaultMessageCategoryTrait, NetworkMessageCategoryTrait
        >::configure();
    }

    void test_from_qvariant_success_data() {
        QTest::addColumn<QVariant>("sourceVariant");
        QTest::addColumn<MessageCategories>("result");

        QTest::addRow("1")
            << QVariant("default")
            << MessageCategories(DefaultMessageCategoryTrait::value());
        QTest::addRow("2")
            << QVariant("network")
            << MessageCategories(NetworkMessageCategoryTrait::value());
        QTest::addRow("3")
            << QVariant("default,network")
            << MessageCategories(
                NetworkMessageCategoryTrait::value() | DefaultMessageCategoryTrait::value()
            );
        QTest::addRow("4")
            << QVariant("network,default")
            << MessageCategories(
                   NetworkMessageCategoryTrait::value() | DefaultMessageCategoryTrait::value()
            );
        QTest::addRow("5")
            << QVariant("none")
            << MessageCategories(MessageCategories::None);
    }

    void test_from_qvariant_failure_data() {
        QTest::addColumn<QVariant>("sourceVariant");

        QTest::addRow("1")
            << QVariant();
        QTest::addRow("2")
            << QVariant(42);
        QTest::addRow("3")
            << QVariant("BlahBlahBlah");
        QTest::addRow("4")
            << QVariant("default,BlahBlahBlah");
        QTest::addRow("5")
            << QVariant("default,default");
        QTest::addRow("6")
            << QVariant("none,default");
        QTest::addRow("7")
            << QVariant("none,none");
    }

    void test_from_qvariant_failure() {
        QFETCH(QVariant, sourceVariant);

        const auto returnedResult = ValueSerializerTemplate<MessageCategories>::fromQVariant(sourceVariant);
        QVERIFY(returnedResult.has_value() == false);
    }

    void test_to_qvariant_data() {
        QTest::addColumn<MessageCategories>("mask");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("1") <<
            MessageCategories(DefaultMessageCategoryTrait::value()) <<
            QVariant("default");
        QTest::addRow("2") <<
            MessageCategories(NetworkMessageCategoryTrait::value()) <<
            QVariant("network");
        QTest::addRow("3") <<
            MessageCategories(
                DefaultMessageCategoryTrait::value() | NetworkMessageCategoryTrait::value()
            ) <<
            QVariant("default,network");
        QTest::addRow("4") <<
            MessageCategories(0ul) <<
            QVariant("none");
    }

    void test_to_qvariant() {
        QFETCH(MessageCategories, mask);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<MessageCategories>::toQVariant(mask);
        QCOMPARE(actual, result);
    }

};

QTEST_MAIN(MessageCategoriesSerializationIT)

#include "MessageCategoriesSerializationIT.moc"
