/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef DRAUPNIR_DUIBRICKS_H
#define DRAUPNIR_DUIBRICKS_H

/*! @file draupnir/DUiBricks.h"
 *  @ingroup UiBricks
 *  @brief This file is a general include for all entities from the @ref UiBricks module. */

// Global
#include "draupnir/DraupnirGlobal.h" // IWYU pragma: keep

#include "draupnir/ui_bricks/ui/TrayIcon.h"                // IWYU pragma: keep

// Animations
#include "draupnir/ui_bricks/animations/AnimationBuilder.h"          // IWYU pragma: keep
#include "draupnir/ui_bricks/animations/FadeOut.h"                   // IWYU pragma: keep
#include "draupnir/ui_bricks/animations/ParralelAnimationTemplate.h" // IWYU pragma: keep
#include "draupnir/ui_bricks/animations/ShrinkToCenter.h"            // IWYU pragma: keep

// Core
#include "draupnir/ui_bricks/core/ViewManagerTemplate.h"           // IWYU pragma: keep

// Traits - Features
#include "draupnir/ui_bricks/features/windows/AnimatedMinimizableToTrayTemplate.h" // IWYU pragma: keep
#include "draupnir/ui_bricks/features/ExtraSettings.h"             // IWYU pragma: keep
#include "draupnir/ui_bricks/features/windows/ClosureConfirmationTemplate.h" // IWYU pragma: keep
#include "draupnir/ui_bricks/features/main_window/MinimizeMainWindowToTray.h" // IWYU pragma: keep
#include "draupnir/ui_bricks/features/main_window/MinimizeMainWindowOnClose.h" // IWYU pragma: keep
#include "draupnir/ui_bricks/features/main_window/UseTrayIcon.h"         // IWYU pragma: keep
#include "draupnir/ui_bricks/features/main_window/RememberMainWindowSize.h"        // IWYU pragma: keep

// Traits - Menu Entries
#include "draupnir/ui_bricks/menus/entries/decoration/SectionEntryTemplate.h"         // IWYU pragma: keep
#include "draupnir/ui_bricks/menus/entries/decoration/SeparatorEntry.h"       // IWYU pragma: keep
#include "draupnir/ui_bricks/menus/entries/MenuTemplateEntry.h"     // IWYU pragma: keep

// Ui - Menus
#include "draupnir/ui_bricks/menus/components/MenuBarTemplate.h"   // IWYU pragma: keep
#include "draupnir/ui_bricks/menus/components/MenuTemplate.h"      // IWYU pragma: keep
#include "draupnir/ui_bricks/menus/components/RecentFilesMenu.h"   // IWYU pragma: keep

// Ui - Widgets
#include "draupnir/ui_bricks/widgets/components/FixedCentralTabWidgetTemplate.h"  // IWYU pragma: keep
#include "draupnir/ui_bricks/widgets/components/AbstractFixedTabWidget.h"                 // IWYU pragma: keep
#include "draupnir/ui_bricks/widgets/components/FixedTabWidgetTemplate.h"         // IWYU pragma: keep

// Ui - Windows
#include "draupnir/ui_bricks/windows/MainWindowTemplate.h"   // IWYU pragma: keep

#endif // DRAUPNIR_UIBRICKS_H
