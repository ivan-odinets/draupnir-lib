#ifndef MESSAGENOTIFICATIONSETTINGSMENUENTRYTEMPLATE_H
#define MESSAGENOTIFICATIONSETTINGSMENUENTRYTEMPLATE_H

#include "draupnir/logging/concepts/MessageTypeTraitConcept.h"
#include "draupnir/logging/ui/menus/factories/NotificationChannelSelectorMenuFactory.h"
#include "draupnir/logging/ui/menus/components/AbstractNotificationTypesSelectorMenu.h"
#include "draupnir/logging/traits/settings/MessageNotificationSettingTraitTemplate.h"
#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Logging
{

template<Draupnir::Logging::MessageTypeTraitConcept MessageType>
class MessageNotificationSettingsMenuEntryTemplate :
    public Draupnir::Ui::MenuEntryBaseTemplate<
        MessageNotificationSettingsMenuEntryTemplate<MessageType>,
        AbstractNotificationTypesSelectorMenu
    >
{
    using _SettingTrait = MessageNotificationSettingTraitTemplate<MessageType>;

public:

    using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<_SettingTrait>;

    MessageNotificationSettingsMenuEntryTemplate() {
        QObject::connect(
            this->uiElement(),
            &AbstractNotificationTypesSelectorMenu::flagSelectionChanged,
            [this](NotificationTypes mask){
                m_setting.template set<_SettingTrait>(mask);
            }
        );
    }

    template<class SettingsSource>
    void loadSettings(SettingsSource* source) {
        m_setting = source->template getSettingsBundle<SettingsBundle>();
        this->uiElement()->displayMaskSelected(m_setting.template get<_SettingTrait>());

        m_setting.template onChanged<_SettingTrait>(
            this->uiElement(),
            &AbstractNotificationTypesSelectorMenu::displayMaskSelected
        );
    }

    static AbstractNotificationTypesSelectorMenu* createElement() {
        auto* result = NotificationChannelSelectorMenuFactory::create();
        result->setTitle(displayName());
        return result;
    }

    static QString displayName() {
        return MessageType::menuDisplayName();
    }

private:
    SettingsBundle m_setting;
};

}

#endif // MESSAGENOTIFICATIONSETTINGSMENUENTRYTEMPLATE_H
