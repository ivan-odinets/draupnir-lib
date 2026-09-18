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

#ifndef DMESSAGES_H
#define DMESSAGES_H

/*! @file draupnir/DMessages.h
 *  @ingroup Messages
 *  @brief Umbrella-header for the @ref Messages module. */

// Global
#include "draupnir/DraupnirGlobal.h" // IWYU pragma: keep

// Categories
#include "draupnir/logging/messages/categories/MessageCategories.h"                    // IWYU pragma: keep

// Core
#include "draupnir/logging/core/MessageHandlerTemplate.h" // IWYU pragma: keep
#include "draupnir/logging/messages/Message.h"                     // IWYU pragma: keep
#include "draupnir/logging/messages/MessageLevels.h"               // IWYU pragma: keep
#include "draupnir/logging/messages/MessageType.h"                 // IWYU pragma: keep
#include "draupnir/logging/messages/MessageTypeIconProvider.h"     // IWYU pragma: keep
#include "draupnir/logging/messages/MessageViewItem.h"             // IWYU pragma: keep
#include "draupnir/logging/messages/MessageViewItemFields.h"       // IWYU pragma: keep

// Models
#include "draupnir/logging/messages/models/MessageListModel.h"          // IWYU pragma: keep
#include "draupnir/logging/messages/models/MessageListProxyModel.h"     // IWYU pragma: keep

// Traits
#include "draupnir/logging/traits/MessageTypeTraitTemplate.h"                 // IWYU pragma: keep
#include "draupnir/logging/traits/categories/DefaultMessageCategoryTrait.h"   // IWYU pragma: keep
#include "draupnir/logging/traits/categories/NetworkMessageCategoryTrait.h"   // IWYU pragma: keep

// Ui
#include "draupnir/logging/ui/menus/components/NotificationTypesSelectorMenuTemplate.h"  // IWYU pragma: keep
#include "draupnir/logging/ui/menus/components/MessageLevelsSelectorMenu.h"              // IWYU pragma: keep
#include "draupnir/logging/ui/menus/components/MessageViewItemFieldsSelectorMenu.h"      // IWYU pragma: keep
#include "draupnir/logging/ui/widgets/MessageDisplayWidget.h"                 // IWYU pragma: keep
#include "draupnir/logging/ui/widgets/MessageListView.h"                      // IWYU pragma: keep
#include "draupnir/logging/ui/windows/MessageDisplayDialog.h"                 // IWYU pragma: keep

// Utils
#include "draupnir/logging/utils/MessageCategoriesRuntimeConfiguratorTemplate.h" // IWYU pragma: keep
#include "draupnir/logging/utils/NotificationChannelsRuntimeConfiguratorTemplate.h" // IWYU pragma: keep

#endif // DMESSAGES_H
