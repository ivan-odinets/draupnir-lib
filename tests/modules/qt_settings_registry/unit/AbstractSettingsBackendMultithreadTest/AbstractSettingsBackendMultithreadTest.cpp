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

#include "draupnir-test/mocks/SettingsBackendMockTemplate.h"

#include "draupnir-test/helpers/ConcurrencyTestHelpers.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"

#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
#error "MULTITHREAD TEST IS SINGLETHREADED"
#endif

/*! @class AbstractSettingsBackendMultithreadTest tests/modules/qt_settings_registry/unit/AbstractSettingsBackendMultithreadTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit test for @ref Draupnir::Settings::AbstractSettingsBackend in multithread mode.
 * @todo Tests: Add some testing of the @ref Draupnir::Settings::AbstractSettingsBackend::contains method. */

class AbstractSettingsBackendMultithreadTest final : public QObject
{
    Q_OBJECT

public:
    using Backend = SettingsBackendMockTemplate<
        DoubleSettingTrait,
        QStringSettingTrait,
        QStringListSettingTrait
    >;

    static constexpr int threadsCount = 100;
    static constexpr int callCount = 1000;
    static constexpr double valueOne = 42.42;
    static constexpr double valueTwo = M_PI * 42;
    static const QString stringOne;
    static const QString stringTwo;

    Backend* backend = nullptr;

private slots:
    void init() { backend = new Backend; }
    void cleanup() { delete backend; backend = nullptr; }

    void test_concurrent_value_and_set_value() {
        // Given
        QVERIFY(backend->value(DoubleSettingTrait::settingKeyView().data()) != valueOne);
        QVERIFY(backend->value(DoubleSettingTrait::settingKeyView().data()) != valueTwo);
        QVERIFY(backend->value(QStringSettingTrait::settingKeyView().data()) != stringOne);
        QVERIFY(backend->value(QStringSettingTrait::settingKeyView().data()) != stringTwo);
        std::atomic<unsigned long long> failureCount{0};

        // When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [backend = this->backend, &failureCount](){
            backend->setValue(DoubleSettingTrait::settingKeyView().data(), valueOne);
            const auto doubleValue = backend->value(DoubleSettingTrait::settingKeyView().data()).toDouble();
            if ((doubleValue != valueOne) && (doubleValue != valueTwo)) failureCount.fetch_add(1, std::memory_order_relaxed);

            backend->setValue(QStringSettingTrait::settingKeyView().data(), stringOne);
            const auto qstringValue = backend->value(QStringSettingTrait::settingKeyView().data()).toString();
            if ((qstringValue != stringOne) && (qstringValue != stringTwo)) failureCount.fetch_add(1, std::memory_order_relaxed);
        }) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [backend = this->backend, &failureCount](){
            backend->setValue(DoubleSettingTrait::settingKeyView().data(), valueTwo);
            const auto doubleValue = backend->value(DoubleSettingTrait::settingKeyView().data()).toDouble();
            if ((doubleValue != valueOne) && (doubleValue != valueTwo)) failureCount.fetch_add(1, std::memory_order_relaxed);

            backend->setValue(QStringSettingTrait::settingKeyView().data(), stringTwo);
            const auto qstringValue = backend->value(QStringSettingTrait::settingKeyView().data()).toString();
            if ((qstringValue != stringOne) && (qstringValue != stringTwo)) failureCount.fetch_add(1, std::memory_order_relaxed);
        });

        for (auto& future : futures)
            future.waitForFinished();

        QCOMPARE(failureCount.load(std::memory_order_relaxed), 0ULL);
        const auto doubleResultingValue = backend->value(DoubleSettingTrait::settingKeyView().data()).toDouble();
        QVERIFY(doubleResultingValue == valueOne || doubleResultingValue == valueTwo);
        const auto qstringReusltingValue = backend->value(QStringSettingTrait::settingKeyView().data()).toString();
        QVERIFY(qstringReusltingValue == stringOne || qstringReusltingValue == stringTwo);
    }
};

const QString AbstractSettingsBackendMultithreadTest::stringOne{"I AM THE STRING!"};
const QString AbstractSettingsBackendMultithreadTest::stringTwo{"I AM THE STRING AS WELL!"};

QTEST_MAIN(AbstractSettingsBackendMultithreadTest)

#include "AbstractSettingsBackendMultithreadTest.moc"
