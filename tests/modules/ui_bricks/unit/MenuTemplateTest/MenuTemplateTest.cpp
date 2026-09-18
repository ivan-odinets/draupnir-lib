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

#include "draupnir/ui_bricks/menus/components/MenuTemplate.h"

#include <QCoreApplication>
#include <QtTest>

#include "draupnir/ui_bricks/menus/entries/common/ExitApplicationEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileNewEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileOpenEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/RecentFilesEntry.h"
#include "draupnir/ui_bricks/menus/entries/help/AboutQtEntry.h"
#include "draupnir/ui_bricks/menus/entries/decoration/SeparatorEntry.h"
#include "draupnir/ui_bricks/menus/entries/MenuTemplateEntry.h"

#include "draupnir-test/helpers/TypeHelpers.h"

namespace Draupnir::Ui {

/*! @class MenuTemplateTest tests/modules/ui_bricks/unit/MenuTemplateTest/MenuTemplate.cpp
 *  @ingroup UiBricks
 *  @ingroup Tests
 *  @brief Unit test for @ref Draupnir::Ui::MenuTemplate class. */

class MenuTemplateTest final : public QObject
{
    Q_OBJECT
private:
    using Menu = MenuTemplate<
        FileNewEntry,
        FileOpenEntry,
        SeparatorEntry,
        RecentFilesEntry,
        MenuTemplateEntry<[]() { return QString{"Help!"}; },
            FileNewEntry,
            AboutQtEntry
        >
    >;
    Menu* menu;

private slots:
    void init() {
        menu = new Menu;
    }

    void cleanup() {
        delete menu; menu = nullptr;
    }

    void test_count() {
        QCOMPARE(menu->entriesCount(), 5);

        QCOMPARE(menu->recursiveCountOf<FileNewEntry>(), 2);
        QCOMPARE(menu->recursiveCountOf<ExitApplicationEntry>(), 0);
    }

    void test_if_all_entries_properly_initialized() {
        QVERIFY(menu->getUiElement<FileNewEntry>() != nullptr);
        TYPE_COMPARE(decltype(menu->getUiElement<FileNewEntry>()),QAction*);
        QVERIFY(menu->getUiElement<FileOpenEntry>() != nullptr);
        TYPE_COMPARE(decltype(menu->getUiElement<FileOpenEntry>()),QAction*);
        QVERIFY(menu->getUiElementRecursive<RecentFilesEntry>() != nullptr);
        TYPE_COMPARE(decltype(menu->getUiElement<RecentFilesEntry>()),RecentFilesMenu*);

        QVERIFY(menu->getUiElementRecursive<AboutQtEntry>() != nullptr);
        TYPE_COMPARE(decltype(menu->getUiElementRecursive<AboutQtEntry>()),QAction*);
    }

    void test_contains() {
        QVERIFY(menu->contains<FileNewEntry>());
        QVERIFY(menu->contains<FileOpenEntry>());
        QVERIFY(menu->contains<SeparatorEntry>());

        QCOMPARE(menu->contains<AboutQtEntry>(), false);
        QCOMPARE(menu->recursiveContains<AboutQtEntry>(), true);
    }
};

} // namespace Draupnir::Ui

QTEST_MAIN(Draupnir::Ui::MenuTemplateTest)

#include "MenuTemplateTest.moc"
