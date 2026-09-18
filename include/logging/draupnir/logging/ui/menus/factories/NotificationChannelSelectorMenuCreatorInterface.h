#ifndef NOTIFICATIONCHANNELSELECTORMENUCREATORINTERFACE_H
#define NOTIFICATIONCHANNELSELECTORMENUCREATORINTERFACE_H

class QString;
class QWidget;

namespace Draupnir::Logging
{

class AbstractNotificationTypesSelectorMenu;

class NotificationChannelSelectorMenuCreatorInterface
{
public:
    [[nodiscard]] virtual AbstractNotificationTypesSelectorMenu* create(QWidget* parent = nullptr) = 0;
    [[nodiscard]] virtual AbstractNotificationTypesSelectorMenu* create(const QString& title, QWidget* parent = nullptr) = 0;
};

}

#endif // NOTIFICATIONCHANNELSELECTORMENUCREATORINTERFACE_H
