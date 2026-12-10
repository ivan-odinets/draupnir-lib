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

#include "draupnir-test/helpers/ConcurrencyTestHelpers.h"
#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/mocks/SettingsBackendMockTemplate.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"

#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    #error "MULTITHREAD TEST IS SINGLETHREADED"
#endif

/*! @class SettingStorageTemplateMultithreadTest tests/modules/qt_settings_registry/unit/SettingStorageTemplateMultithreadTest.cpp
 *  @ingroup QtSettingsRegistryTests
 * @todo Tests: Add test case for SettingStorageTemplate::setAndWriteTo */

class SettingStorageTemplateMultithreadTest final : public QObject
{
    Q_OBJECT

public:
    static constexpr unsigned int threadsCount = 100;
    static constexpr unsigned int callCount = 1000;

    using MockBackend = SettingsBackendMockTemplate<QStringSettingTrait>;
    using SettingStorage = Draupnir::Settings::SettingStorageTemplate<QStringSettingTrait>;
    SettingStorage* settingStorage = nullptr;

    const QString stringOne = QString("Some String");
    const QString stringTwo = QString("And evenMoreStrings");

private slots:
    void init() { settingStorage = new Draupnir::Settings::SettingStorageTemplate<QStringSettingTrait>;}
    void cleanup() { delete settingStorage; settingStorage = nullptr; }

    void test_get() {
        // When
        settingStorage->set(stringOne);
        // Than
        TYPE_COMPARE(decltype(settingStorage->get()), QString);
        QCOMPARE(settingStorage->get(), stringOne);
    }

    void test_concurrent_set() {
        // When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount,
            [settingStorage = this->settingStorage, stringOne = this->stringOne]()
            { settingStorage->set(stringOne); }
        ) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount,
            [settingStorage = this->settingStorage, stringTwo = this->stringTwo]()
            { settingStorage->set(stringTwo); }
        );
        ConcurrencyTestHelpers::waitForFinishedWithEventLoop(futures);

        // Than
        const auto value = settingStorage->get();
        QVERIFY(value == stringOne || value == stringTwo);
    }

    void test_concurrent_get_and_set() {
        std::atomic<unsigned long long> invalidValueCount{0};
        //  When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount,
            [settingStorage = this->settingStorage, &invalidValueCount, stringOne = this->stringOne, stringTwo = this->stringTwo]() {
                settingStorage->set(stringOne);
                const auto value = settingStorage->get();
                if (value != stringOne && value != stringTwo)
                    invalidValueCount.fetch_add(1);
            }
        ) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount,
            [settingStorage = this->settingStorage, &invalidValueCount, stringOne = this->stringOne, stringTwo = this->stringTwo]() {
                settingStorage->set(stringTwo);
                const auto value = settingStorage->get();
                if (value != stringOne && value != stringTwo)
                    invalidValueCount.fetch_add(1);
            }
        );

        ConcurrencyTestHelpers::waitForFinishedWithEventLoop(futures);

        // Than
        const auto value = settingStorage->get();
        QVERIFY(value == stringOne || value == stringTwo);
        QCOMPARE(invalidValueCount, 0u);
    }

    void test_value_changed_concurrent_updates() {
        // Given
        ValueReceiverProbeTemplate<void> probe;
        QObject::connect(settingStorage, &Draupnir::Settings::SettingStorageTemplateBase::valueChanged,
                         &probe, [&probe]() { probe.call(); });
        // When
        std::atomic<unsigned long long> counter{0};
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [settingStorage = this->settingStorage, &counter](){
            settingStorage->set(QString::number(counter.fetch_add(1)));
        });

        ConcurrencyTestHelpers::waitForFinishedWithEventLoop(futures);

        // Than
        QTRY_COMPARE(probe.callCount(), threadsCount * callCount);
    }

    void test_value_changed_unchanged_value() {
        // Given
        settingStorage->set(stringOne);
        ValueReceiverProbeTemplate<void> probe;
        QObject::connect(settingStorage, &Draupnir::Settings::SettingStorageTemplateBase::valueChanged,
                         &probe, [&probe]() { probe.call(); });
        // When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount,
            [settingStorage = this->settingStorage, stringOne = this->stringOne]() { settingStorage->set(stringOne); }
        );

        ConcurrencyTestHelpers::waitForFinishedWithEventLoop(futures);

        // Than
        QTRY_COMPARE(probe.callCount(), 0u);
    }

    void test_concurrent_set_and_write() {
        // Given
        SettingsBackendMockTemplate<QStringSettingTrait> backend;
        // When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount,
            [settingStorage = this->settingStorage, stringOne = this->stringOne, backend = &backend]()
            { settingStorage->setAndWriteTo(stringOne, backend); }
        ) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount,
            [settingStorage = this->settingStorage, stringTwo = this->stringTwo, backend = &backend]()
            { settingStorage->setAndWriteTo(stringTwo, backend); }
        );
        ConcurrencyTestHelpers::waitForFinishedWithEventLoop(futures);

        // Than
        const auto value = settingStorage->get();
        QVERIFY(value == stringOne || value == stringTwo);
        const auto savedString = backend.getVariant<QStringSettingTrait>().toString();
        QVERIFY(savedString == stringOne || savedString == stringTwo);
        QVERIFY(value == savedString);
    }
};

QTEST_MAIN(SettingStorageTemplateMultithreadTest)

#include "SettingStorageTemplateMultithreadTest.moc"
