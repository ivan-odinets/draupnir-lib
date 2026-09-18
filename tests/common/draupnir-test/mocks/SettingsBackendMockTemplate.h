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

#ifndef SETTINGSBACKENDMOCKTEMPLATE_H
#define SETTINGSBACKENDMOCKTEMPLATE_H

#include <QDebug>

#include "draupnir/settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/settings_registry/core/AbstractSettingsBackend.h"
#include "draupnir/settings_registry/serialization/ValueSerializerTemplate.h"

/*! @class SettingsBackendMockTemplate tests/common/mocks/SettingsBackendMockTemplate.h
 *  @ingroup TestHelpers
 *  @brief This is a mock class implementing @ref Draupnir::Settings::AbstractSettingsBackend interface. This class initializes
 *         internal tuple with SettingTemplate objects for each of the SettingTraits specified. Settings values are initialized
 *         as default values. */

template<Draupnir::Settings::SettingTraitConcept... SettingTraits>
class SettingsBackendMockTemplate final : public Draupnir::Settings::AbstractSettingsBackend
{
public:
    ~SettingsBackendMockTemplate() final = default;

protected:
    bool _containsImpl(const QString& key) const final {
        return _containsImpl<SettingTraits...>(key);
    }

    QVariant _valueImpl(const QString& key, const QVariant& defaultValue = QVariant{}) const {
        return _valueImpl<0, SettingTraits...>(key, defaultValue);
    }

    void _setValueImpl(const QString& key, const QVariant& value) final {
        _setValueImpl<0, SettingTraits...>(key,value);
    }

    template<Draupnir::Settings::PrimitiveSettingTraitConcept Trait>
    QVariant getQVariant() {
        return value(
            Trait::key(),
            Draupnir::Settings::ValueSerializerTemplate<typename Trait::Value>::toQVariant(Trait::defaultValue())
        );
    }

private:
    std::array<QVariant, sizeof...(SettingTraits)> m_variantArray;

    template<class First,class... Rest>
    bool _containsImpl(const QString& key) const {
        if (First::key() == key)
            return true;

        if constexpr (sizeof...(Rest) > 0) {
            return _containsImpl<Rest...>(key);
        } else {
            return false;
        }
    }

    template<std::size_t Index, class First,class... Rest>
    QVariant _valueImpl(const QString& key, const QVariant& defaultValue = QVariant()) const {
        if (First::key() == key)
            return m_variantArray.at(Index);

        if constexpr (sizeof...(Rest) > 0) {
            return _valueImpl<Index+1, Rest...>(key,defaultValue);
        } else {
            return defaultValue;
        }
    }

    template<std::size_t Index, class First,class... Rest>
    void _setValueImpl(const QString& key, const QVariant& value) {
        if (First::key() == key) {
            m_variantArray[Index] = value;
            return;
        }

        if constexpr (sizeof...(Rest) > 0)
            _setValueImpl<Index+1, Rest...>(key,value);
    }
};

#endif // SETTINGSBACKENDMOCKTEMPLATE_H
