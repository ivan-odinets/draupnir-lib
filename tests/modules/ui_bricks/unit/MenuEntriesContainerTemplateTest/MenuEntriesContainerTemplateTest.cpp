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

#include "draupnir/ui_bricks/menus/core/MenuEntriesContainerTemplate.h"

#include <QCoreApplication>
#include <QtTest>

#include "draupnir/ui_bricks/menus/entries/MenuTemplateEntry.h"
#include "draupnir/ui_bricks/menus/entries/common/ExitApplicationEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileNewEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileOpenEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileSaveEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileSaveAsEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/RecentFilesEntry.h"
#include "draupnir/ui_bricks/menus/entries/decoration/SeparatorEntry.h"
#include "draupnir/ui_bricks/menus/entries/submenus/FileSubmenuEntryTemplate.h"

#include "draupnir-test/helpers/TypeHelpers.h"

class DummyUiElement {
public:
    void addAction(QAction* action) { actionsAdded.append(action); }
    void addMenu(QMenu* menu) { menusAdded.append(menu); }

    QList<QAction*> actionsAdded;
    QList<QMenu*> menusAdded;
};

namespace Draupnir::Ui
{

/*! @class MenuEntriesContainerTemplateTest tests/ui_bricks/unit/MenuEntriesContainerTemplateTest/MenuEntriesContainerTemplateTest.cpp
 *  @brief Unit test for the @ref Draupnir::Ui::MenuEntriesContainerTemplate.
 * @todo Clean-up: Move DummyUiElement to some better place. */

class MenuEntriesContainerTemplateTest final : public QObject
{
    Q_OBJECT
public:
    MenuEntriesContainer<
        FileNewEntry, FileOpenEntry,
        RecentFilesEntry
    > flatContainer;

    using FileSubMenuEntry = FileSubmenuEntryTemplate<
        FileOpenEntry, FileNewEntry
    >;
    using TemplateSubMenuEntry = MenuTemplateEntry<[]() { return QString{}; },
        FileSaveEntry, MenuTemplateEntry<[]() { return QString{}; },
            FileSaveEntry, FileNewEntry,
            MenuTemplateEntry<[]() { return QString{}; }, FileSaveAsEntry>
        >
    >;
    using ComplexMenuContainer = MenuEntriesContainer<
        FileNewEntry,
        FileSubMenuEntry,
        TemplateSubMenuEntry,
        FileSaveEntry
    >;
    ComplexMenuContainer randomNestedContainer;

private slots:
    void test_entries_count_and_presence() {
        QCOMPARE(flatContainer.entriesCount(), 3u);
        QCOMPARE(flatContainer.getUiElement<0>(), flatContainer.getUiElement<FileNewEntry>());
        QCOMPARE(flatContainer.getUiElement<1>(), flatContainer.getUiElement<FileOpenEntry>());
        QCOMPARE(flatContainer.getUiElement<2>(), flatContainer.getUiElement<RecentFilesEntry>());

        QCOMPARE(randomNestedContainer.recursiveCountOf<FileNewEntry>(),3);
        QCOMPARE(randomNestedContainer.recursiveCountOf<FileOpenEntry>(),1);
        QCOMPARE(randomNestedContainer.recursiveCountOf<FileSaveEntry>(),3);
        QCOMPARE(randomNestedContainer.recursiveCountOf<FileSaveAsEntry>(),1);
        QCOMPARE(randomNestedContainer.recursiveCountOf<ExitApplicationEntry>(), 0);
    }

    void test_getAllInstances() {
        auto allNewFilesTuple = randomNestedContainer.recursiveGetAllUiElements<FileNewEntry>();
        QCOMPARE(std::tuple_size<decltype(allNewFilesTuple)>(), randomNestedContainer.recursiveCountOf<FileNewEntry>());

        std::apply([](auto&... element) {
            auto compareOne = [](auto&& e) { QCOMPARE(e->text(), FileNewEntry::displayName()); };
            (..., compareOne(element));
        }, allNewFilesTuple);

        [[maybe_unused]] auto emptyTuple = randomNestedContainer.getAllUiElements<ExitApplicationEntry>();
        QCOMPARE(std::tuple_size<decltype(emptyTuple)>(), 0u);
        TYPE_COMPARE(decltype(emptyTuple),std::tuple<>);
    }

    void test_connectionViaOnMethod() {
        QAction* newAction = flatContainer.getUiElement<FileNewEntry>();
        QAction* openAction = flatContainer.getUiElement<FileOpenEntry>();

        int newClickCount = 0;
        flatContainer.on<FileNewEntry>([&newClickCount](){
            newClickCount++;
        });

        int openClickCount = 0;
        flatContainer.on<FileOpenEntry>([&openClickCount](){
            openClickCount++;
        });

        newAction->trigger();
        QCOMPARE(newClickCount, 1);
        QCOMPARE(openClickCount, 0);

        openAction->trigger();
        openAction->trigger();
        QCOMPARE(newClickCount, 1);
        QCOMPARE(openClickCount, 2);
    }

    void test_populateUiElement() {
        MenuEntriesContainer<
            FileNewEntry, FileOpenEntry, SeparatorEntry,
            RecentFilesEntry
        > flatContainer;

        DummyUiElement dummyUi;
        flatContainer.populateUiElement(&dummyUi);

        QCOMPARE(dummyUi.actionsAdded.count(), 3);
        QCOMPARE(dummyUi.menusAdded.count(), 1);
    }

    void test_type_getUiElement_index() {
        { using actual_t = decltype(randomNestedContainer.getUiElement<0>());
          TYPE_COMPARE(actual_t, QAction*); }
        { const auto& constRef = randomNestedContainer;
          using actual_t = decltype(constRef.getUiElement<0>());
          TYPE_COMPARE(actual_t, const QAction*); }
    }

    void test_type_getUiElement_trait() {
        { using actual_t = decltype(randomNestedContainer.getUiElement<FileNewEntry>());
            TYPE_COMPARE(actual_t, QAction*); }
        { const auto& constRef = randomNestedContainer;
          using actual_t = decltype(constRef.getUiElement<FileNewEntry>());
          TYPE_COMPARE(actual_t, const QAction*); }
    }

    // void test_type_getUiElement_template_tp() {
    //     { using actual_t = decltype(randomNestedContainer.getUiElement<FileMenuTemplate>());
    //       TYPE_COMPARE(actual_t,typename FileSubMenuEntry::Type*); }
    //     { const auto& constRef = randomNestedContainer;
    //       using actual_t = decltype(constRef.getUiElement<FileMenuTemplate>());
    //       TYPE_COMPARE(actual_t,const typename FileSubMenuEntry::Type*); }
    // }

    // void test_type_getUiElement_template_a1tp() {
    //     { using actual_t = decltype(randomNestedContainer.getUiElement<TemplateSubMenuEntry>());
    //       TYPE_COMPARE(actual_t,typename TemplateSubMenuEntry::Type*); }
    //     { const auto& constRef = randomNestedContainer;
    //       using actual_t = decltype(constRef.getUiElement<TemplateSubMenuEntry>());
    //       TYPE_COMPARE(actual_t,const typename TemplateSubMenuEntry::Type*); }
    // }

    // void test_type_getUiElementRecursive_trait() {
    //     { using actual_t = decltype(randomNestedContainer.getUiElementRecursive<FileSaveAsEntry>());
    //         TYPE_COMPARE(actual_t, QAction*); }
    //     { const auto& constRef = randomNestedContainer;
    //       using actual_t = decltype(constRef.getUiElementRecursive<FileSaveAsEntry>());
    //       TYPE_COMPARE(actual_t, const QAction*); }
    // }

    // void test_type_getAllUiElementsIf() {
    //     { using actual_t = decltype(randomNestedContainer.getAllUiElementsIf<IsActionEntry>());
    //       using expected_t = std::tuple<QAction*,QAction*>;
    //       TYPE_COMPARE(actual_t, expected_t); }
    //     { const auto& constRef = randomNestedContainer;
    //       using actual_t = decltype(constRef.getAllUiElementsIf<IsActionEntry>());
    //       using expected_t = std::tuple<const QAction*, const QAction*>;
    //       TYPE_COMPARE(actual_t, expected_t); }
    // }

    // void test_type_getAllUiElements() {
    //     { using actual_t = decltype(randomNestedContainer.getAllUiElements<FileNewEntry>());
    //       using expected_t = std::tuple<QAction*>;
    //       TYPE_COMPARE(actual_t, expected_t); }
    //     { const auto& constRef = randomNestedContainer;
    //       using actual_t = decltype(constRef.getAllUiElements<FileNewEntry>());
    //       using expected_t = std::tuple<const QAction*>;
    //       TYPE_COMPARE(actual_t, expected_t); }
    // }

    // void test_type_recursiveGetAllUiElementsIf() {
    //     { using actual_t = decltype(randomNestedContainer.recursiveGetAllUiElementsIf<IsActionEntry>());
    //       using expected_t = std::tuple<QAction*,QAction*,QAction*,QAction*,QAction*,QAction*,QAction*,QAction*>;
    //       TYPE_COMPARE(actual_t, expected_t); }
    //     { const auto& constRef = randomNestedContainer;
    //       using actual_t = decltype(constRef.recursiveGetAllUiElementsIf<IsActionEntry>());
    //       using expected_t = std::tuple<const QAction*, const QAction*, const QAction*, const QAction*,
    //                                     const QAction*, const QAction*, const QAction*, const QAction*>;
    //       TYPE_COMPARE(actual_t, expected_t); }
    // }

    // void test_type_recursiveGetAllUiElements() {
    //     { using actual_t = decltype(randomNestedContainer.recursiveGetAllUiElements<FileNewEntry>());
    //       using expected_t = std::tuple<QAction*, QAction*, QAction*>;
    //       TYPE_COMPARE(actual_t, expected_t); }
    //     { const auto& constRef = randomNestedContainer;
    //       using actual_t = decltype(constRef.recursiveGetAllUiElements<FileNewEntry>());
    //       using expected_t = std::tuple<const QAction*, const QAction*, const QAction*>;
    //       TYPE_COMPARE(actual_t, expected_t); }
    // }
};

} // namespace Draupnir::Ui

QTEST_MAIN(Draupnir::Ui::MenuEntriesContainerTemplateTest)

#include "MenuEntriesContainerTemplateTest.moc"
