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

#ifndef MESSAGEHANDLERTEMPLATE_H
#define MESSAGEHANDLERTEMPLATE_H

#include "draupnir/logging/concepts/MessageTypeTraitConcept.h"
#include "draupnir/logging/messages/models/MessageListModel.h"
#include "draupnir/logging/core/AbstractMessageHandler.h"
#include "draupnir/logging/concepts/NotificationChannelConcept.h"
#include "draupnir/logging/notifications/NotificationDispatcherTemplate.h"
#include "draupnir/logging/traits/settings/MessageNotificationSettingTraitTemplate.h"
#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/utils/meta/macro/compile_time_class.h"

namespace Draupnir::Logging
{

namespace TemplateArgs
{

template<MessageTypeTraitConcept...>
struct MessageTypeTraitsWrapper { DRAUPNIR_DEFINE_COMPILE_TIME_CLASS(MessageTypeTraitsWrapper); };

template<NotificationChannelConcept...>
struct NotificationChannelsWrapper { DRAUPNIR_DEFINE_COMPILE_TIME_CLASS(NotificationChannelsWrapper); };

}; // namespace TemplateArgs


template<class, class>
class MessageHandlerTemplate
{
    static_assert(false);
};

template<
    MessageTypeTraitConcept... MessageTypeTraits,
    NotificationChannelConcept... NotificationChannels
>
class MessageHandlerTemplate<
    TemplateArgs::MessageTypeTraitsWrapper<MessageTypeTraits...>,
    TemplateArgs::NotificationChannelsWrapper<NotificationChannels...>
> : public AbstractMessageHandler
{
    using _NotificationDispatcher = NotificationDispatcherTemplate<
        NotificationChannels...
    >;

public:
    using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<
        MessageNotificationSettingTraitTemplate<MessageTypeTraits>...
    >;

    static constexpr bool isMessageTypeKnown(const MessageType& type) {
        return ((MessageTypeTraits::type() == type) || ...);
    }

    template<class SettingsSource>
    void loadSettings(SettingsSource* source) {
        static_assert(SettingsBundle::template canBeFullyPopulatedFrom<SettingsSource>());
        Q_ASSERT(source);
        m_settings = source->template getSettingsBundle<SettingsBundle>();
    }

    MessageListModel* messages() { return &m_messageListModel; }

    void handleMessage(const MessagePtr& message) final {
        m_messageListModel.append(message);

        auto notificationMask = notificationTypesFor(message->type());
        if (notificationMask.none())
            return;

        if constexpr (_NotificationDispatcher::hasInstanceChannels_v) {
            m_notificationDispatcher.showMessage(notificationMask, message);
        } else {
            _NotificationDispatcher::showMessage(notificationMask, message);
        }
    };

    void handleMessageList(const MessageList& messageList) final {
        m_messageListModel.append(messageList);

        QMap<NotificationTypes, MessageList> notificationTypesMap;
        for (const auto& message : messageList) {
            const auto mask = notificationTypesFor(message->type());
            if (mask.any())
                notificationTypesMap[mask].append(message);
        }

        for (auto i = notificationTypesMap.cbegin(); i != notificationTypesMap.cend(); i++) {
            if constexpr (_NotificationDispatcher::hasInstanceChannels_v) {
                m_notificationDispatcher.showMessageList(i.key(), i.value());
            } else {
                _NotificationDispatcher::showMessageList(i.key(), i.value());
            }
        }
    }

    auto& notificationDispatcher() { return m_notificationDispatcher; }

    NotificationTypes notificationTypesFor(MessageType messageType) const final {
        return _notificationTypesForImpl<MessageTypeTraits...>(messageType);
    };

    void setNotificationTypesFor(MessageType messageType, NotificationTypes notificationTypes) final {
        _setNotificationTypesForImpl<MessageTypeTraits...>(messageType, notificationTypes);
    };

private:
    SettingsBundle m_settings;
    MessageListModel m_messageListModel;
    [[no_unique_address]] _NotificationDispatcher m_notificationDispatcher;

    template<MessageTypeTraitConcept First, MessageTypeTraitConcept... Rest>
    inline NotificationTypes _notificationTypesForImpl(MessageType type) const {
        if (First::type() == type) {
            return m_settings.template get<MessageNotificationSettingTraitTemplate<First>>();
        }

        if constexpr (sizeof...(Rest) > 0)
            return _notificationTypesForImpl<Rest...>(type);
        else
            return NotificationType::NoNotification;
    }

    template<MessageTypeTraitConcept First, MessageTypeTraitConcept... Rest>
    inline void _setNotificationTypesForImpl(MessageType messageType, NotificationTypes notificationTypes) {
        if (First::type() == messageType) {
            m_settings.template set<MessageNotificationSettingTraitTemplate<First>>(notificationTypes);
            return;
        }

        if constexpr (sizeof...(Rest) > 0)
            _setNotificationTypesForImpl<Rest...>(messageType, notificationTypes);
    }
};

} // namespace Deaupnir::Logging

#endif // MESSAGEHANDLERTEMPLATE_H
