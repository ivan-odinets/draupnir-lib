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

#include "draupnir/qt_settings_registry/core/AppSettings.h"

#include "draupnir-test/helpers/ConcurrencyTestHelpers.h"

#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    #error "MULTITHREAD TEST IS SINGLETHREADED"
#endif

using namespace Draupnir::Settings;

/*! @class AppSettingsMultithreadIT
 *  @ingroup QtSettingsRegistryTests */

class AppSettingsMultithreadIT final : public QObject
{
    Q_OBJECT

private:
    static constexpr unsigned int threadsCount = 100;
    static constexpr unsigned int callCount = 1000;

    static constexpr int valueOne = 42;
    static constexpr int valueTwo = 100;

    QTemporaryDir tempDir;
    QString qSettingsFilePath;

    AppSettings* settings = nullptr;

private slots:
    void initTestCase() {
        QVERIFY(tempDir.isValid());
        QCoreApplication::setOrganizationName("DraupnirTests");
        QCoreApplication::setApplicationName("AppSettingsMultithreadIT");
        AppSettings::setDefaultFormat(AppSettings::Format::IniFormat);
        AppSettings::setPath(AppSettings::Format::IniFormat, AppSettings::Scope::UserScope, tempDir.filePath("user"));
        AppSettings::setPath(AppSettings::Format::IniFormat, AppSettings::Scope::SystemScope, tempDir.filePath("system"));
        qSettingsFilePath = QSettings{}.fileName();
    }

    void init() {
        settings = new AppSettings{qSettingsFilePath, AppSettings::Format::IniFormat};
    }

    void cleanup() {
        delete settings; settings = nullptr;
        if (QFile::exists(qSettingsFilePath))
            QVERIFY(QFile::remove(qSettingsFilePath));
    }

    void test_concurrent_value_and_set_value() {
        // Given
        const QString key("concurrentValue");
        settings->setValue(key, valueOne);
        std::atomic<unsigned long long> failureCount{0};
        std::atomic<unsigned int> iteration{0};

        // When
        ConcurrencyTestHelpers::performSpamCallsWithEventProcessing(threadsCount, callCount,
            [this, key, &failureCount, &iteration]() {
                const auto index = iteration.fetch_add(1, std::memory_order_relaxed);
                const int expected = (index % 2 == 0) ? valueOne : valueTwo;
                settings->setValue(key, expected);
                bool ok = false;
                const int actual = settings->value(key).toInt(&ok);
                if (!ok || (actual != valueOne && actual != valueTwo))
                    failureCount.fetch_add(1, std::memory_order_relaxed);
            }
        );
        // Then
        QCOMPARE(failureCount.load(std::memory_order_relaxed), 0ULL);
        const int actual = settings->value(key).toInt();
        QVERIFY(actual == valueOne || actual == valueTwo);
    }

    void test_concurrent_independent_keys() {
        // Given
        constexpr unsigned int keysCount = threadsCount * callCount;
        std::atomic<unsigned int> nextIndex{0};
        std::atomic<unsigned long long> failureCount{0};
        // When
        ConcurrencyTestHelpers::performSpamCallsWithEventProcessing(threadsCount, callCount,
            [this, &nextIndex, &failureCount]() {
                const auto index = nextIndex.fetch_add(1, std::memory_order_relaxed);
                const QString key = QString("independent/%1").arg(index);
                settings->setValue(key, index);
                bool ok = false;
                const auto actual = settings->value(key).toUInt(&ok);
                if (!settings->contains(key) || !ok || actual != index)
                    failureCount.fetch_add(1, std::memory_order_relaxed);
            }
        );
        // Then
        QCOMPARE(failureCount.load(std::memory_order_relaxed), 0ULL);
        QCOMPARE(nextIndex.load(std::memory_order_relaxed), keysCount);
        for (unsigned int index = 0; index < keysCount; ++index) {
            const QString key = QString("independent/%1").arg(index);
            QVERIFY2(settings->contains(key), qPrintable(key));
            bool ok = false;
            const auto actual = settings->value(key).toUInt(&ok);
            QVERIFY2(ok, qPrintable(key));
            QCOMPARE(actual, index);
        }
    }

    void test_concurrent_contains() {
        // Given
        const QString existingKey("existing");
        const QString missingKey("missing");
        settings->setValue(existingKey, valueOne);
        std::atomic<unsigned long long> failureCount{0};
        // When
        ConcurrencyTestHelpers::performSpamCallsWithEventProcessing(threadsCount, callCount,
            [this, existingKey, missingKey, &failureCount]() {
                settings->setValue(existingKey, valueTwo);
                if (!settings->contains(existingKey) ||
                    settings->contains(missingKey) ||
                    settings->value(missingKey).isValid() ||
                    settings->value(existingKey).toInt() !=
                        valueTwo)
                {
                    failureCount.fetch_add(1, std::memory_order_relaxed);
                }
            }
        );
        // Then
        QCOMPARE(failureCount.load(std::memory_order_relaxed), 0ULL);
        QVERIFY(settings->contains(existingKey));
        QVERIFY(!settings->contains(missingKey));
        QCOMPARE(settings->value(existingKey).toInt(), valueTwo);
    }

    void test_concurrent_preserve_config() {
        // Given
        const QString key("preserveConcurrent");
        settings->setValue(key, valueOne);
        std::atomic<unsigned long long> failureCount{0};
        std::atomic<unsigned int> iteration{0};
        // When
        ConcurrencyTestHelpers::performSpamCallsWithEventProcessing(threadsCount, callCount,
            [this, key, &failureCount, &iteration]() {
                const auto index = iteration.fetch_add(1, std::memory_order_relaxed);
                settings->setPreserveConfig(index % 2 == 0);
                settings->setValue(key, (index % 2 == 0) ? valueOne : valueTwo);
                bool ok = false;
                const int actual = settings->value(key).toInt(&ok);
                if (!ok || (actual != valueOne && actual != valueTwo))
                    failureCount.fetch_add(1, std::memory_order_relaxed);
            }
        );
        // Then
        QCOMPARE(failureCount.load(std::memory_order_relaxed), 0ULL);
        // Verify preserve mode after concurrent access.
        settings->setPreserveConfig(false);
        settings->setValue(key, valueOne);
        settings->setPreserveConfig(true);
        settings->setValue(key, valueTwo);
        QCOMPARE(settings->value(key).toInt(), valueOne);
        settings->setPreserveConfig(false);
        settings->setValue(key, valueTwo);
        QCOMPARE(settings->value(key).toInt(), valueTwo);
    }

    void test_persistence_after_concurrent_writes() {
        // Given
        constexpr unsigned int keysCount = threadsCount * callCount;
        std::atomic<unsigned int> nextIndex{0};
        // When
        ConcurrencyTestHelpers::performSpamCallsWithEventProcessing(threadsCount, callCount,
            [this, &nextIndex]() {
                const auto index = nextIndex.fetch_add(1, std::memory_order_relaxed);
                const QString key = QString("persistence/%1").arg(index);
                settings->setValue(key, index);
            }
        );
        // Destroy the backend and flush pending changes.
        delete settings;
        settings = nullptr;
        // Bypass the internal QSettings cache.
        const QString readPath = tempDir.filePath("concurrentPersistence.ini");
        QVERIFY(QFile::copy(qSettingsFilePath, readPath));
        AppSettings persistedSettings{readPath, AppSettings::Format::IniFormat};
        // Then
        QCOMPARE(nextIndex.load(std::memory_order_relaxed), keysCount);
        for (unsigned int index = 0; index < keysCount; ++index) {
            const QString key = QString("persistence/%1").arg(index);
            QVERIFY2(persistedSettings.contains(key), qPrintable(key));
            bool ok = false;
            const auto actual = persistedSettings.value(key).toUInt(&ok);
            QVERIFY2(ok, qPrintable(key));
            QCOMPARE(actual, index);
        }
    }
};

QTEST_GUILESS_MAIN(AppSettingsMultithreadIT)

#include "AppSettingsMultithreadIT.moc"
