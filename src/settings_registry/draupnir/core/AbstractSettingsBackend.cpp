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

#include "draupnir/settings_registry/core/AbstractSettingsBackend.h"

#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    #include <QMutexLocker>
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

namespace Draupnir::Settings
{

bool AbstractSettingsBackend::contains(const QString& key) const
{
#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    QMutexLocker locker{&m_mutex};
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    return _containsImpl(key);
}

QVariant AbstractSettingsBackend::value(const QString& key, const QVariant& defaultValue) const
{
#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    QMutexLocker locker{&m_mutex};
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    return _valueImpl(key, defaultValue);
}

void AbstractSettingsBackend::setValue(const QString& key, const QVariant& value)
{
#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    QMutexLocker locker{&m_mutex};
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    _setValueImpl(key, value);
}

} // namespace Draupnir::Settings
