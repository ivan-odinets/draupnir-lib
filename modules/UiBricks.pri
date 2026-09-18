!contains(DEFINES, DRAUPNIR_UI_BRICKS_ENABLED) {
    DEFINES += DRAUPNIR_UI_BRICKS_ENABLED

    include(Containers.pri)
    include(DraupnirGlobal.pri)
    include(SettingsRegistry.pri)
    include(DraupnirResources.pri)

    INCLUDEPATH += $$PWD/../include/ui_bricks

    HEADERS += \
        $$PWD/../include/ui_bricks/draupnir/DUiBricks.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/concepts/WidgetEntryConcepts.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/core/MenuEntriesContainerTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/widgets/components/AbstractFixedTabWidget.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/widgets/components/AnimationOverlayWidget.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/widgets/components/FixedCentralTabWidgetTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/widgets/components/FixedTabWidgetTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/widgets/core/WidgetEntryContainerTemplate.h \
        \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/animations/AnimationBuilder.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/animations/FadeOut.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/animations/ParralelAnimationTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/animations/ShrinkToCenter.h \
        \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/concepts/MenuEntryConcepts.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/core/ViewManagerTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/core/selectors/EnumFlagsMaskSelectorBase.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/windows/AnimatedMinimizableToTrayTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/windows/ClosureConfirmationTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/windows/MinimizableOnCloseTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/windows/MinimizableToTrayTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/windows/RememberWindowSizeTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/main_window/UseCentralWidget.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/main_window/UseMenuBar.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/main_window/UseTrayIcon.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/components/MenuBarTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/components/MenuTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/components/RecentFilesMenu.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/MenuTemplateEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/decoration/SectionEntryTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/decoration/SeparatorEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/submenus/FileSubmenuEntryTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/submenus/HelpSubmenuEntryTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/submenus/SettingsSubmenuEntryTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/traits/settings/main_window/MinimizeOnCloseSettingTrait.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/traits/settings/main_window/WindowSizeSettingTrait.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/traits/settings/view_manager/StartWithTrayOnlySettingTrait.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/ui/TrayIcon.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/traits/settings/CentralWidgetIndexSetting.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/traits/settings/main_window/MinimizeToTraySetting.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/utils/CheckableUiElementHelper.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/windows/MainWindowTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/ExtraSettings.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/utils/DialogDecorator.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/utils/MenuEntriesConcatenator.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/utils/SettingsValueUserInput.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/core/selectors/FlagsMaskSelectorBase.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/concepts/WindowFeatureHookConcepts.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/FeatureBase.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/FeatureWithSettingsBaseTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/main_window/MinimizeMainWindowOnClose.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/main_window/MinimizeMainWindowToTray.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/main_window/RememberMainWindowSize.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/features/windows/MinimizableToTrayBaseTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/components/FileMenuTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/components/HelpMenuTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/components/SettingsMenuTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/common/ExitApplicationEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/file/FileCloseEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/file/FileNewEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/file/FileOpenEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/file/FileSaveAsEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/file/FileSaveEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/file/RecentFilesEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/help/AboutAppEntryTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/help/AboutDraupnirLibEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/help/AboutQtEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/help/HelpEntryTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/settings/MinimizeOnCloseEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/settings/MinimizeToTrayEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/settings/OpenSettingsEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/settings/SettingsMenuEntryTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/menus/entries/settings/StartHiddenMenuEntry.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/traits/settings/files/LastUsedDirectorySetting.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/traits/settings/files/RecentFilesListSetting.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/windows/FeaturedWindowTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/utils/WindowUtils.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/concepts/ComponentConcepts.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/concepts/UiEntryConcepts.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/core/UiEntriesContainerTemplate.h \
        $$PWD/../include/ui_bricks/draupnir/ui_bricks/core/UiEntryBaseTemplate.h

    SOURCES += \
        $$PWD/../src/ui_bricks/draupnir/ui/TrayIcon.cpp \
        $$PWD/../src/ui_bricks/widgets/AnimationOverlayWidget.cpp \
        $$PWD/../src/ui_bricks/menus/components/RecentFilesMenu.cpp \
        $$PWD/../src/ui_bricks/menus/entries/help/AboutDraupnirLibEntry.cpp \
        $$PWD/../src/ui_bricks/menus/entries/help/AboutQtEntry.cpp \
        $$PWD/../src/ui_bricks/menus/entries/common/ExitApplicationEntry.cpp

    DISTFILES += \
        $$PWD/../docs/pages/UiBricks.dox
}


