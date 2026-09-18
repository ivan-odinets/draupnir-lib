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

#include "draupnir/ui_bricks/traits/settings/CentralWidgetIndexSetting.h"
#include "draupnir/ui_bricks/widgets/components/FixedCentralTabWidgetTemplate.h"

#include <QtTest>

#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"
#include "draupnir-test/traits/settings/WidgetIndexSettingTraits.h"
#include "draupnir-test/ui/widgets/entries/WidgetEntries.h"

using namespace Draupnir::Settings;
using namespace Draupnir::Ui;

/*! @class FixedTabWidgetTemplateTest tests/ui_bricks/unit/FixedTabWidgetTemplateTest/FixedTabWidgetTemplateTest.cpp
 *  @ingroup UiBricksTests
 *  @brief Unit test for the @ref Draupnir::UiBricks::FixedTabWidgetTemplate. */

class FixedTabWidgetTemplateTest final : public QObject
{
    Q_OBJECT

public:
    using SimpleCentralWidget = FixedCentralTabWidgetTemplate<
        LineEditEntry,
        PushButtonEntry
    >;

    using WidgetWithOwnAndNestedSettings = FixedTabWidgetTemplate<
        WidgetIndexSettingTrait,
        LineEditEntry,
        PushButtonEntry,
        WidgetWithSettingsEntry
    >;

    using WidgetWithoutSettings = FixedTabWidgetTemplate<
        LineEditEntry,
        PushButtonEntry
    >;

    using SettingsSource = SettingsTraitsConcatenator<
        CentralWidgetIndexSetting,
        WidgetIndexSettingTrait,
        WidgetWithOwnAndNestedSettings
    >::to<Draupnir::Settings::SettingsSourceMockTemplate>;

    SettingsSource settingsSource;

private slots:
    void initTestCase() { settingsSource.reset(); }

    void test_get_widget_types() {
        WidgetWithoutSettings* widget = new WidgetWithoutSettings;

        { using actual_t = decltype(widget->getWidget<0>());
          using expected_t = QLineEdit*;
          TYPE_COMPARE(actual_t, expected_t); }
        { const auto* constPtr = widget;
          using actual_t = decltype(constPtr->getWidget<0>());
          using expected_t = const QLineEdit*;
          TYPE_COMPARE(actual_t, expected_t); }

        { using actual_t = decltype(widget->getWidget<LineEditEntry>());
          using expected_t = QLineEdit*;
          TYPE_COMPARE(actual_t, expected_t); }
        { const auto* constPtr = widget;
          using actual_t = decltype(constPtr->getWidget<LineEditEntry>());
          using expected_t = const QLineEdit*;
          TYPE_COMPARE(actual_t, expected_t); }

        delete widget;
    }

    void test_simple_central_widget() {
        SimpleCentralWidget* widget = new SimpleCentralWidget;
        // Check that we have expected tabs with expected content
        QCOMPARE(widget->count(), 2);
        // Check first tab
        QVERIFY(widget->getWidget<0>());
        // Check types
        TYPE_COMPARE(decltype(widget->getWidget<0>()), QLineEdit*);
        QCOMPARE(widget->tabText(0), LineEditEntry::displayName());
        QCOMPARE(widget->tabToolTip(0), QString{});
        // Check second tab
        QVERIFY(widget->getWidget<1>());
        TYPE_COMPARE(decltype(widget->getWidget<1>()), QPushButton*);
        QCOMPARE(widget->tabText(1), PushButtonEntry::displayName());
        QCOMPARE(widget->tabToolTip(1), PushButtonEntry::tooltip());

        // Given
        settingsSource.set<CentralWidgetIndexSetting>(1);
        // When
        widget->template loadSettings<SettingsSource>(&settingsSource);
        // Than
        QCOMPARE(widget->currentIndex(), 1);

        // Given
        widget->setCurrentIndex(0);
        // When
        delete widget;
        // Than
        QCOMPARE(settingsSource.get<CentralWidgetIndexSetting>(), 0);
    }

    void test_widget_without_settings() {
        WidgetWithoutSettings* widget = new WidgetWithoutSettings;
        // Check that we have expected tabs with expected content
        QCOMPARE(widget->count(), 2);
        // Check first tab
        QVERIFY(widget->getWidget<0>());
        TYPE_COMPARE(decltype(widget->getWidget<0>()), QLineEdit*);
        QCOMPARE(widget->tabText(0), LineEditEntry::displayName());
        QCOMPARE(widget->tabToolTip(0), QString{});
        // Check second tab
        QVERIFY(widget->getWidget<1>());
        TYPE_COMPARE(decltype(widget->getWidget<1>()), QPushButton*);
        QCOMPARE(widget->tabText(1), PushButtonEntry::displayName());
        QCOMPARE(widget->tabToolTip(1), PushButtonEntry::tooltip());

        // When uncommented - compilation will fail,
        // simpleCentralWidget->template loadSettings<SettingsSource>(&settingsSource);
        QVERIFY(!(Availability::HasLoadableSettings<WidgetWithoutSettings>));
        QVERIFY(!(Availability::CanLoadSettingsFrom<WidgetWithoutSettings, SettingsSource>));
        delete widget;
    }

    void test_widget_with_own_and_nested_settings() {
        WidgetWithOwnAndNestedSettings* widget = new WidgetWithOwnAndNestedSettings;
        // Check that we have expected tabs with expected content
        QCOMPARE(widget->count(), 3);
        // Check first tab
        QVERIFY(widget->getWidget<0>());
        TYPE_COMPARE(decltype(widget->getWidget<0>()), QLineEdit*);
        QCOMPARE(widget->tabText(0), LineEditEntry::displayName());
        QCOMPARE(widget->tabToolTip(0), QString{});
        // Check second tab
        QVERIFY(widget->getWidget<1>());
        TYPE_COMPARE(decltype(widget->getWidget<1>()), QPushButton*);
        QCOMPARE(widget->tabText(1), PushButtonEntry::displayName());
        QCOMPARE(widget->tabToolTip(1), PushButtonEntry::tooltip());
        // Check third tab
        QVERIFY(widget->getWidget<2>());
        TYPE_COMPARE(decltype(widget->getWidget<2>()), WidgetWithSettings*);
        QCOMPARE(widget->tabText(2), WidgetWithSettingsEntry::displayName());
        QCOMPARE(widget->tabToolTip(2), QString{});

        // Given
        QVERIFY(!widget->getWidget<WidgetWithSettingsEntry>()->settingsBundle.isValid());
        // When
        widget->loadSettings(&settingsSource);
        // Than
        QVERIFY(widget->getWidget<WidgetWithSettingsEntry>()->settingsBundle.isValid());

        // Cleanup
        delete widget;
    }
};

QTEST_MAIN(FixedTabWidgetTemplateTest)

#include "FixedTabWidgetTemplateTest.moc"
