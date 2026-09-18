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

#ifndef MESSAGECATEGORIESSELECTORMENUCREATORTEMPLATE_H
#define MESSAGECATEGORIESSELECTORMENUCREATORTEMPLATE_H

#include "draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuCreatorInterface.h"

#include "draupnir/logging/concepts/MessageCategoryTraitConcept.h"

#include "draupnir/logging/ui/menus/components/MessageCategoriesSelectorMenuTemplate.h"

namespace Draupnir::Logging
{

/*! @class MessageCategoriesSelectorMenuCreatorTemplate draupnir/logging/factories/MessageCategoriesSelectorMenuCreatorTemplate.h
 *  @ingroup Logging
 *  @brief Creates message categories selector menus for a fixed set of message categories.
 *  @tparam Categories Message category traits available in the application.
 *
 *  @details This class implements MessageCategoriesSelectorMenuCreatorInterface for a compile-time-defined set of message category
 *           traits.
 *
 *           It acts as a bridge between the application-specific compile-time message category configuration and the runtime
 *           @ref Draupnir::Logging::MessageCategoriesSelectorMenuFactory. */

template<Draupnir::Logging::MessageCategoryTraitConcept... Categories>
class MessageCategoriesSelectorMenuCreatorTemplate final : public MessageCategoriesSelectorMenuCreatorInterface
{
public:
    using Menu = MessageCategoriesSelectorMenuTemplate<Categories...>;

    ~MessageCategoriesSelectorMenuCreatorTemplate() final = default;

    /*! @brief Creates a message categories selector menu.
     *  @param parent Parent widget of the created menu.
     *  @return Newly created message categories selector menu. */
    [[nodiscard]] AbstractMessageCategoriesSelectorMenu* create(QWidget* parent = nullptr) const final {
        return new Menu(parent);
    };

    /*! @brief Creates a titled message categories selector menu.
     *  @param title Title of the created menu.
     *  @param parent Parent widget of the created menu.
     *  @return Newly created message categories selector menu. */
    [[nodiscard]] AbstractMessageCategoriesSelectorMenu* create(const QString& title, QWidget* parent = nullptr) const final {
        return new Menu(title, parent);
    };
};

} // namespace Draupnir::Logging

#endif // MESSAGECATEGORIESSELECTORMENUCREATORTEMPLATE_H
