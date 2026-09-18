#include "draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuFactory.h"

#include "draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuCreatorInterface.h"

namespace Draupnir::Logging
{

std::unique_ptr<NotificationChannelSelectorMenuCreatorInterface> NotificationChannelSelectorMenuFactory::p_creator = nullptr;

AbstractNotificationTypesSelectorMenu* NotificationChannelSelectorMenuFactory::create(QWidget* parent)
{
    Q_ASSERT_X(p_creator, Q_FUNC_INFO, "");
    return p_creator->create(parent);
}

AbstractNotificationTypesSelectorMenu* NotificationChannelSelectorMenuFactory::create(const QString& title, QWidget* parent)
{
    Q_ASSERT(p_creator);
    return p_creator->create(title, parent);
}

void NotificationChannelSelectorMenuFactory::registerCreator(NotificationChannelSelectorMenuCreatorInterface* creator)
{
    Q_ASSERT(creator);
    Q_ASSERT(p_creator == nullptr);
    p_creator.reset(creator);
}

};
