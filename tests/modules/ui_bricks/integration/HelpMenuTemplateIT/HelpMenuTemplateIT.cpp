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

#include "draupnir/ui_bricks/menus/components/HelpMenuTemplate.h"
#include "draupnir/ui_bricks/menus/entries/help/AboutAppEntryTemplate.h"
#include "draupnir/ui_bricks/menus/entries/help/AboutDraupnirLibEntry.h"
#include "draupnir/ui_bricks/menus/entries/help/AboutQtEntry.h"
#include "draupnir/ui_bricks/menus/entries/help/HelpEntryTemplate.h"
#include "draupnir/utils/ResourceHelper.h"

#include <QtTest>

#include "draupnir-test/helpers/ui/scenarios/MessageBoxScenario.h"

using namespace Draupnir::Ui;
using namespace Draupnir::Resources;

class HelpSource
{
public:
    static QString aboutAppText() { return QString("About These \"Awesome\" Test"); }

    static QDialog* createHelpDialog() { return new QDialog; }
};


/*! @class HelpMenuTemplateIT
 *  @ingroup UiBricksTests
 *  @brief This is a test class for testing basic functionality of the HelpMenuTemplate
 * @todo Tests: Add AboutQtEntry tests. */

class HelpMenuTemplateIT : public QObject
{
    Q_OBJECT
public:
    using HelpMenu = HelpMenuTemplate<
        Draupnir::Ui::AboutAppEntryTemplate<HelpSource>,
        Draupnir::Ui::AboutDraupnirLibEntry,
        Draupnir::Ui::AboutQtEntry,
        Draupnir::Ui::HelpEntryTemplate<HelpSource>
    >;

    HelpMenu* menu = nullptr;

private slots:
    void initTestCase() { menu = new HelpMenu; }
    void cleanupTestCase() { delete menu; menu = nullptr; }

    void test_about_app_entry() {
        // When
        QAction* action = menu->template getUiElement<AboutAppEntryTemplate>();
        QVERIFY(action);
        auto result = MessageBoxScenario::start()
            .accept()
            .verifyDialogDeletion()
        .schedule();
        action->trigger();
        result.waitForFinished();
        // Than
        if (!result.success()) QFAIL(qUtf8Printable(result.error()));
    }

    void test_about_draupnir_lib_entry() {
        // When
        QAction* action = menu->template getUiElement<AboutDraupnirLibEntry>();
        QVERIFY(action);
        action->trigger();
        auto result = MessageBoxScenario::start()
            .verifyIconPixmapImage(ResourceHelper::get().draupnirIcon().pixmap(128,128).toImage())
            .verifyText(ResourceHelper::get().aboutDraupnirLibText())
            .accept()
            .verifyDialogDeletion()
        .schedule();
        result.waitForFinished();
        // Than
        if (!result.success()) QFAIL(qUtf8Printable(result.error()));
    }

    void test_help_entry() {
        // When
        QAction* action = menu->template getUiElement<HelpEntryTemplate>();
        QVERIFY(action);
        action->trigger();
        // Than
        QPointer<QDialog> displayedDialog = UiTestHelper::waitForFirstTopLevelWidget<QDialog>();
        QVERIFY(displayedDialog);

        // When
        displayedDialog->accept();
        // Than
        QTRY_VERIFY(displayedDialog.isNull());
    }
};

QTEST_MAIN(HelpMenuTemplateIT)

#include "HelpMenuTemplateIT.moc"
