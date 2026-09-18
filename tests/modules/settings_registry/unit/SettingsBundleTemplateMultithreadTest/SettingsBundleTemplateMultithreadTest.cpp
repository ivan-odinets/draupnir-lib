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

#include "draupnir/settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/settings_registry/utils/SettingsTraitsConcatenator.h"

#include "draupnir-test/helpers/ConcurrencyTestHelpers.h"
#include "draupnir-test/helpers/TypeHelpers.h"
// #include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"
#include "draupnir-test/traits/settings/BoolSettingTraits.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"

#ifdef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
#error "MULTITHREAD TEST IS SINGLETHREADED"
#endif

/*! @class SettingsBundleTemplateMultithreadTest tests/modules/settings_registry/unit/SettingsBundleTemplateMultithreadTest.cpp
 *  @ingroup SettingsRegistryTests
 *  @brief Unit test for the @ref Draupnir::Settings::SettingsBundleTemplate in multithread mode. */

class SettingsBundleTemplateMultithreadTest final : public QObject
{
    Q_OBJECT

public:
    static constexpr int threadsCount = 30;
    static constexpr int callCount = 100;
    static constexpr const double valueOne = 42.42;

    using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<
        DoubleSettingTrait,
        BoolSettingTrait,
        QStringSettingTrait,
        QStringListSettingTrait
    >;

    using SettingsSource = Draupnir::Settings::SettingsTraitsConcatenator<
        SettingsBundle
    >::to<Draupnir::Settings::SettingsSourceMockTemplate>;

    SettingsSource settingsSource;
    SettingsBundle* settingsBundle = nullptr;

private slots:
    void init() { settingsBundle = new SettingsBundle{settingsSource.getSettingsBundle<SettingsBundle>()}; }
    void cleanup() { delete settingsBundle; settingsBundle = nullptr; settingsSource.reset(); }

    void test_get() {
        TYPE_COMPARE(decltype(settingsBundle->get<DoubleSettingTrait>()), double);
        TYPE_COMPARE(decltype(settingsBundle->get<BoolSettingTrait>()), bool);
    }

    void test_setting_values() {
        const QString stringOne{"I AM THE STRING!"};
        const QString stringTwo{"I AM THE STRING AS WELL!"};
        const QStringList stringListOne{ "ONE", "TWO", "MAYBE NOW BOOM!" };
        const QStringList stringListTwi{ "THREE", "FOUR", "NOW BOOM?" };
        static constexpr const double valueTwo = M_PI * 42;
        // Given
        auto bundle = settingsBundle;
        QVERIFY(bundle->get<DoubleSettingTrait>() != valueOne);
        QVERIFY(bundle->get<DoubleSettingTrait>() != valueTwo);
        QVERIFY(bundle->get<QStringSettingTrait>() != stringOne);
        QVERIFY(bundle->get<QStringSettingTrait>() != stringTwo);

        // When
        auto futures = ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [bundle, stringOne](){
            bundle->set<QStringSettingTrait>(stringOne);
            bundle->set<DoubleSettingTrait>(valueOne);
            bundle->set<BoolSettingTrait>(false);
        }) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [bundle, stringTwo](){
            bundle->set<DoubleSettingTrait>(valueTwo);
            bundle->set<QStringSettingTrait>(stringTwo);
            bundle->set<BoolSettingTrait>(true);
        }) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [bundle, stringOne](){
            bundle->set<DoubleSettingTrait>(valueOne);
            bundle->set<QStringSettingTrait>(stringOne);
            bundle->set<BoolSettingTrait>(false);
        }) += ConcurrencyTestHelpers::startSpamCalls(threadsCount, callCount, [bundle, stringTwo](){
            bundle->set<DoubleSettingTrait>(valueTwo);
            bundle->set<QStringSettingTrait>(stringTwo);
            bundle->set<BoolSettingTrait>(true);
        });

        for (auto& future : futures)
            future.waitForFinished();

        QVERIFY(
            (bundle->get<DoubleSettingTrait>() == valueOne) ||  (bundle->get<DoubleSettingTrait>() == valueTwo)
        );
    }
};

QTEST_MAIN(SettingsBundleTemplateMultithreadTest)

#include "SettingsBundleTemplateMultithreadTest.moc"
