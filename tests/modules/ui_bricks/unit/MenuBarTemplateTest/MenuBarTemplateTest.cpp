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

#include "draupnir/ui_bricks/menus/components/MenuBarTemplate.h"
#include "draupnir/ui_bricks/menus/entries/common/ExitApplicationEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileNewEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileOpenEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileSaveEntry.h"
#include "draupnir/ui_bricks/menus/entries/decoration/SeparatorEntry.h"

#include <QtTest>

using namespace Draupnir::Ui;

/*! @class MenuBarTemplateTest tests/ui_bricks/unit/MenuBarTemplateTest/MenuBarTemplateTest.cpp
 *  @ingroup UiBricksTests
 *  @brief Unit test for the @ref Draupnir::Ui::MenuBarTemplate class. */

class MenuBarTemplateTest final : public QObject
{
    Q_OBJECT
private slots:
    void test_initialization() {
        MenuBarTemplate<
            FileNewEntry,
            FileOpenEntry,
            SeparatorEntry,
            ExitApplicationEntry
        > testMenuBar;

        QCOMPARE(testMenuBar.entriesCount(), 4u);
        QVERIFY(testMenuBar.contains<FileNewEntry>());
        QVERIFY(testMenuBar.contains<FileOpenEntry>());
        QVERIFY(testMenuBar.contains<SeparatorEntry>());
        QVERIFY(testMenuBar.contains<ExitApplicationEntry>());
        QVERIFY(!testMenuBar.contains<FileSaveEntry>());
    }
};

QTEST_MAIN(MenuBarTemplateTest)

#include "MenuBarTemplateTest.moc"
