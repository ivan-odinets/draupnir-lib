/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#include "draupnir/logging/ui/widgets/LogWidget.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QPushButton>
#include <QToolButton>
#include <QToolTip>
#include <QVBoxLayout>

#include "draupnir/logging/messages/models/MessageListModel.h"
#include "draupnir/logging/ui/menus/components/AbstractMessageCategoriesSelectorMenu.h"
#include "draupnir/logging/ui/menus/components/MessageLevelsSelectorMenu.h"
#include "draupnir/logging/ui/menus/components/MessageViewItemFieldsSelectorMenu.h"
#include "draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuFactory.h"
#include "draupnir/logging/ui/widgets/MessageListView.h"

namespace Draupnir::Logging
{

LogWidget::LogWidget(QWidget* parent) :
    QWidget{parent},
    w_messagesListView{new MessageListView},
    w_clearLogButton{new QPushButton},
    w_categoriesSelectorMenuButton{new QToolButton},
    w_categroriesSelectorMenu{MessageCategoriesSelectorMenuFactory::create()},
    w_levelsSelectorMenuButton{new QToolButton},
    w_levelsSelectorMenu{new MessageLevelsSelectorMenu},
    w_itemFieldsSelectorMenuButton{new QToolButton},
    w_itemFieldsSelectorMenu{new MessageViewItemFieldsSelectorMenu},
    w_iconSizeLabel{new QLabel},
    w_iconSizeSlider{new QSlider{Qt::Horizontal}}
{
    // Setup layout
    QVBoxLayout* mainLayout = new QVBoxLayout;
    // Setup view controls
    QHBoxLayout* viewControlsLayout = new QHBoxLayout;
    w_categoriesSelectorMenuButton->setPopupMode(QToolButton::InstantPopup);
    w_categoriesSelectorMenuButton->setMenu(w_categroriesSelectorMenu);
    viewControlsLayout->addWidget(w_categoriesSelectorMenuButton);
    w_levelsSelectorMenuButton->setMenu(w_levelsSelectorMenu);
    w_levelsSelectorMenuButton->setPopupMode(QToolButton::InstantPopup);
    viewControlsLayout->addWidget(w_levelsSelectorMenuButton);
    w_itemFieldsSelectorMenuButton->setMenu(w_itemFieldsSelectorMenu);
    w_itemFieldsSelectorMenuButton->setPopupMode(QToolButton::InstantPopup);
    viewControlsLayout->addWidget(w_itemFieldsSelectorMenuButton);
    viewControlsLayout->addStretch();
    mainLayout->addLayout(viewControlsLayout);
    // Setup UI-subelements: MessageListView
    mainLayout->addWidget(w_messagesListView);
    // Setup control elements:
    QHBoxLayout* controlButtonsLayout = new QHBoxLayout;
    // Clear Log
    controlButtonsLayout->addWidget(w_clearLogButton);
    // Stretch
    controlButtonsLayout->addStretch();
    // Icon size related things
    controlButtonsLayout->addWidget(w_iconSizeLabel);
    controlButtonsLayout->addWidget(w_iconSizeSlider);
    // Add control elements layout
    mainLayout->addLayout(controlButtonsLayout);
    // Apply Layout
    setLayout(mainLayout);
    // Setup initial strings
    _retranslateUi();

    // Display default settings values
    using namespace Draupnir::Logging::Settings::LogWidget;
    w_messagesListView->setIconSize(IconSizeSettingTrait::defaultValue());
    w_messagesListView->setDisplayedMessageCategoriesMask(DisplayedMessageCategoriesSettingTrait::defaultValue());
    w_messagesListView->setDisplayedMessageLevelsMask(DisplayedMessageLevelsSettingTrait::defaultValue());
    w_messagesListView->setDisplayedMessageViewItemFieldsMask(DisplayedMessageViewItemFieldsSettingTrait::defaultValue());
    w_iconSizeSlider->setMinimum(12);
    w_iconSizeSlider->setMaximum(128);

    // Connect signals and slots
    connect(w_categroriesSelectorMenu, &AbstractMessageCategoriesSelectorMenu::flagSelectionChanged,
            this, &LogWidget::_onMessageCategoryFilterChanged);
    connect(w_levelsSelectorMenu, &MessageLevelsSelectorMenu::flagSelectionChanged,
            this, &LogWidget::_onMessageLevelFilterChanged);
    connect(w_itemFieldsSelectorMenu, &MessageViewItemFieldsSelectorMenu::flagSelectionChanged,
            this, &LogWidget::_onMessageFieldVisibilityChanged);
    connect(w_iconSizeSlider, &QSlider::valueChanged,
            this, &LogWidget::_onIconSizeChange);
    connect(w_iconSizeSlider, &QSlider::sliderReleased,
            this, &LogWidget::_onIconSizeEditFinished);
    connect(w_clearLogButton, &QPushButton::clicked,
            this, &LogWidget::_onLogClearClicked);
}

void LogWidget::setMessageListModel(MessageListModel* model)
{
    Q_ASSERT_X(model, Q_FUNC_INFO, "Provided model pointer is nullptr");
    w_messagesListView->setModel(model);
}

MessageListModel* LogWidget::messageListModel()
{
    return w_messagesListView->sourceModel();
}

void LogWidget::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::LanguageChange)
        _retranslateUi();

    QWidget::changeEvent(event);
}

void LogWidget::_onMessageCategoryFilterChanged(MessageCategory category, bool arg)
{
    using namespace Draupnir::Logging::Settings::LogWidget;
    w_messagesListView->setMessageCategoryDisplayed(category, arg);
    m_settingsBundle.template set<DisplayedMessageCategoriesSettingTrait>(
        w_categroriesSelectorMenu->selectedMask());
}

void LogWidget::_onMessageLevelFilterChanged(MessageLevel::Value level, bool arg)
{
    using namespace Draupnir::Logging::Settings::LogWidget;
    w_messagesListView->setMessageLevelDisplayed(level, arg);
    m_settingsBundle.template set<DisplayedMessageCategoriesSettingTrait>(
        w_categroriesSelectorMenu->selectedMask());
}

void LogWidget::_onMessageFieldVisibilityChanged(MessageViewItemField::Value value, bool arg)
{
    using namespace Draupnir::Logging::Settings::LogWidget;
    w_messagesListView->setMessageViewItemFieldDisplayed(value, arg);
    m_settingsBundle.template set<DisplayedMessageViewItemFieldsSettingTrait>(
        w_itemFieldsSelectorMenu->selectedMask());
}

void LogWidget::_onIconSizeChange(int newSize)
{
    w_messagesListView->setIconSize(QSize(newSize,newSize));

    const QPoint pos = w_iconSizeSlider->mapToGlobal(
    QPoint(
        w_iconSizeSlider->width() * (newSize - w_iconSizeSlider->minimum()) / (w_iconSizeSlider->maximum() - w_iconSizeSlider->minimum()),
        w_iconSizeSlider->height() / 2)
    );
    QToolTip::showText(pos, QString::number(newSize), w_iconSizeSlider);
}

void LogWidget::_onIconSizeEditFinished()
{
    using namespace Draupnir::Logging::Settings::LogWidget;
    m_settingsBundle.template set<IconSizeSettingTrait>(w_messagesListView->iconSize());
}

void LogWidget::_onLogClearClicked()
{
    Q_ASSERT_X(w_messagesListView->sourceModel(), Q_FUNC_INFO, "MessageListModel must have been set before.");
    w_messagesListView->sourceModel()->clear();
}

void LogWidget::_applyLoadedSettings()
{
    using namespace Draupnir::Logging::Settings::LogWidget;

    // MessageListView -> Displayed Categories
    const auto displayedCategories = m_settingsBundle.get<DisplayedMessageCategoriesSettingTrait>();
    w_messagesListView->setDisplayedMessageCategoriesMask(displayedCategories);
    w_categroriesSelectorMenu->displayMaskSelected(displayedCategories);
    m_settingsBundle.onChanged<DisplayedMessageCategoriesSettingTrait>(
        w_categroriesSelectorMenu, &AbstractMessageCategoriesSelectorMenu::displayMaskSelected);

    // MessageListView -> Displayed Levels
    const auto displayedLevels = m_settingsBundle.get<DisplayedMessageLevelsSettingTrait>();
    w_messagesListView->setDisplayedMessageLevelsMask(displayedLevels);
    w_levelsSelectorMenu->displayMaskSelected(displayedLevels);
    m_settingsBundle.onChanged<DisplayedMessageLevelsSettingTrait>(
        w_levelsSelectorMenu, &MessageLevelsSelectorMenu::displayMaskSelected);

    // MessageListView -> Displayed Message Fields
    const auto displayedFields = m_settingsBundle.get<DisplayedMessageViewItemFieldsSettingTrait>();
    w_messagesListView->setDisplayedMessageViewItemFieldsMask(displayedFields);
    w_itemFieldsSelectorMenu->displayMaskSelected(displayedFields);
    m_settingsBundle.onChanged<DisplayedMessageViewItemFieldsSettingTrait>(
        w_itemFieldsSelectorMenu, &MessageViewItemFieldsSelectorMenu::displayMaskSelected);

    // MessageListView -> IconSize
    const QSize size = m_settingsBundle.template get<IconSizeSettingTrait>();
    if (size.height() != size.width()) {
        w_iconSizeSlider->setSliderPosition(IconSizeSettingTrait::defaultValue().height());
        w_messagesListView->setIconSize(IconSizeSettingTrait::defaultValue());
    } else {
        w_iconSizeSlider->setSliderPosition(size.width());
        w_messagesListView->setIconSize(size);
    }
}

void LogWidget::_retranslateUi()
{
    w_clearLogButton->setText(tr("Clear Log"));
    w_categoriesSelectorMenuButton->setText(tr("Categories"));
    w_levelsSelectorMenuButton->setText(tr("Levels"));
    w_itemFieldsSelectorMenuButton->setText(tr("Displayed Fields"));
    w_iconSizeLabel->setText(tr("Icon size:"));
}

}; // namespace Draupnir::Logging
