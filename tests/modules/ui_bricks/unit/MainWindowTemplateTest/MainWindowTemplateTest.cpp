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
#include <QtTest>

#include "draupnir/DUiBricks.h"         // IWYU pragma: keep

#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"

using namespace Draupnir::Settings;
using namespace Draupnir::Ui;

class TestClosureConfirmer
{
public:
    bool canWindowBeClosed() {
        return canWeClose;
    }

    bool canWeClose = true;
};

/*! @class MainWindowTemplateTest tests/ui_bricks/unit/MainWindowTemplateTest/MainWindowTemplateTest.cpp
 *  @ingroup UiBricksTests
 *  @brief Unit test for the @ref Draupnir::Ui::MainWindowTemplate class. */

class MainWindowTemplateTest final : public QObject
{
    Q_OBJECT
public:
    using MainWindow = MainWindowTemplate<
        Features::ClosureConfirmationTemplate<TestClosureConfirmer>,
        Features::RememberMainWindowSize,
        Features::MinimizeMainWindowOnClose,
        Features::MinimizeMainWindowToTray
    >;
    MainWindow* mainWindow = nullptr;

    using SettingsSource = SettingsTraitsConcatenator<
        MainWindow
    >::to<SettingsSourceMockTemplate>;
    SettingsSource settingsSource;

private slots:
    void cleanup() {
        settingsSource.reset();
    }

    void test_window_size_remebering() {
        mainWindow = new MainWindow;

        const QSize expectedSize{42,42};
        QVERIFY(expectedSize != Draupnir::Ui::Settings::MainWindow::WindowSizeSettingTrait::defaultValue());
        settingsSource.set<Draupnir::Ui::Settings::MainWindow::WindowSizeSettingTrait>(expectedSize);
        mainWindow->loadSettings(&settingsSource);

        // We have proper size of the MainWindowTemplate
        QCOMPARE(mainWindow->size(), expectedSize);

        // Resize window and check if indeed settings are updated
        const QSize newSize{84,84};
        mainWindow->resize(newSize);
        QCOMPARE(mainWindow->size(), newSize);

        // Delete the window to save settings
        delete mainWindow;
        mainWindow = nullptr;
        // Check if updated
        QCOMPARE(settingsSource.get<Draupnir::Ui::Settings::MainWindow::WindowSizeSettingTrait>(), newSize);
    }

    void test_window_minimization_on_close() {
        mainWindow = new MainWindow;

        settingsSource.set<Draupnir::Ui::Settings::MainWindow::MinimizeOnCloseSettingTrait>(false);
        mainWindow->loadSettings(&settingsSource);

        // Show window
        mainWindow->show();
        QTRY_VERIFY(mainWindow->isVisible());
        QVERIFY(!mainWindow->isMinimized());

        // Close window w/o MinimizeOnClose
        QTRY_COMPARE(mainWindow->close(), true);
        QTRY_COMPARE(mainWindow->isMinimized(), false);
        QTRY_COMPARE(mainWindow->isVisible(), false);

        // Change MinimizeOnClose state
        mainWindow->show();
        settingsSource.set<Draupnir::Ui::Settings::MainWindow::MinimizeOnCloseSettingTrait>(true);
        QTRY_VERIFY(mainWindow->isVisible());

        // Try closing again
        QTRY_COMPARE(mainWindow->close(), false);
        QTRY_COMPARE(mainWindow->isMinimized(), true);
        QTRY_COMPARE(mainWindow->isVisible(), true);

        // Cleanup
        delete mainWindow;
    }

    void test_window_minimization_to_tray() {
        mainWindow = new MainWindow;

        settingsSource.set<Draupnir::Ui::Settings::MainWindow::MinimizeToTraySetting>(false);
        mainWindow->loadSettings(&settingsSource);

        // Show window
        mainWindow->show();
        QTRY_VERIFY(mainWindow->isVisible());
        QVERIFY(!mainWindow->isMinimized());

        // Minimize
        mainWindow->setWindowState(mainWindow->windowState() | Qt::WindowMinimized);
        QTRY_COMPARE(mainWindow->isMinimized(), true);
        QTRY_COMPARE(mainWindow->isVisible(), true);

        // Change MinimizeToTray state
        mainWindow->showNormal();
        settingsSource.set<Draupnir::Ui::Settings::MainWindow::MinimizeToTraySetting>(true);
        QTRY_VERIFY(mainWindow->isVisible());

        // Try closing again
        mainWindow->setWindowState(mainWindow->windowState() | Qt::WindowMinimized);
        QTRY_COMPARE(mainWindow->isMinimized(), false);
        QTRY_COMPARE(mainWindow->isVisible(), false);

        // Cleanup
        delete mainWindow;
    }

    void test_window_closure_confirmation() {
        mainWindow = new MainWindow;
        mainWindow->loadSettings(&settingsSource);
        auto& confirmationFeature = mainWindow->getFeatureTemplate<Features::ClosureConfirmationTemplate>();

        // Given
        confirmationFeature.closureConfirmator.canWeClose = true;
        // When
        QTRY_VERIFY(mainWindow->close());
        // Than
        QVERIFY(!mainWindow->isVisible());

        // Given
        confirmationFeature.closureConfirmator.canWeClose = false;
        mainWindow->show();
        // When
        QTRY_VERIFY(!mainWindow->close());
        // Than
        QVERIFY(mainWindow->isVisible());
        delete mainWindow;
    }
};

QTEST_MAIN(MainWindowTemplateTest)

#include "MainWindowTemplateTest.moc"
