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

#include "draupnir-test/helpers/ConcurrencyTestHelpers.h"
#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"

#ifdef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    #error "MULTITHREAD TEST IS SINGLETHREADED"
#endif

/*! @class SettingStorageTemplateMultithreadTest tests/modules/settings_registry/unit/SettingStorageTemplateMultithreadTest.cpp
 *  @ingroup SettingsRegistryTests
 *  @brief Unit test for the @ref Draupnir::Settings::SettingStorageTemplate in a multithread mode. */

class SettingStorageTemplateMultithreadTest final : public QObject
{
    Q_OBJECT

public:
    static constexpr unsigned int threadsCount = 100;
    static constexpr unsigned int callCount = 1000;

    static const QStringList stringListOne;
    static const QStringList stringListTwo;

    Draupnir::Settings::SettingStorageTemplate<QStringListSettingTrait>* settingStorage = nullptr;

private slots:
    void init() { settingStorage = new Draupnir::Settings::SettingStorageTemplate<QStringListSettingTrait>;}
    void cleanup() { delete settingStorage; settingStorage = nullptr; }

    void test_get() {
        // When
        settingStorage->set(stringListOne);
        // Than
        TYPE_COMPARE(decltype(settingStorage->get()), QStringList);
        QCOMPARE(settingStorage->get(), stringListOne);
    }

    void test_concurrent_set() {
        // When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [settingStorage = this->settingStorage](){
            settingStorage->set(stringListOne);
        }) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [settingStorage = this->settingStorage](){
            settingStorage->set(stringListTwo);
        });
        for (auto& future : futures)
            future.waitForFinished();

        // Than
        const auto value = settingStorage->get();
        QVERIFY(value == stringListOne || value == stringListTwo);
    }

    void test_concurrent_get_and_set() {
        std::atomic<unsigned long long> invalidValueCount{0};
        //  When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [settingStorage = this->settingStorage, &invalidValueCount](){
            settingStorage->set(stringListOne);
            const auto value = settingStorage->get();
            if (value != stringListOne && value != stringListTwo)
                invalidValueCount.fetch_add(1);
        }) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [settingStorage = this->settingStorage, &invalidValueCount](){
            settingStorage->set(stringListTwo);
            const auto value = settingStorage->get();
            if (value != stringListOne && value != stringListTwo)
                invalidValueCount.fetch_add(1);
        });
        for (auto& future : futures)
            future.waitForFinished();

        // Than
        const auto value = settingStorage->get();
        QVERIFY(value == stringListOne || value == stringListTwo);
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
            settingStorage->set(QStringList{QString::number(counter.fetch_add(1))});
        });

        for (auto& future : futures)
            future.waitForFinished();

        // Than
        QTRY_COMPARE(probe.callCount(), threadsCount * callCount);
    }

    void test_value_changed_unchanged_value() {
        // Given
        settingStorage->set(stringListOne);
        ValueReceiverProbeTemplate<void> probe;
        QObject::connect(settingStorage, &Draupnir::Settings::SettingStorageTemplateBase::valueChanged,
                         &probe, [&probe]() { probe.call(); });
        // When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [settingStorage = this->settingStorage](){
            settingStorage->set(stringListOne);
        });

        for (auto& future : futures)
            future.waitForFinished();

        // Than
        QTRY_COMPARE(probe.callCount(), 0u);
    }
};

const QStringList SettingStorageTemplateMultithreadTest::stringListOne{ "ONE", "TWO", "MAYBE NOW BOOM!" };
const QStringList SettingStorageTemplateMultithreadTest::stringListTwo{ "THREE", "FOUR", "NOW BOOM?" };

QTEST_MAIN(SettingStorageTemplateMultithreadTest)

#include "SettingStorageTemplateMultithreadTest.moc"
