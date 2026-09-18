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

#include "draupnir/settings_registry/core/AppSettings.h"

#include <QDebug>
#include <QSettings>

namespace Draupnir::Settings
{

AppSettings::AppSettings() :
    m_preserveConfig{false},
    p_settings{nullptr}
{
    p_settings = new QSettings;
}

AppSettings::~AppSettings()
{
    p_settings->sync();
    delete p_settings;
}

void AppSettings::setPreserveConfig(bool arg)
{
#ifdef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    m_preserveConfig = arg;
#else // DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    m_preserveConfig.store(arg, std::memory_order_relaxed);
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
}

bool AppSettings::preserveConfig() const
{
#ifdef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    return m_preserveConfig;
#else // DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    return m_preserveConfig.load(std::memory_order_relaxed);
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
}

bool AppSettings::_containsImpl(const QString& key) const
{
    Q_ASSERT(p_settings);
    return p_settings->contains(key);
};

void AppSettings::_setValueImpl(const QString& key, const QVariant& value)
{
    Q_ASSERT(p_settings);

    if (preserveConfig())
        return;

    p_settings->setValue(key, value);
};

QVariant AppSettings::_valueImpl(const QString& key, const QVariant& defaultValue) const
{
    Q_ASSERT(p_settings);
    return p_settings->value(key, defaultValue);
}

} // namespace Draupnir::Settings
