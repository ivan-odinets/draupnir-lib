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

#include <QCoreApplication>

#include "draupnir/ui_bricks/menus/components/SettingsMenuTemplate.h"

#include <QtTest>

#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"
#include "draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h"
#include "draupnir-test/helpers/ui/scenarios/InputDialogScenario.h"
#include "draupnir-test/menus/entries/CheckableMenuEntries.h"
#include "draupnir-test/menus/entries/CustomMenuEntries.h"

/*! @class SettingsMenuTemplateIT
 *  @ingroup UiBricksTests
 *  @brief This is a test class for testing basic functionality of the SettingsMenuTemplate */

class SettingsMenuTemplateIT : public QObject
{
    Q_OBJECT

public:
    using SettingsMenu = Draupnir::Ui::SettingsMenuTemplate<
        CheckableMenuEntry, OtherCheckableMenuEntry,
        SomeMenuEntry, SomeOtherMenuEntry
    >;
    SettingsMenu* menu = nullptr;

    using SettingsSource = Draupnir::Settings::SettingsTraitsConcatenator<
        SettingsMenu
    >::to<Draupnir::Settings::SettingsSourceMockTemplate>;
    SettingsSource registry;

private slots:
    void init() {
        menu = new SettingsMenu;
    }

    void test_initialization() {
        QAction* action = menu->getUiElement<CheckableMenuEntry>();
        QCOMPARE(action->isChecked(), false);

        QAction* otherAction = menu->getUiElement<OtherCheckableMenuEntry>();
        QCOMPARE(action->isChecked(), false);

        menu->loadSettings(&registry);

        QVERIFY(action->isChecked() == true);
        QVERIFY(otherAction->isChecked() == false);
    }

    void test_actionTriggering() {
        menu->loadSettings(&registry);
        QAction* otherAction = menu->getUiElement<OtherCheckableMenuEntry>();
        QVERIFY(otherAction->isChecked() == registry.template get<OtherBoolSettingTrait>());

        otherAction->triggered(true);
        QVERIFY(registry.template get<OtherBoolSettingTrait>() == true);

        otherAction->triggered(false);
        QVERIFY(registry.template get<OtherBoolSettingTrait>() == false);
    }

    void test_updating_actions() {
        registry.template set<OtherBoolSettingTrait>(false);
        menu->loadSettings(&registry);
        QAction* otherAction = menu->getUiElement<OtherCheckableMenuEntry>();
        ValueReceiverProbeTemplate<bool> triggeredProbe{otherAction, &QAction::triggered};
        QVERIFY(!otherAction->isChecked());

        // When
        registry.template set<OtherBoolSettingTrait>(true);
        // Than
        QTRY_VERIFY(otherAction->isChecked());
        QVERIFY(triggeredProbe.callCount() == 0);
    }

    void test_integer_input() {
        menu->loadSettings(&registry);
        QAction* action = menu->getUiElement<SomeMenuEntry>();
        const int oldValue = registry.get<IntSettingTrait>();
        const int newValue = oldValue+10;
        UiScenarioResult result{};

        // First lets reject the dialog
        result = InputDialogScenario::start()
            .setValue(newValue)
            .reject()
        .schedule();
        action->trigger();
        result.waitForFinished();
        if (!result.success()) QFAIL(qUtf8Printable(result.error()));
        QCOMPARE(registry.get<IntSettingTrait>(),oldValue);

        // And now accept
        result = InputDialogScenario::start()
            .setValue(newValue)
            .accept()
        .schedule();
        action->trigger();
        result.waitForFinished();
        if (!result.success()) QFAIL(qUtf8Printable(result.error()));
        QCOMPARE(registry.get<IntSettingTrait>(),newValue);
    }

    void test_qstring_input() {
        menu->loadSettings(&registry);
        QAction* action = menu->getUiElement<SomeOtherMenuEntry>();
        const auto oldValue{registry.get<QStringSettingTrait>()};
        const auto newValue{oldValue+"[UPDATED]"};
        UiScenarioResult result{};

        // First lets reject the dialog
        result = InputDialogScenario::start()
            .setValue(newValue)
            .reject()
        .schedule();
        action->trigger();
        result.waitForFinished();
        if (!result.success()) QFAIL(qUtf8Printable(result.error()));
        QCOMPARE(registry.get<QStringSettingTrait>(),oldValue);

        // And now accept
        result = InputDialogScenario::start()
            .setValue(newValue)
            .accept()
        .schedule();
        action->trigger();
        result.waitForFinished();
        if (!result.success()) QFAIL(qUtf8Printable(result.error()));
        QCOMPARE(registry.get<QStringSettingTrait>(),newValue);
    }
};

QTEST_MAIN(SettingsMenuTemplateIT)

#include "SettingsMenuTemplateIT.moc"
