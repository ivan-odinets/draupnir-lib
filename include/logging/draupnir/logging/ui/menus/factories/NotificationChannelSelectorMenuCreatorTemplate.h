#ifndef NOTIFICATIONCHANNELSELECTORMENUCREATORTEMPLATE_H
#define NOTIFICATIONCHANNELSELECTORMENUCREATORTEMPLATE_H

#include "draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuCreatorInterface.h"

#include "draupnir/logging/concepts/NotificationChannelConcept.h"
#include "draupnir/logging/ui/menus/components/NotificationTypesSelectorMenuTemplate.h"

namespace Draupnir::Logging
{

template<NotificationChannelConcept... NotificationTypes>
class NotificationChannelSelectorMenuCreatorTemplate final : public NotificationChannelSelectorMenuCreatorInterface
{
public:
    [[nodiscard]] AbstractNotificationTypesSelectorMenu* create(QWidget* parent = nullptr) final {
        return new NotificationTypesSelectorMenuTemplate<typename NotificationTypes::Trait...>(parent);
    };
    [[nodiscard]] AbstractNotificationTypesSelectorMenu* create(const QString& title, QWidget* parent = nullptr) final {
        return new NotificationTypesSelectorMenuTemplate<typename NotificationTypes::Trait...>(title, parent);
    };
};


} // namespace Draupnir::Logging

#endif // NOTIFICATIONCHANNELSELECTORMENUCREATORTEMPLATE_H
