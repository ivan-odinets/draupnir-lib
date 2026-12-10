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

#ifndef MESSAGERECEIVERTEMPLATE_H
#define MESSAGERECEIVERTEMPLATE_H

#include "draupnir/logging/core/AbstractMessageReceiver.h"

#include "draupnir/logging/concepts/MessageCategoryTraitConcept.h"
#include "draupnir/logging/messages/categories/serialization/MessageCategoriesSerializerInterface.h"
#include "draupnir/logging/messages/models/MessageListModel.h"

namespace Draupnir::Logging
{

template<MessageCategoryTraitConcept... MessageCategoryTraits>
class MessageReceiverTemplate :
    public AbstractMessageReceiver,
    public MessageCategoriesSerializerInterface
{
public:
    using ConfigSerializer = ::Draupnir::Settings::FlagsConfigStringSerializerTemplate<
        MessageCategories,
        Draupnir::Settings::ValueTokenEntryTemplate<
            []() { return MessageCategoryTraits::value(); }, []() { return MessageCategoryTraits::configString(); }>...,
        Draupnir::Settings::FlagsMaskTokenEntryTemplate<MessageCategories::All, "all">,
        Draupnir::Settings::FlagsMaskTokenEntryTemplate<MessageCategories::None, "none">
    >;

    std::expected<MessageCategories, QString> fromConfigString(const QString &configString) const final {
        return ConfigSerializer::fromConfigString(configString);
    }

    QString toConfigString(MessageCategories mask) const final {
        return ConfigSerializer::toConfigString(mask);
    }

    MessageListModel* messages() { return &m_messageListModel; }

    void handleMessage(const MessagePtr& message) override {
        m_messageListModel.append(message);
    }

    void handleMessageList(const MessageList& messageList) override {
        m_messageListModel.append(messageList);
    };

private:
    MessageListModel m_messageListModel;
};

} // namespace Draupnir::Logging

#endif // MESSAGERECEIVERTEMPLATE_H
