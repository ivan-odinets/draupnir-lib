!contains(DEFINES, DRAUPNIR_LOGGING_ENABLED) {
    DEFINES += DRAUPNIR_LOGGING_ENABLED

    include(DraupnirGlobal.pri)
    include(UiBricks.pri)

    INCLUDEPATH += $$PWD/../include/logging

    DISTFILES += \
        $$PWD/../docs/pages/Logging.dox

    HEADERS += \
        $$PWD/../include/logging/draupnir/logging/concepts/MessageCategoryTraitConcept.h \
        $$PWD/../include/logging/draupnir/logging/concepts/MessageTypeTraitConcept.h \
        $$PWD/../include/logging/draupnir/logging/concepts/NotificationChannelConcept.h \
        $$PWD/../include/logging/draupnir/logging/core/AbstractMessageHandler.h \
        $$PWD/../include/logging/draupnir/logging/core/AbstractMessageReceiver.h \
        $$PWD/../include/logging/draupnir/logging/core/Logger.h \
        $$PWD/../include/logging/draupnir/logging/core/MessageHandlerTemplate.h \
        $$PWD/../include/logging/draupnir/logging/core/MessageReceiverTemplate.h \
        $$PWD/../include/logging/draupnir/logging/core/MessageSystemTemplate.h \
        $$PWD/../include/logging/draupnir/logging/messages/Message.h \
        $$PWD/../include/logging/draupnir/logging/messages/MessageLevels.h \
        $$PWD/../include/logging/draupnir/logging/messages/MessageType.h \
        $$PWD/../include/logging/draupnir/logging/messages/MessageTypeIconProvider.h \
        $$PWD/../include/logging/draupnir/logging/messages/MessageViewItem.h \
        $$PWD/../include/logging/draupnir/logging/messages/MessageViewItemFields.h \
        $$PWD/../include/logging/draupnir/logging/messages/categories/MessageCategories.h \
        $$PWD/../include/logging/draupnir/logging/messages/categories/serialization/MessageCategoriesSerializer.h \
        $$PWD/../include/logging/draupnir/logging/messages/categories/serialization/MessageCategoriesSerializerInterface.h \
        $$PWD/../include/logging/draupnir/logging/messages/categories/serialization/MessageCategoriesSerializerTemplate.h \
        $$PWD/../include/logging/draupnir/logging/messages/models/MessageListModel.h \
        $$PWD/../include/logging/draupnir/logging/messages/models/MessageListProxyModel.h \
        $$PWD/../include/logging/draupnir/logging/notifications/NotificationDispatcherTemplate.h \
        $$PWD/../include/logging/draupnir/logging/notifications/NotificationTypes.h \
        $$PWD/../include/logging/draupnir/logging/notifications/channels/DialogNotificationChannel.h \
        $$PWD/../include/logging/draupnir/logging/notifications/channels/TrayNotificationChannel.h \
        $$PWD/../include/logging/draupnir/logging/notifications/serialization/NotificationTypesSerializer.h \
        $$PWD/../include/logging/draupnir/logging/notifications/serialization/NotificationTypesSerializerInterface.h \
        $$PWD/../include/logging/draupnir/logging/notifications/serialization/NotificationTypesSerializerTemplate.h \
        $$PWD/../include/logging/draupnir/logging/traits/categories/DefaultMessageCategoryTrait.h \
        $$PWD/../include/logging/draupnir/logging/traits/categories/NetworkMessageCategoryTrait.h \
        $$PWD/../include/logging/draupnir/logging/traits/settings/log_widget/DisplayedMessageCategoriesSettingTrait.h \
        $$PWD/../include/logging/draupnir/logging/traits/settings/log_widget/DisplayedMessageLevelsSettingTrait.h \
        $$PWD/../include/logging/draupnir/logging/traits/settings/log_widget/DisplayedMessageViewItemFieldsSettingTrait.h \
        $$PWD/../include/logging/draupnir/logging/traits/settings/log_widget/IconSizeSetting.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/components/AbstractMessageCategoriesSelectorMenu.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/components/AbstractNotificationTypesSelectorMenu.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/components/MessageCategoriesSelectorMenuTemplate.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/components/MessageLevelsSelectorMenu.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/components/MessageViewItemFieldsSelectorMenu.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/components/NotificationTypesSelectorMenuTemplate.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/entries/settings/MessageNotificationSettingsMenuEntryTemplate.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuCreatorInterface.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuCreatorTemplate.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuFactory.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuCreatorInterface.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuCreatorTemplate.h \
        $$PWD/../include/logging/draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuFactory.h \
        $$PWD/../include/logging/draupnir/logging/ui/widgets/LogWidget.h \
        $$PWD/../include/logging/draupnir/logging/ui/widgets/MessageDisplayWidget.h \
        $$PWD/../include/logging/draupnir/logging/ui/widgets/MessageListView.h \
        $$PWD/../include/logging/draupnir/logging/ui/windows/MessageDisplayDialog.h \
        $$PWD/../include/logging/draupnir/logging/utils/MessageCategoriesRuntimeConfiguratorTemplate.h \
        $$PWD/../include/logging/draupnir/logging/utils/NotificationChannelsRuntimeConfiguratorTemplate.h \
        $$PWD/../include/logging/draupnir/logging/traits/MessageTypeTraitTemplate.h \
        $$PWD/../include/logging/draupnir/logging/traits/settings/MessageNotificationSettingTraitTemplate.h

    SOURCES += \
        $$PWD/../src/logging/core/Logger.cpp \
        $$PWD/../src/logging/messages/MessageLevels.cpp \
        $$PWD/../src/logging/messages/MessageTypeIconProvider.cpp \
        $$PWD/../src/logging/messages/MessageViewItem.cpp \
        $$PWD/../src/logging/messages/MessageViewItemFields.cpp \
        $$PWD/../src/logging/messages/models/MessageListModel.cpp \
        $$PWD/../src/logging/messages/models/MessageListProxyModel.cpp \
        $$PWD/../src/logging/notifications/channels/DialogNotificationChannel.cpp \
        $$PWD/../src/logging/notifications/channels/TrayNotificationChannel.cpp \
        $$PWD/../src/logging/ui/menus/components/MessageLevelsSelectorMenu.cpp \
        $$PWD/../src/logging/ui/menus/components/MessageViewItemFieldsSelectorMenu.cpp \
        $$PWD/../src/logging/ui/menus/factories/MessageCategoriesSelectorMenuFactory.cpp \
        $$PWD/../src/logging/ui/menus/factories/NotificationChannelSelectorMenuFactory.cpp \
        $$PWD/../src/logging/ui/widgets/LogWidget.cpp \
        $$PWD/../src/logging/ui/widgets/MessageDisplayWidget.cpp \
        $$PWD/../src/logging/ui/widgets/MessageListView.cpp \
        $$PWD/../src/logging/ui/windows/MessageDisplayDialog.cpp
}
