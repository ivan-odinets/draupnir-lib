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

#ifndef NOTIFICATIONCHANNELCONCEPT_H
#define NOTIFICATIONCHANNELCONCEPT_H

#include <concepts>

#include "draupnir/logging/messages/Message.h"
#include "draupnir/logging/notifications/NotificationTypes.h"

namespace Draupnir::Logging
{

/*! @concept StaticNotificationChannelConcept draupnir/logging/concepts/NotificationChannelConcept.h
 *  @ingroup Logging
 *  @brief Defines the interface required for statically invoked notification channels.
 *
 *  @details A matching channel must provide static methods for displaying a single message and a list of messages. */

template<class Candidate>
concept StaticNotificationChannelConcept = requires(
    Draupnir::Logging::MessagePtr message, const Draupnir::Logging::MessageList& messageList
) {
    { Candidate::showMessage(message) } -> std::same_as<void>;
    { Candidate::showMessageList(messageList) } -> std::same_as<void>;
};

/*! @concept InstanceNotificationChannelConcept draupnir/logging/concepts/NotificationChannelConcept.h
 *  @ingroup Logging
 *  @brief Defines the interface required for instance-based notification channels.
 *
 *  @details A matching channel must provide instance methods for displaying a single message and a list of messages.
 *
 *           Types satisfying @ref StaticNotificationChannelConcept are explicitly excluded because static methods can also be
 *           invoked through an object instance. */

template<class Candidate>
concept InstanceNotificationChannelConcept = requires(
    Candidate& obj,
    Draupnir::Logging::MessagePtr message, const Draupnir::Logging::MessageList& messageList
) {
    { obj.showMessage(message) } -> std::same_as<void>;
    { obj.showMessageList(messageList) } -> std::same_as<void>;
    requires(!StaticNotificationChannelConcept<Candidate>);
};

/*! @concept NotificationTraitConcept draupnir/logging/concepts/NotificationChannelConcept.h
 *  @ingroup Logging
 *  @brief Defines the interface required for notification traits.
 *
 *  @details A matching trait provides a notification type identifier, translated user-visible name, and configuration key. */

template<class Candidate>
concept NotificationTraitConcept = requires {
    { Candidate::value() } -> std::same_as<NotificationType>;
    { Candidate::displayName() } -> std::same_as<QString>;
    { Candidate::configString() } -> std::same_as<std::string_view>;
};

/*! @concept NotificationChannelConcept draupnir/logging/concepts/NotificationChannelConcept.h
 *  @ingroup Logging
 *  @brief Defines the complete interface required for notification channels.
 *
 *  @details A matching channel must provide a nested `Trait` type satisfying @ref Draupnir::Logging::NotificationTraitConcept
 *           and must satisfy one of the following concepts: either @ref Draupnir::Logging::StaticNotificationChannelConcept
 *           or @ref Draupnir::Logging::InstanceNotificationChannelConcept. */

template<class Candidate>
concept NotificationChannelConcept = requires {
    requires(NotificationTraitConcept<typename Candidate::Trait>);
    { Candidate::Trait::value() } -> std::same_as<NotificationType>;
    { Candidate::Trait::displayName() } -> std::same_as<QString>;
    { Candidate::Trait::configString() } -> std::same_as<std::string_view>;
    requires(StaticNotificationChannelConcept<Candidate> || InstanceNotificationChannelConcept<Candidate>);
};

} // namespace Draupnir::Logging

#endif // NOTIFICATIONCHANNELCONCEPT_H
