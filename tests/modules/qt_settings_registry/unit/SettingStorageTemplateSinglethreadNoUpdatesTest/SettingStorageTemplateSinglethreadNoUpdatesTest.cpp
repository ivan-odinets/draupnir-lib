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

#include "draupnir/qt_settings_registry/core/SettingStorageTemplate.h"
#include "draupnir/utils/meta/macro/expression_detection_macros.h"

#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"

#include <QtTest>

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    #error "SINGLETHREAD TEST IS MULTITHREAD"
#endif // DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
    #error "This test is supposed to check behaviour when notifications on setting updates are disabled."
#endif // DRAUPNIR_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES

/*! @class SettingStorageTemplateSinglethreadNoUpdatesTest tests/modules/settings_registry/unit/SettingStorageTemplateSinglethreadNoUpdatesTest/SettingStorageTemplateSinglethreadNoUpdatesTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit test for the @ref Draupnir::Settings::SettingStorageTemplate in a singlethread mode w/o updates. */

class SettingStorageTemplateSinglethreadNoUpdatesTest final : public QObject
{
    Q_OBJECT

public:
    static const QStringList stringListOne;

    using SettingStorage = Draupnir::Settings::SettingStorageTemplate<QStringListSettingTrait>;

    SettingStorage* settingStorage = nullptr;

private slots:
    void init() { settingStorage = new SettingStorage;}
    void cleanup() { delete settingStorage; settingStorage = nullptr; }

    void test_initialization() {
        QCOMPARE(settingStorage->get(), QStringListSettingTrait::defaultValue());
        QVERIFY(!(std::derived_from<SettingStorage, QObject>));
        QVERIFY(!(DRAUPNIR_INSTANCE_METHOD_CALLABLE(SettingStorage, valueChanged, void)));
    }

    void test_get_and_set() {
        // When
        settingStorage->set(stringListOne);
        // Than
        TYPE_COMPARE(decltype(settingStorage->get()), const QStringList&);
        QCOMPARE(settingStorage->get(), stringListOne);
    }
};

const QStringList SettingStorageTemplateSinglethreadNoUpdatesTest::stringListOne{ "ONE", "TWO", "MAYBE NOW BOOM!" };

QTEST_MAIN(SettingStorageTemplateSinglethreadNoUpdatesTest)

#include "SettingStorageTemplateSinglethreadNoUpdatesTest.moc"
