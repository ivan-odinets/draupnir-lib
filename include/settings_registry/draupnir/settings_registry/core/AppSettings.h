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

#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include "draupnir/settings_registry/core/AbstractSettingsBackend.h"

#include <QDebug>
#include <QSettings>
#include <QString>
#include <QVariant>

namespace Draupnir::Settings
{

/*! @class AppSettings draupnir/settings_registry/core/AppSettings.h
 *  @ingroup SettingsRegistry
 *  @brief Settings backend implementation backed by `QSettings`.
 *
 *  @details AppSettings adapts an owned `QSettings` instance to the @ref Draupnir::Settings::AbstractSettingsBackend interface.
 *
 *           The backend supports the standard settings operations exposed by @ref Draupnir::Settings::AbstractSettingsBackend
 *           and optionally suppresses writes while preserve mode is enabled.
 *
 *           Thread synchronization of backend operations is provided by @ref Draupnir::Settings::AbstractSettingsBackend in
 *           multithread mode. The preserve-mode flag is stored atomically in multithread builds.
 *
 * @note AppSettings owns its underlying `QSettings` instance. When constructed from an externally provided `QSettings*`, ownership
 *       is transferred to AppSettings. */

class AppSettings final : public AbstractSettingsBackend
{
public:
    /*! @brief Constructs a backend using the default `QSettings` configuration. Preserve mode is disabled initially. */
    AppSettings();

    /*! @brief Constructs a backend using the provided `QSettings` instance.
     *  @param settings QSettings instance to use as the underlying persistence implementation. Must not be `nullptr`.
     *  @details Ownership of `settings` is transferred to AppSettings. Preserve mode is disabled initially.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    explicit AppSettings(QSettings* settings) :
        m_preserveConfig{false},
        p_settings{settings}
    {
        Q_ASSERT_X(settings, Q_FUNC_INFO, "Provided QSettings pointer is nullptr." );
    }

    /*! @brief Synchronizes and destroys the underlying `QSettings` instance. */
    ~AppSettings() override;

    /*! @brief Enables or disables write preservation mode.
     *  @param preserve If `true`, subsequent write requests through this backend are ignored. */
    void setPreserveConfig(bool arg);

    /*! @brief Returns whether write preservation mode is enabled.
     *  @return `true` if writes through this backend are currently suppressed. */
    [[nodiscard]] bool preserveConfig() const;

protected:
    bool _containsImpl(const QString& key) const override final;
    void _setValueImpl(const QString& key, const QVariant& value) override final;
    QVariant _valueImpl(const QString& key, const QVariant& defaultValue) const override final;

private:
    Q_DISABLE_COPY(AppSettings);
#ifdef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    bool m_preserveConfig;
#else // DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    std::atomic<bool> m_preserveConfig;
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    QSettings*  p_settings;
};

}; // namespace Draupnir::Settings

#endif // APPSETTINGS_H
