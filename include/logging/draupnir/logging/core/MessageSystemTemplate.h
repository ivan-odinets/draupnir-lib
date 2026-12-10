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

#ifndef MESSAGESYSTEMTEMPLATE_H
#define MESSAGESYSTEMTEMPLATE_H

#include "draupnir/logging/core/MessageHandlerTemplate.h"
#include "draupnir/logging/core/Logger.h"
#include "draupnir/logging/concepts/MessageCategoryTraitConcept.h"
#include "draupnir/logging/messages/MessageTypeIconProvider.h"
#include "draupnir/logging/traits/widgets/LogWidgetTrait.h"
#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"
#include "draupnir/logging/utils/MessageCategoriesRuntimeConfiguratorTemplate.h"
#include "draupnir/logging/utils/NotificationChannelsRuntimeConfiguratorTemplate.h"
#include "draupnir/logging/messages/MessageViewItem.h"

namespace Draupnir::Logging
{

/*! @brief Type-pack wrapper for explicit categoriy trait types.
 *  @ingroup MessageSystem
 *  @tparam Traits Trait types describing displayed MessagaCategories entries. */

template<class... Traits>
struct CategoriesTraitsWrapper { DRAUPNIR_DEFINE_COMPILE_TIME_CLASS(CategoriesTraitsWrapper); };

template<MessageCategoryTraitConcept... MessageCategories>
class MessageCategoryTraitContainer {};

template<class,class>
class MessageNotificationsContainer;

template<
    MessageTypeTraitConcept... MessageTypes,
    NotificationChannelConcept... NotificationTypes
>
class MessageNotificationsContainer<
    TemplateArgs::MessageTypeTraitsWrapper<MessageTypes...>,
    TemplateArgs::NotificationChannelsWrapper<NotificationTypes...>
> {};

template<class,class,class>
class MessageSystemTemplate;

/*! @class MessageSystemTemplate
 *  @brief This is a class.
 * @todo Feature: Add validation of input: No duplicates, all categories used in types should be registered. */

template<
    MessageCategoryTraitConcept... MessageCategories,
    MessageTypeTraitConcept... MessageTypes,
    NotificationChannelConcept... NotificationTypes,
    class MessageIconProvider/* = Draupnir::Messages::AbstractMessageViewIconProvider*/
>
class MessageSystemTemplate<
    MessageCategoryTraitContainer<MessageCategories...>,
    MessageNotificationsContainer<
        TemplateArgs::MessageTypeTraitsWrapper<MessageTypes...>,
        TemplateArgs::NotificationChannelsWrapper<NotificationTypes...>
    >,
    MessageIconProvider
>
{
    using MessageHandler = MessageHandlerTemplate<
        TemplateArgs::MessageTypeTraitsWrapper<MessageTypes...>,
        TemplateArgs::NotificationChannelsWrapper<NotificationTypes...>
    >;

public:
    using SettingsBundle = Draupnir::Settings::SettingsTraitsConcatenator<
        typename MessageHandler::SettingsBundle,
        typename Draupnir::Logging::LogWidget::SettingsBundle
    >::toSettingsBundle;

    MessageSystemTemplate() {
        // Categories
        MessageCategoriesRuntimeConfiguratorTemplate<MessageCategories...>::configure();
        // Notifications
        NotificationChannelsRuntimeConfiguratorTemplate<NotificationTypes...>::configure();

        // Register Log Widget model
        LogWidgetEntry::p_model = m_messageHandler.messages();

        MessageViewItem::registerIconProvider(new MessageIconProvider);
        Draupnir::Logging::Logger::get().setMessageReceiver(handler());
    }

    template<class SettingsSource>
    void loadSettings(SettingsSource* source) {
        m_messageHandler.template loadSettings<SettingsSource>(source);
    }

    [[nodiscard]] MessageHandler* handler() { return &m_messageHandler; }

private:
    MessageHandler m_messageHandler;
};

}; // Draupnir::MessageSystem

#endif // MESSAGESYSTEMTEMPLATE_H
