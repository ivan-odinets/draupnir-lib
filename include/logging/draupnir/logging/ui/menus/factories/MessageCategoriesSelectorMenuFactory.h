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

#ifndef MESSAGECATEGORIESSELECTORMENUFACTORY_H
#define MESSAGECATEGORIESSELECTORMENUFACTORY_H

#include <memory>

class QString;
class QWidget;

namespace Draupnir::Logging
{

class AbstractMessageCategoriesSelectorMenu;
class MessageCategoriesSelectorMenuCreatorInterface;

/*! @class MessageCategoriesSelectorMenuFactory draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuFactory.h
 *  @ingroup Logging
 *  @brief Application-wide factory for creating message categories selector menus.
 *
 *  @details The factory provides a runtime creation point for @ref Draupnir::Logging::AbstractMessageCategoriesSelectorMenu instances
 *           without exposing the application-specific concrete menu type.
 *
 *           A @ref Draupnir::Logging::MessageCategoriesSelectorMenuCreatorInterface implementation must be registered before @ref
 *           create() is used. The factory takes ownership of the registered creator and uses it for all subsequent menu creation
 *           requests. */

class MessageCategoriesSelectorMenuFactory
{
public:
    /*! @brief Creates a message categories selector menu.
     *  @param parent Parent widget of the created menu.
     *  @return Newly created message categories selector menu.
     * @pre A creator must be registered with @ref registerCreator(). */
    [[nodiscard]] static AbstractMessageCategoriesSelectorMenu* create(QWidget* parent = nullptr);

    /*! @brief Creates a titled message categories selector menu.
     *  @param title Title of the created menu.
     *  @param parent Parent widget of the created menu.
     *  @return Newly created message categories selector menu.
     * @pre A creator must be registered with @ref registerCreator(). */
    [[nodiscard]] static AbstractMessageCategoriesSelectorMenu* create(const QString& title, QWidget* parent = nullptr);

    /*! @brief Registers the application-specific menu creator.
     *  @param creator Creator used for subsequent menu creation requests.
     *  @details The factory takes ownership of `creator`. The passed pointer must not be deleted by the caller after registration.
     * @pre `creator` must not be `nullptr`.
     * @pre No creator has been registered previously. */
    static void registerCreator(MessageCategoriesSelectorMenuCreatorInterface* creator);

private:
    static std::unique_ptr<MessageCategoriesSelectorMenuCreatorInterface> p_creator;
};

} // namespace Draupnir::Logging

#endif // MESSAGECATEGORIESSELECTORMENUFACTORY_H
