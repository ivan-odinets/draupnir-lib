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

#ifndef MESSAGECATEGORIESSELECTORMENUCREATOR_H
#define MESSAGECATEGORIESSELECTORMENUCREATOR_H

class QString;
class QWidget;

namespace Draupnir::Logging
{

class AbstractMessageCategoriesSelectorMenu;

/*! @class MessageCategoriesSelectorMenuCreatorInterface draupnir/logging/factories/MessageCategoriesSelectorMenuCreatorInterface.h
 *  @ingroup Logging
 *  @brief Abstract interface for application-specific message categories selector menu creation.
 *
 *  @details Implementations define how message category selector menus are created for the current application configuration. An
 *           implementation shuld be registered in @ref Draupnir::Logging::MessageCategoriesSelectorMenuFactory during application
 *           setup. */

class MessageCategoriesSelectorMenuCreatorInterface
{
public:
    virtual ~MessageCategoriesSelectorMenuCreatorInterface() = default;

    /*! @brief Creates a message categories selector menu.
     *  @param parent Parent widget for the created menu.
     *  @return Newly created message categories selector menu. */
    [[nodiscard]] virtual AbstractMessageCategoriesSelectorMenu* create(QWidget* parent) const = 0;

    /*! @brief Creates a message categories selector menu.
     *  @param parent Parent widget for the created menu.
     *  @param title Title for the created menu
     *  @return Newly created message categories selector menu. */
    [[nodiscard]] virtual AbstractMessageCategoriesSelectorMenu* create(const QString& title, QWidget* parent) const = 0;
};

} // namespace Draupnir::Logging

#endif // MESSAGECATEGORIESSELECTORMENUCREATOR_H
