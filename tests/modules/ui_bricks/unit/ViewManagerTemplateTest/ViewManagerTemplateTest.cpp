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

#include <QCoreApplication>

#include "draupnir/ui_bricks/core/ViewManagerTemplate.h"

#include <QtTest>

#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"
#include "draupnir-test/helpers/ui/UiTestHelper.h"
#include "draupnir-test/ui/DummyTrayIcon.h"
#include "draupnir-test/ui/windows/DummyMainWindow.h"

using namespace Draupnir::Settings;
using namespace Draupnir::Ui;
using namespace Draupnir::Ui::Settings::ViewManager;

/*! @class ViewManagerTemplateTest tests/modules/ui_bricks/unit/ViewManagerTest/ViewManagerTest.cpp
 *  @ingroup UiBricksTests
 *  @brief Unit test for the @ref Draupnir::Ui::ViewManager.
 * @todo Tests: Extend this test to check: Proper SettingsBundle loading for nested elements, (maybe?) split checking of tray icon
 *       clicking into seperate methods. */

class ViewManagerTemplateTest : public QObject
{
    Q_OBJECT

public:
    using ViewManagerWithTrayAndWindow = Draupnir::Ui::ViewManagerTemplate<
        DummyMainWindow, DummyTrayIcon
    >;
    ViewManagerWithTrayAndWindow* viewManagerWithTrayAndWindow = nullptr;

    // Settings, mocked
    using SettingsSource = SettingsTraitsConcatenator<
        ViewManagerWithTrayAndWindow
    >::to<SettingsSourceMockTemplate>;
    SettingsSource settings;

private slots:
    void init() { viewManagerWithTrayAndWindow = new ViewManagerWithTrayAndWindow; }
    void cleanup() { delete viewManagerWithTrayAndWindow; viewManagerWithTrayAndWindow = nullptr; }

    /*! @brief Tests if default settings were properly initialized. */
    void test_initial_state() {
        QCOMPARE(viewManagerWithTrayAndWindow->mainWindow(), nullptr);
        QCOMPARE(viewManagerWithTrayAndWindow->trayIcon(), nullptr);

        QCOMPARE(viewManagerWithTrayAndWindow->getElement<DummyMainWindow>(), nullptr);
        QCOMPARE(viewManagerWithTrayAndWindow->getElement<DummyTrayIcon>(), nullptr);
    }

    void test_loading_settings() {
        viewManagerWithTrayAndWindow->createUi();
        viewManagerWithTrayAndWindow->loadSettings(&settings);

        QCOMPARE(
            viewManagerWithTrayAndWindow->startHidden(),
            settings.get<StartWithTrayOnlySettingTrait>()
        );

        viewManagerWithTrayAndWindow->setStartHidden(true);
        QCOMPARE(
            viewManagerWithTrayAndWindow->startHidden(),
            settings.get<StartWithTrayOnlySettingTrait>()
        );
        QCOMPARE(viewManagerWithTrayAndWindow->startHidden(), true);

        viewManagerWithTrayAndWindow->setStartHidden(false);
        QCOMPARE(
            viewManagerWithTrayAndWindow->startHidden(),
            settings.get<StartWithTrayOnlySettingTrait>()
        );
        QCOMPARE(viewManagerWithTrayAndWindow->startHidden(), false);
    }

    void test_ui_displaying_with_start_hidden() {
        // Given
        viewManagerWithTrayAndWindow->createUi();
        viewManagerWithTrayAndWindow->loadSettings(&settings);
        viewManagerWithTrayAndWindow->setStartHidden(true);

        // When
        viewManagerWithTrayAndWindow->showUi();
        // Than
        QTRY_VERIFY(!viewManagerWithTrayAndWindow->mainWindow()->isVisible());
        QTRY_VERIFY(viewManagerWithTrayAndWindow->trayIcon()->isVisible());
    }

    void test_ui_displaying_without_start_hidden() {
        // Given
        viewManagerWithTrayAndWindow->createUi();
        viewManagerWithTrayAndWindow->loadSettings(&settings);
        viewManagerWithTrayAndWindow->setStartHidden(false);

        // When
        viewManagerWithTrayAndWindow->showUi();
        // Than
        QVERIFY(UiTestHelper::waitForFirstTopLevelWidget<DummyMainWindow>() != nullptr);
        QVERIFY(viewManagerWithTrayAndWindow->mainWindow()->isVisible());
        QVERIFY(viewManagerWithTrayAndWindow->trayIcon()->isVisible());
    }

    void test_externalComponentCreation() {
        // Given
        DummyMainWindow* window = new DummyMainWindow;
        window->hide();
        viewManagerWithTrayAndWindow->registerMainWindow(window);
        DummyTrayIcon* trayIcon = new DummyTrayIcon;
        trayIcon->hide();
        viewManagerWithTrayAndWindow->registerTrayIcon(trayIcon);
        viewManagerWithTrayAndWindow->loadSettings(&settings);

        // When
        viewManagerWithTrayAndWindow->setStartHidden(false);
        viewManagerWithTrayAndWindow->showUi();

        // Than
        QCOMPARE(viewManagerWithTrayAndWindow->mainWindow(), window);
        QCOMPARE(viewManagerWithTrayAndWindow->trayIcon(), trayIcon);
        QTRY_COMPARE(window->isVisible(), true);
        QTRY_COMPARE(trayIcon->isVisible(), true);
    }

    void test_tray_icon_clicking() {
        // Configure stuff
        viewManagerWithTrayAndWindow->createUi();
        viewManagerWithTrayAndWindow->loadSettings(&settings);
        DummyTrayIcon* trayIcon = viewManagerWithTrayAndWindow->trayIcon();
        DummyMainWindow* mainWindow = viewManagerWithTrayAndWindow->mainWindow();
        viewManagerWithTrayAndWindow->showUi();
        QCOMPARE(UiTestHelper::waitForFirstTopLevelWidget<DummyMainWindow>(), mainWindow);

        // Given : Active and visible window
        mainWindow->raise();
        mainWindow->activateWindow();
        QTRY_VERIFY(mainWindow->isVisible());
        QTRY_VERIFY(mainWindow->isActiveWindow());
        QTRY_VERIFY(!mainWindow->isMinimized());
        // When  : Click on tray
        emit trayIcon->activated(QSystemTrayIcon::DoubleClick);
        // Than  : We will minimize window
        QTRY_VERIFY(mainWindow->isMinimized());

        // Given : Minimized window
        QTRY_VERIFY(mainWindow->isMinimized());
        // When  : Click on tray
        emit trayIcon->activated(QSystemTrayIcon::DoubleClick);
        // Than  : We will restore window
        QTRY_VERIFY(!mainWindow->isMinimized());
        QTRY_VERIFY(mainWindow->isActiveWindow());

        // Given : Hidden window
        mainWindow->hide();
        QTRY_VERIFY(mainWindow->isHidden());
        // When  : Click on tray
        emit trayIcon->activated(QSystemTrayIcon::DoubleClick);
        // Than  : We will show window
        QTRY_VERIFY(mainWindow->isVisible());

        // Given : Not active window
        mainWindow->activateWindow();
    }
};

QTEST_MAIN(ViewManagerTemplateTest)

#include "ViewManagerTemplateTest.moc"
