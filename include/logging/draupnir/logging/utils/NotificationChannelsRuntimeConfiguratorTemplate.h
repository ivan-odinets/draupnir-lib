#ifndef NOTIFICATIONCHANNELSRUNTIMECONFIGURATORTEMPLATE_H
#define NOTIFICATIONCHANNELSRUNTIMECONFIGURATORTEMPLATE_H

#include "draupnir/logging/notifications/serialization/NotificationTypesSerializer.h"
#include "draupnir/logging/notifications/serialization/NotificationTypesSerializerTemplate.h"
#include "draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuCreatorTemplate.h"
#include "draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuFactory.h"

namespace Draupnir::Logging
{

template<NotificationChannelConcept... NotificationChannels>
class NotificationChannelsRuntimeConfiguratorTemplate
{
    NotificationChannelsRuntimeConfiguratorTemplate() = delete;
    Q_DISABLE_COPY_MOVE(NotificationChannelsRuntimeConfiguratorTemplate);

public:
    static void configure() {
        Draupnir::Settings::ValueSerializerTemplate<NotificationTypes>::registerImplementation(
            new NotificationTypesSerializerTemplate<typename NotificationChannels::Trait...>()
        );
        NotificationChannelSelectorMenuFactory::registerCreator(
            new NotificationChannelSelectorMenuCreatorTemplate<NotificationChannels...>()
        );
    }
};

} // namespace Draupnir::Logging

#endif // NOTIFICATIONCHANNELSRUNTIMECONFIGURATORTEMPLATE_H
