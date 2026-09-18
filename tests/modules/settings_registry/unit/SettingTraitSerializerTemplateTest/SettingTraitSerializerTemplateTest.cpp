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

#include "draupnir/settings_registry/serialization/SettingTraitSerializerTemplate.h"

#include "draupnir-test/mocks/SettingsBackendMockTemplate.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"
#include "draupnir-test/traits/settings/SizeSettingTraits.h"

using namespace Draupnir::Settings;

/*! @class SettingTraitSerializerTemplateTest tests/modules/settings_registry/unit/SettingTraitSerializerTemplateTest/SettingTraitSerializerTemplateTest.cpp
 *  @ingroup SettingsRegistryTests
 *  @brief Unit test for @ref Draupnir::Settings::SettingTraitSerializerTemplateTest.
 * @todo Tests: Add custom complex setting trait test. */

class SettingTraitSerializerTemplateTest final : public QObject
{
    Q_OBJECT
private:
    using MockBackend = SettingsBackendMockTemplate<
        QStringSettingTrait, QStringListSettingTrait, SizeSettingTrait
    >;

    using QStringSerializer = SettingTraitSerializerTemplate<
        MockBackend, QStringSettingTrait
    >;
    QString dummyString{"I Am The String"};

    using QStringListSerializer = SettingTraitSerializerTemplate<
        MockBackend, QStringListSettingTrait
    >;
    QStringList dummyStringList{
        "/etc/passwd",
        "/def/urandom",
        "/dev/ass"
    };

    using QSizeSerializer = SettingTraitSerializerTemplate<
        MockBackend, SizeSettingTrait
    >;

    MockBackend mockBackend;

private slots:
    void test_get_default_value() {
        using TestSerializer = Draupnir::Settings::SettingTraitSerializerTemplate<
            MockBackend,
            DoubleSettingTrait
        >;

        QCOMPARE(TestSerializer::get(&mockBackend), DoubleSettingTrait::defaultValue());
    }

    void test_set_and_get() {
        QStringSerializer::set(&mockBackend,dummyString);
        QCOMPARE(QStringSerializer::get(&mockBackend), dummyString);

        QStringListSerializer::set(&mockBackend, dummyStringList);
        QCOMPARE(QStringListSerializer::get(&mockBackend), dummyStringList);
    }

    void test_qsize_serialization() {
        const QSize dummySize{4242,4242};
        const QString dummySizeString{"4242x4242"};

        // Check if getter works fine
        mockBackend.setValue(SizeSettingTrait::key(), dummySizeString);
        QCOMPARE(QSizeSerializer::get(&mockBackend), dummySize);

        // Check if setter works fine
        mockBackend.setValue(SizeSettingTrait::key(), "");
        QSizeSerializer::set(&mockBackend, dummySize);
        QCOMPARE(mockBackend.value(SizeSettingTrait::key()).toString(), dummySizeString);
    }
};

QTEST_MAIN(SettingTraitSerializerTemplateTest)

#include "SettingTraitSerializerTemplateTest.moc"
