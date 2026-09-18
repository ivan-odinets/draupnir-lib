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
#include <QDebug>

#include "draupnir/logging/messages/MessageTypeIconProvider.h"
#include "draupnir/logging/utils/MessageSystemTypeBuilder.h"
#include "draupnir/logging/ui/widgets/MessageDisplayWidget.h"
#include "draupnir/logging/traits/MessageTypeTraitTemplate.h"
#include "draupnir/logging/core/MessageHandlerTemplate.h"
#include "draupnir/logging/messages/categories/MessageCategories.h"
#include "draupnir/logging/traits/categories/DefaultMessageCategoryTrait.h"
#include "draupnir/logging/traits/categories/NetworkMessageCategoryTrait.h"
#include "draupnir/logging/messages/MessageViewItem.h"
#include "draupnir/logging/notifications/channels/DialogNotificationChannel.h"
#include "draupnir/logging/utils/NotificationChannelsRuntimeConfiguratorTemplate.h"

#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"
#include "draupnir-test/helpers/ui/scenarios/MessageDisplayDialogScenario.h"

#include <QtTest>

using namespace Draupnir::Logging;
using namespace Draupnir::Settings;

/*! @class MessageSystemTemplateIT tests/modules/notifications/integration/MessageSystemTemplateIT.cpp
 *  @ingroup MessageSystemTests
 *  @brief Integration test for the @ref Draupnir::MessageSystem::MessageHandlerTemplate class. */

class MessageSystemTemplateIT final : public QObject
{
    Q_OBJECT
private:
///@name MessageType traits
///@{
    using DefaultInfoTypeTrait = MessageTypeTraitTemplate<DefaultMessageCategoryTrait, MessageLevel::Info>;
    using DefaultWarningTypeTrait = MessageTypeTraitTemplate<DefaultMessageCategoryTrait, MessageLevel::Warning>;
    using DefaultErrorTypeTrait = MessageTypeTraitTemplate<DefaultMessageCategoryTrait, MessageLevel::Error>;
///@}

    using MessageSystem = typename MessageSystemTypeBuilder::start
        ::withCategories<DefaultMessageCategoryTrait, NetworkMessageCategoryTrait>
        ::notifyFor<DefaultInfoTypeTrait, DefaultWarningTypeTrait, DefaultErrorTypeTrait>
        ::via<DialogNotificationChannel>
    ::type;

    using SettingsRegistryMocked = typename Draupnir::Settings::SettingsTraitsConcatenator<
        MessageSystem::SettingsBundle
    >::to<Draupnir::Settings::SettingsSourceMockTemplate>;

    MessagePtr dummyMessage = nullptr;
    MessageList dummyMessageList = MessageList{};
    SettingsRegistryMocked* settingsSource = nullptr;
    MessageSystem* messageSystem = nullptr;

private slots:
    void initTestCase() {
        dummyMessage = Message::create("Very Important Message", MessageLevel::Info);
        dummyMessageList = MessageList{
            Message::create("One",   MessageLevel::Debug),
            Message::create("two",   MessageLevel::Info),
            Message::create("Three", MessageLevel::Warning),
            Message::create("Four",  MessageLevel::Error)
        };

        settingsSource = new SettingsRegistryMocked;
        messageSystem = new MessageSystem;
        messageSystem->loadSettings(settingsSource);
        messageSystem->handler()->setNotificationTypesFor(dummyMessage->type(), NotificationType::DialogNotification);
    }

    void cleanupTestCase() {
        delete messageSystem; messageSystem = nullptr;
    }

    void cleanup() {
        messageSystem->handler()->messages()->clear();
    }

    void test_logging_messages() {
        UiScenarioResult result = MessageDisplayDialogScenario::start()
            .verifyMessagesDisplayed({dummyMessage})
            .accept()
            .verifyDialogDeletion()
        .schedule();
        Logger::get().logMessage(dummyMessage);
        result.waitForFinished();
        if (!result.success()) QFAIL(qUtf8Printable(result.error()));
        QCOMPARE(messageSystem->handler()->messages()->rowCount(), 1);
        QCOMPARE(messageSystem->handler()->messages()->messageAt(0), dummyMessage);

        Logger::get().logMessageList(dummyMessageList);
        QCOMPARE(messageSystem->handler()->messages()->rowCount(), 1 + dummyMessageList.count());
    }

    void test_log_widget_trait_readiness() {
        LogWidget* widget = LogWidgetEntry::createElement();
        QVERIFY(widget);

        UiScenarioResult result = MessageDisplayDialogScenario::start()
            .verifyMessagesDisplayed({dummyMessage})
            .accept()
            .verifyDialogDeletion()
        .schedule();
        Logger::get().logMessage(dummyMessage);

        QTRY_COMPARE(widget->messageListModel()->rowCount(), 1);
    }
};

QTEST_MAIN(MessageSystemTemplateIT)

#include "MessageSystemTemplateIT.moc"
