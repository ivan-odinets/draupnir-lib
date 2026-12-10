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

#ifndef DRAUPNIR_TEST_MOCKS_SETTINGSBACKENDMOCKTEMPLATE_H
#define DRAUPNIR_TEST_MOCKS_SETTINGSBACKENDMOCKTEMPLATE_H

#include <QDebug>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/qt_settings_registry/core/AbstractSettingsBackend.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"
#include "draupnir/utils/meta/detectors/is_one_of.h"

/*! @class SettingsBackendMockTemplate tests/common/mocks/SettingsBackendMockTemplate.h
 *  @ingroup TestHelpers
 *  @brief This is a mock class implementing @ref Draupnir::Settings::AbstractSettingsBackend interface. */

template<Draupnir::Settings::SettingTraitConcept... SettingTraits>
class SettingsBackendMockTemplate final : public Draupnir::Settings::AbstractSettingsBackend
{
public:
    ~SettingsBackendMockTemplate() final = default;

    void reset() { m_values.clear(); }

    template<Draupnir::Settings::PrimitiveSettingTraitConcept Trait>
    QVariant getVariant() const {
        static_assert(draupnir::utils::is_one_of_v<Trait, SettingTraits...>);
        const QString key = QString::fromUtf8(Trait::settingKeyView().data(), static_cast<int>(Trait::settingKeyView().size()));
        return value(key, Draupnir::Settings::ValueSerializerTemplate<typename Trait::Value>::toVariant(Trait::defaultValue()));
    }

    template<Draupnir::Settings::PrimitiveSettingTraitConcept Trait>
    void setVariant(const QVariant& value) {
        static_assert(draupnir::utils::is_one_of_v<Trait, SettingTraits...>);
        _setValueImpl(Trait::settingKeyView().data(), value);
    }

protected:
    bool _containsImpl(const QString& key) const final {
        return m_values.contains(key);
    }

    QVariant _valueImpl(const QString& key, const QVariant& defaultValue = QVariant{}) const final {
        return m_values.value(key, defaultValue);
    }

    void _setValueImpl(const QString& key, const QVariant& value) final {
        m_values.insert(key, value);
    }

private:
    QHash<QString, QVariant> m_values;
};

#endif // DRAUPNIR_TEST_MOCKS_SETTINGSBACKENDMOCKTEMPLATE_H
