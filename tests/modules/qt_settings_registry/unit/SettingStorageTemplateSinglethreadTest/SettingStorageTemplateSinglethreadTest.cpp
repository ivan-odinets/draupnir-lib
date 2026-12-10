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

#include "draupnir/qt_settings_registry/core/SettingStorageTemplate.h"

#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/mocks/SettingsBackendMockTemplate.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    #error "SINGLETHREAD TEST IS MULTITHREAD"
#endif

/*! @class SettingStorageTemplateSinglethreadTest tests/modules/qt_settings_registry/unit/SettingStorageTemplateSinglethreadTest.cpp
 *  @ingroup QtSettingsRegistryTests */

class SettingStorageTemplateSinglethreadTest final : public QObject
{
    Q_OBJECT

public:
    using MockBackend = SettingsBackendMockTemplate<RestrictedDoubleSettingTrait>;
    using SettingStorage = Draupnir::Settings::SettingStorageTemplate<RestrictedDoubleSettingTrait>;
    SettingStorage* settingStorage = nullptr;

private slots:
    void init() { settingStorage = new SettingStorage;}
    void cleanup() { delete settingStorage; settingStorage = nullptr; }

    void test_initialization() {
        QCOMPARE(settingStorage->get(), RestrictedDoubleSettingTrait::defaultValue());
    }

    void test_get_and_set() {
        QVERIFY(42.42 != RestrictedDoubleSettingTrait::defaultValue());
        // When
        settingStorage->set(42.42);
        // Than
        TYPE_COMPARE(decltype(settingStorage->get()), const double&);
        QCOMPARE(settingStorage->get(), 42.42);
    }

    void test_value_changed_updates() {
        // Given
        ValueReceiverProbeTemplate<void> probe;
        QObject::connect(settingStorage, &Draupnir::Settings::SettingStorageTemplateBase::valueChanged,
                         &probe, [&probe]() { probe.call(); });
        // When
        settingStorage->set(42.42);
        // Than
        QTRY_COMPARE(probe.callCount(), 1);

        // When
        settingStorage->set(84.84);
        // Than
        QTRY_COMPARE(probe.callCount(), 2);
    }

    void test_value_changed_unchanged_value() {
        // Given
        settingStorage->set(42.42);
        ValueReceiverProbeTemplate<void> probe;
        QObject::connect(settingStorage, &Draupnir::Settings::SettingStorageTemplateBase::valueChanged,
                         &probe, [&probe]() { probe.call(); });
        // When
        settingStorage->set(42.42);
        // Than
        QTRY_COMPARE(probe.callCount(), 0);
    }

    void test_set_and_write() {
        // Given
        MockBackend backend;
        // When
        settingStorage->setAndWriteTo(42.42, &backend);
        // Then
        QCOMPARE(settingStorage->get(), 42.42);
        QCOMPARE(backend.getVariant<RestrictedDoubleSettingTrait>().toString(), "42.42");
    }
};

QTEST_MAIN(SettingStorageTemplateSinglethreadTest)

#include "SettingStorageTemplateSinglethreadTest.moc"
