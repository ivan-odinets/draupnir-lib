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

#ifndef MESSAGETYPETRAITTEMPLATE_H
#define MESSAGETYPETRAITTEMPLATE_H

#include "draupnir/logging/concepts/MessageCategoryTraitConcept.h"
#include "draupnir/logging/messages/MessageType.h"
#include "draupnir/utils/type_wrappers/fixed_string.h"

namespace Draupnir::Logging
{

/*! @class MessageTypeTraitTemplate draupnir/logging/traits/MessageTypeTraitTemplate.h
 *  @ingroup Logging
 *  @brief Defines a message type trait from a category trait and severity level.
 *  @tparam CategoryTrait Message category trait satisfying @ref Draupnir::Logging::MessageCategoryTraitConcept.
 *  @tparam Level Built-in severity level associated with the message type.
 *
 *  @details Combines a compile-time message category trait with a built-in message severity level. The resulting trait
 *           provides the complete @ref Draupnir::Logging::MessageType and its configuration string.
 *
 *           The configuration string is formed by concatenating the category configuration token with the severity-level
 *           configuration token.
 *
 *
 * @see Draupnir::Logging::MessageLevel
 * @see Draupnir::Logging::MessageTypeTraitConcept */

template<MessageCategoryTraitConcept CategoryTrait, MessageLevel::Value Level>
class MessageTypeTraitTemplate
{
public:
    MessageTypeTraitTemplate() = delete;
    Q_DISABLE_COPY_MOVE(MessageTypeTraitTemplate);

    /*! @brief Returns the message type represented by this trait.
     *  @return Message type combining `Level` with the category supplied by `CategoryTrait`. */
    static constexpr MessageType type() {
        return MessageType(Level, CategoryTrait::value());
    }

    /*! @brief Returns the configuration string for this message type.
     *  @return Latin-1 string containing the category and severity-level configuration tokens.
     *  @details The returned string references static internal storage and remains valid for the lifetime of the application.
     * @todo Question: Decide on the proper formatting of the config string.
     * @todo Question: Check if here there is a way to switch to the consteval / constexpr context. */
    static constexpr std::string_view settingKeyView() {
        return SettingKeyStorage;
    }

    [[nodiscard]] static QString menuDisplayName() {
        return CategoryTrait::displayName() + " - " + MessageLevel::toDisplayName(Level);
    }

private:
    static consteval auto _makeSettingKey() {
        constexpr auto category = CategoryTrait::configString();

        constexpr auto maybeLevel = MessageLevel::ConfigSerializer::toTokenView(Level);
        static_assert(maybeLevel.has_value(), "MessageLevel must have a config string.");
        constexpr auto level = maybeLevel.value();

        return draupnir::utils::fixed_string<category.size()>(category) + "_" +
               draupnir::utils::fixed_string<level.size()>(level);
    }

    inline static constexpr auto SettingKeyStorage = _makeSettingKey();
};

} // namespace Draupnir::Logging

#endif // MESSAGETYPETRAITTEMPLATE_H
