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

#ifndef USETRAYICON_H
#define USETRAYICON_H

#include <QSystemTrayIcon>

#include "draupnir/ui_bricks/concepts/ComponentConcepts.h"

namespace Draupnir::Ui::Features
{

/*! @struct UseTrayIcon draupnir/ui_bricks/traits/features/UseTrayIcon.h
 *  @ingroup UiBricks
 *  @brief This is a class. */

template<Draupnir::Ui::Components::SystemTrayIconConcept _TrayIcon = QSystemTrayIcon>
class UseTrayIcon
{
public:
    /*! @brief Alias for the tray icon type used by this feature. */
    using TrayIcon = _TrayIcon;
};

}; // namespace Draupnir::Ui::Features

#endif // USETRAYICON_H
