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

#include <QtTest>

#include "draupnir/settings_registry/core/SettingStorageTemplate.h"

#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"

#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    #error "MULTITHREAD TEST IS MULTITHREAD"
#endif

/*! @class SettingStorageTemplateSinglethreadTest tests/modules/settings_registry/unit/SettingStorageTemplateSinglethreadTest.cpp
 *  @ingroup SettingsRegistryTests
 *  @brief Unit test for the @ref Draupnir::Settings::SettingStorageTemplate in a singlethread mode. */

class SettingStorageTemplateSinglethreadTest final : public QObject
{
    Q_OBJECT

public:
    static const QStringList stringListOne;
    static const QStringList stringListTwo;

    Draupnir::Settings::SettingStorageTemplate<QStringListSettingTrait>* settingStorage = nullptr;

private slots:
    void init() { settingStorage = new Draupnir::Settings::SettingStorageTemplate<QStringListSettingTrait>;}
    void cleanup() { delete settingStorage; settingStorage = nullptr; }

    void test_initialization() {
        QCOMPARE(settingStorage->get(), QStringListSettingTrait::defaultValue());
    }

    void test_get_and_set() {
        // When
        settingStorage->set(stringListOne);
        // Than
        TYPE_COMPARE(decltype(settingStorage->get()), const QStringList&);
        QCOMPARE(settingStorage->get(), stringListOne);
    }

    void test_value_changed_updates() {
        // Given
        ValueReceiverProbeTemplate<void> probe;
        QObject::connect(settingStorage, &Draupnir::Settings::SettingStorageTemplateBase::valueChanged,
                         &probe, [&probe]() { probe.call(); });
        // When
        settingStorage->set(stringListOne);
        // Than
        QTRY_COMPARE(probe.callCount(), 1);

        // When
        settingStorage->set(stringListTwo);
        // Than
        QTRY_COMPARE(probe.callCount(), 2);
    }

    void test_value_changed_unchanged_value() {
        // Given
        settingStorage->set(stringListOne);
        ValueReceiverProbeTemplate<void> probe;
        QObject::connect(settingStorage, &Draupnir::Settings::SettingStorageTemplateBase::valueChanged,
                         &probe, [&probe]() { probe.call(); });
        // When
        settingStorage->set(stringListOne);
        // Than
        QTRY_COMPARE(probe.callCount(), 0);
    }
};

const QStringList SettingStorageTemplateSinglethreadTest::stringListOne{ "ONE", "TWO", "MAYBE NOW BOOM!" };
const QStringList SettingStorageTemplateSinglethreadTest::stringListTwo{ "THREE", "FOUR", "NOW BOOM?" };

QTEST_MAIN(SettingStorageTemplateSinglethreadTest)

#include "SettingStorageTemplateSinglethreadTest.moc"
