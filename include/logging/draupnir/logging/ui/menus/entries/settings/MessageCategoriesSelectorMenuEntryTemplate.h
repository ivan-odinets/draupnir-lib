#ifndef MESSAGECATEGORIESSELECTORMENUENTRYTEMPLATE_H
#define MESSAGECATEGORIESSELECTORMENUENTRYTEMPLATE_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

#include "draupnir/logging/factories/MessageCategoriesSelectorMenuCreatorInterface.h"
#include "draupnir/logging/ui/menus/AbstractMessageCategoriesSelectorMenu.h"
#include "draupnir/settings_registry/core/SettingsBundleTemplate.h"

namespace Draupnir::Logging
{

template<Draupnir::Settings::SettingTraitConcept TSettingTrait>
    requires(Draupnir::Settings::SettingTrait::HasMenuDisplayName<TSettingTrait>)
class MessageCategoriesMenuEntryTemplate :
    public Draupnir::Ui::MenuEntryBaseTemplate<
        MessageCategoriesMenuEntryTemplate<TSettingTrait>, AbstractMessageCategoriesSelectorMenu
    >
{
    using SettingValue = TSettingTrait::Value;

public:
    /*! @brief Settings bundle required by this menu entry. */
    using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<
        TSettingTrait
    >;

    static void registerCreator(MessageCategoriesSelectorMenuCreatorInterface* creator) {
        Q_ASSERT(creator);
        Q_ASSERT(p_creator == nullptr);
        p_creator.reset(creator);
    }

    /*! @brief Creates the `QAction` representing the setting.
     *  @param parent Optional parent widget.
     *  @return Newly allocated `QAction`.
     * @note Boolean settings produce a checkable action. */
    [[nodiscard]] static AbstractMessageCategoriesSelectorMenu* createElement(QWidget* parent = nullptr) {
        Q_ASSERT(p_creator);
        return p_creator->create(displayName(), parent);
    };

    /*! @brief Returns the localized display name provided by the setting trait.
     *  @return Menu display name of TSettingTrait. */
    [[nodiscard]] static QString displayName() { return TSettingTrait::menuDisplayName(); }

    /*! @brief Default constructor. */
    MessageCategoriesMenuEntryTemplate() = default;

    /*! @brief Binds this menu entry to the specified settings source.
     *  @tparam SettingsSource Type of the settings source.
     *  @param source Settings source providing TSettingTrait.
     *  @details The required settings bundle is obtained from `source`. For boolean settings, the `QAction` checked state is
     *           initialized from the current setting value and subscribed to subsequent value changes.
     * @pre source is not null.
     * @pre This menu entry has not already been bound to a settings source.
     * @todo As other `loadSettings`-methods this needs to be standartized.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<class SettingsSource>
    void loadSettings(SettingsSource* source) {
        Q_ASSERT(source);
        Q_ASSERT(!m_setting.isValid());
        m_setting = source->template getSettingsBundle<SettingsBundle>();

        this->uiElement()->displayMaskSelected(m_setting.template get<TSettingTrait>());
        m_setting.template onChanged<TSettingTrait>(this->uiElement(), &AbstractMessageCategoriesSelectorMenu::displayMaskSelected);
    }

    /*! @brief Handles triggering of a boolean setting action.
     *  @param arg New checked state of the QAction.
     *  @details Stores the action checked state directly as the setting value. */
    void onTriggered(bool arg) requires (std::is_same_v<SettingValue, bool>) {
        m_setting.template set<TSettingTrait>(arg);
    };

private:
    static inline std::unique_ptr<MessageCategoriesSelectorMenuCreatorInterface> p_creator;
    SettingsBundle m_setting;
};

} // namespace Draupnir::Logging

#endif // MESSAGECATEGORIESSELECTORMENUENTRYTEMPLATE_H
