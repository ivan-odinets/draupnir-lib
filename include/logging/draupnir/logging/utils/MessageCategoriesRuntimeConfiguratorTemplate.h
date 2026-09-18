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

#ifndef MESSAGECATEGORIESRUNTIMECONFIGURATORTEMPLATE_H
#define MESSAGECATEGORIESRUNTIMECONFIGURATORTEMPLATE_H

#include "draupnir/logging/concepts/MessageCategoryTraitConcept.h"

#include "draupnir/logging/messages/categories/serialization/MessageCategoriesSerializer.h"
#include "draupnir/logging/messages/categories/serialization/MessageCategoriesSerializerTemplate.h"
#include "draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuCreatorTemplate.h"
#include "draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuFactory.h"

namespace Draupnir::Logging
{

template<MessageCategoryTraitConcept... MessageCategories>
class MessageCategoriesRuntimeConfiguratorTemplate
{
    MessageCategoriesRuntimeConfiguratorTemplate() = delete;
    Q_DISABLE_COPY_MOVE(MessageCategoriesRuntimeConfiguratorTemplate);

public:
    static void configure() {
        MessageCategoriesSelectorMenuFactory::registerCreator(
            new MessageCategoriesSelectorMenuCreatorTemplate<MessageCategories...>()
        );
        Draupnir::Settings::ValueSerializerTemplate<Draupnir::Logging::MessageCategories>::registerImplementation(
            new MessageCategoriesSerializerTemplate<MessageCategories...>()
        );
    }
};

} // namespace Draupnir::Logging

#endif // MESSAGECATEGORIESRUNTIMECONFIGURATORTEMPLATE_H
