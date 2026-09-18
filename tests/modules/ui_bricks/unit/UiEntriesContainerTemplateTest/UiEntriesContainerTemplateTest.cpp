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

#include "draupnir/ui_bricks/core/UiEntriesContainerTemplate.h"
#include "draupnir/ui_bricks/menus/entries/MenuTemplateEntry.h"
#include "draupnir/ui_bricks/menus/entries/common/ExitApplicationEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileNewEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileOpenEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileSaveEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/FileSaveAsEntry.h"
#include "draupnir/ui_bricks/menus/entries/file/RecentFilesEntry.h"
#include "draupnir/ui_bricks/menus/entries/submenus/FileSubmenuEntryTemplate.h"

#include <QtTest>

#include "draupnir-test/helpers/TypeHelpers.h"
#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"
#include "draupnir-test/ui/widgets/entries/WidgetEntries.h"

using namespace Draupnir::Ui;

/*! @class UiEntriesContainerTemplateTest tests/ui_bricks/unit/UiEntriesContainerTemplateTest/UiEntriesContainerTemplateTest.cpp
 *  @ingroup UiBricksTests
 *  @brief Unit test for the @ref Draupnir::Ui::UiEntriesContainerTemplate. */

class UiEntriesContainerTemplateTest final : public QObject
{
    Q_OBJECT
public:
    using FileMenuEntry = FileSubmenuEntryTemplate<FileNewEntry, ExitApplicationEntry>;

    using RandomSubmenuEntry = MenuTemplateEntry<
        []() { return QObject::tr("RANDOM!"); },
        FileSaveAsEntry,
        FileNewEntry
    >;

    using TestedContainer = UiEntriesContainerTemplate<
        FileNewEntry,
        FileOpenEntry,
        RecentFilesEntry,
        FileMenuEntry,
        PushButtonEntry,
        WidgetWithSettingsEntry,
        RandomSubmenuEntry
    >;

    using SettingsSource = Draupnir::Settings::SettingsTraitsConcatenator<
        TestedContainer
    >::to<Draupnir::Settings::SettingsSourceMockTemplate>;
    SettingsSource mockedRegistry;

    TestedContainer* container = nullptr;

private slots:
    void init() { container = new TestedContainer; }
    void cleanup() { delete container; container = nullptr; }

    void test_entries_counting() {
        // General amount of entries
        QCOMPARE(container->entriesCount(), 7u);
        QCOMPARE(container->recursiveEntriesCount(), 11u);

        // Counting specific entries
        QCOMPARE(container->recursiveCountOf<FileNewEntry>(), 3u);
        QCOMPARE(container->recursiveCountOf<ExitApplicationEntry>(), 1u);
        QCOMPARE(container->recursiveCountOf<PushButtonEntry>(), 1u);
        QCOMPARE(container->recursiveCountOf<RandomSubmenuEntry>(), 1u);
        QCOMPARE(container->recursiveCountOf<FileSaveEntry>(), 0u);
    }

    void test_entries_presence() {
        // Non-recursive
        QCOMPARE(container->contains<FileNewEntry>(), true);
        QCOMPARE(container->contains<PushButtonEntry>(), true);
        QCOMPARE(container->contains<ExitApplicationEntry>(), false);
        QCOMPARE(container->contains<FileSaveEntry>(), false);

        // Recursive
        QCOMPARE(container->recursiveContains<FileNewEntry>(), true);
        QCOMPARE(container->recursiveContains<PushButtonEntry>(), true);
        QCOMPARE(container->recursiveContains<ExitApplicationEntry>(), true);
        QCOMPARE(container->recursiveContains<FileSaveEntry>(), false);
    }

    void test_settings_loading() {
        // Given
        QCOMPARE(container->getUiElement<WidgetWithSettingsEntry>()->settingsBundle.isValid(), false);
        // When
        container->loadSettings(&mockedRegistry);
        // Than
        QCOMPARE(container->getUiElement<WidgetWithSettingsEntry>()->settingsBundle.isValid(), true);
    }

    void test_get_ui_element_by_index() {
        QVERIFY(container->getUiElement<0>());
        { using actual_t = decltype(container->getUiElement<0>());
          TYPE_COMPARE(actual_t, QAction*); }
        { const auto* constPtr = container;
          using actual_t = decltype(constPtr->getUiElement<0>());
          TYPE_COMPARE(actual_t, const QAction*); }
    }

    void test_get_ui_element_by_entry() {
        QVERIFY(container->getUiElement<FileNewEntry>());
        { using actual_t = decltype(container->getUiElement<FileNewEntry>());
          TYPE_COMPARE(actual_t, QAction*); }
        { const auto* constPtr = container;
          using actual_t = decltype(constPtr->getUiElement<FileNewEntry>());
          TYPE_COMPARE(actual_t, const QAction*); }
    }

    void test_get_ui_element_by_entry_template() {
        QVERIFY(container->getUiElement<FileSubmenuEntryTemplate>());
        { using actual_t = decltype(container->getUiElement<FileSubmenuEntryTemplate>());
          TYPE_COMPARE(actual_t, FileMenuEntry::ElementType*); }
        { const auto* constPtr = container;
          using actual_t = decltype(constPtr->getUiElement<FileSubmenuEntryTemplate>());
          TYPE_COMPARE(actual_t, const FileMenuEntry::ElementType*); }
    }

    void test_get_ui_elementu_by_a1tp_entry_template() {
        QVERIFY(container->getUiElement<RandomSubmenuEntry>());
        { using actual_t = decltype(container->getUiElement<RandomSubmenuEntry>());
          TYPE_COMPARE(actual_t, RandomSubmenuEntry::ElementType*); }
        { const auto* constPtr = container;
          using actual_t = decltype(constPtr->getUiElement<RandomSubmenuEntry>());
          TYPE_COMPARE(actual_t, const RandomSubmenuEntry::ElementType*); }
    }

    void test_type_get_ui_element_recursive_by_entry() {
        QVERIFY(container->getUiElementRecursive<FileNewEntry>());
        QVERIFY(container->getUiElementRecursive<ExitApplicationEntry>());
        { using actual_t = decltype(container->getUiElementRecursive<FileNewEntry>());
          TYPE_COMPARE(actual_t, QAction*); }
        { const auto* constPtr = container;
          using actual_t = decltype(constPtr->getUiElementRecursive<FileNewEntry>());
          TYPE_COMPARE(actual_t, const QAction*); }
    }

    void test_get_all_ui_elements() {
        auto firstLevelNewFilesTuple = container->getAllUiElements<FileNewEntry>();
        { std::size_t actual = std::tuple_size<decltype(firstLevelNewFilesTuple)>();
          std::size_t expected = container->countOf<FileNewEntry>();
          QCOMPARE(actual, expected); }

        std::apply([](auto&... element) {
            auto compareOne = [](auto&& e) { QCOMPARE(e->text(), FileNewEntry::displayName()); };
            (..., compareOne(element));
        }, firstLevelNewFilesTuple);

        { [[maybe_unused]] auto emptyTuple = container->getAllUiElements<ExitApplicationEntry>();
          std::size_t actual = std::tuple_size<decltype(emptyTuple)>();
          QCOMPARE(actual, 0u);
          TYPE_COMPARE(decltype(emptyTuple), std::tuple<>); }

        { [[maybe_unused]] auto emptyTuple = container->getAllUiElements<FileSaveEntry>();
          std::size_t actual = std::tuple_size<decltype(emptyTuple)>();
          QCOMPARE(actual, 0u);
          TYPE_COMPARE(decltype(emptyTuple),std::tuple<>); }
    }

    void test_recursive_get_all_ui_elements() {
        auto allNewFilesTuple = container->recursiveGetAllUiElements<FileNewEntry>();
        { std::size_t actual = std::tuple_size<decltype(allNewFilesTuple)>();
          std::size_t expected = container->recursiveCountOf<FileNewEntry>();
          QCOMPARE(actual, expected); }

        std::apply([](auto&... element) {
            auto compareOne = [](auto&& e) { QCOMPARE(e->text(), FileNewEntry::displayName()); };
            (..., compareOne(element));
        }, allNewFilesTuple);

        [[maybe_unused]] auto emptyTuple = container->getAllUiElements<FileSaveEntry>();
        QCOMPARE(std::tuple_size<decltype(emptyTuple)>(), 0u);
        TYPE_COMPARE(decltype(emptyTuple),std::tuple<>);
    }

    void test_for_each() {
        int failureCount = 0;
        container->forEachUiElement([&failureCount]<Draupnir::Ui::UiEntryConcept Entry>(typename Entry::ElementType* element){
            if (element == nullptr)
                failureCount++;
        });
        QCOMPARE(failureCount, 0);
    }

    void test_for_each_recursive() {
        int failureCount = 0;
        container->recursiveForEachUiElement([&failureCount]<Draupnir::Ui::UiEntryConcept Entry>(typename Entry::ElementType* element) {
            if (element == nullptr)
                failureCount++;
        });
        QCOMPARE(failureCount, 0);
    }
};

QTEST_MAIN(UiEntriesContainerTemplateTest)

#include "UiEntriesContainerTemplateTest.moc"
