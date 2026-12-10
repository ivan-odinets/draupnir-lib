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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_APPSETTINGS_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_APPSETTINGS_H

#include <QSettings>

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    #include <QEvent>
#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

#include "draupnir/qt_settings_registry/core/AbstractSettingsBackend.h"

class QSettings;

namespace Draupnir::Settings
{

/*! @class AppSettings draupnir/qt_settings_registry/core/AppSettings.h
 *  @ingroup QtSettingsRegistry
 *  @brief Settings backend implementation based on `QSettings`.
 *
 *  @details AppSettings adapts a privately inherited `QSettings` instance to the
 *           @ref Draupnir::Settings::AbstractSettingsBackend interface.
 *
 *           The backend supports the standard settings operations exposed by @ref Draupnir::Settings::AbstractSettingsBackend
 *           and optionally suppresses writes while preserve mode is enabled.
 *
 *           In multithread builds, backend operations and the handling of `QEvent::UpdateRequest` events are serialized
 *           using the same mutex provided by @ref Draupnir::Settings::AbstractSettingsBackend.
 *           The preserve-mode flag is stored atomically.
 *
 * @note Static configuration methods inherited from `QSettings` affect its global configuration.
 *       Configuration should be performed before constructing backend instances and starting concurrent settings operations.
 * @warning The backend must be constructed and destroyed in its owning thread.
 *          All concurrent backend operations must complete before its destruction.
 *
 * @todo Feature: When prepearing *.dll / *.so builds of DraupnirLib - check defines in this class. */

class AppSettings final :
    public AbstractSettingsBackend,
    private QSettings
{
public:
    using QSettings::Format;
    using QSettings::Scope;

    using QSettings::SettingsMap;
    using QSettings::ReadFunc;
    using QSettings::WriteFunc;

    using QSettings::defaultFormat;
    using QSettings::setDefaultFormat;
    using QSettings::setPath;
    using QSettings::registerFormat;

    using QSettings::fileName;

    /*! @brief Constructs a backend using the default `QSettings` configuration. Preserve mode is disabled initially. */
    AppSettings() :
        AbstractSettingsBackend{},
        QSettings{},
        m_preserveConfig{false}
    {}

    explicit AppSettings(Scope scope) :
        AbstractSettingsBackend{},
        QSettings{scope},
        m_preserveConfig{false}
    {}

    AppSettings(const QString& fileName, Format format) :
        AbstractSettingsBackend{},
        QSettings{fileName, format},
        m_preserveConfig{false}
    {}

    explicit AppSettings(const QString& organization, const QString& application = QString{}) :
        AbstractSettingsBackend{},
        QSettings{organization, application},
        m_preserveConfig{false}
    {}

    AppSettings(Scope scope, const QString& organization, const QString& application = QString{}) :
        AbstractSettingsBackend{},
        QSettings{scope, organization, application},
        m_preserveConfig{false}
    {}

    AppSettings(Format format, Scope scope, const QString& organization, const QString& application = QString{}) :
        AbstractSettingsBackend{},
        QSettings{format, scope, organization, application},
        m_preserveConfig{false}
    {}

    /*! @brief Synchronizes and destroys the underlying `QSettings` instance. */
    ~AppSettings() override final {
        QSettings::sync();
    }

    /*! @brief Enables or disables write preservation mode.
     *  @param arg If `true`, write requests observing the enabled preserve mode are ignored.
     * @note Enabling preserve mode does not discard previously pending changes or interrupt ongoing write operations.
     * @todo Design: Review and define the interaction between preserve mode and
     *       setting updates.
     *
     *       Currently, setting values modified while preserve mode is enabled are updated in memory but are not written
     *       to the persistent backend. Disabling preserve mode does not synchronize these values with the backend.
     *
     *       Subsequent attempts to set the same value may also skip persistence because the in-memory value remains
     *       unchanged.
     *
     *       Decide whether disabling preserve mode should trigger synchronization of modified settings, whether subsequent
     *       setting updates should force persistence, or whether the current behavior should be preserved and explicitly
     *       documented. */
    void setPreserveConfig(bool arg) {
#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        m_preserveConfig = arg;
#else // DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        m_preserveConfig.store(arg, std::memory_order_relaxed);
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    }

    /*! @brief Returns whether write preservation mode is enabled.
     *  @return `true` if writes through this backend are currently suppressed. */
    [[nodiscard]] bool preserveConfig() const {
#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        return m_preserveConfig;
#else // DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        return m_preserveConfig.load(std::memory_order_relaxed);
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    }

    using AbstractSettingsBackend::value;
    using AbstractSettingsBackend::setValue;
    using AbstractSettingsBackend::contains;

protected:
    bool _containsImpl(const QString& key) const override final {
        return QSettings::contains(key);
    }

    void _setValueImpl(const QString& key, const QVariant& value) override final {
        if (preserveConfig())
            return;
        QSettings::setValue(key, value);
    }

    QVariant _valueImpl(const QString& key, const QVariant& defaultValue) const override final {
        return QSettings::value(key, defaultValue);
    }

    /*! @brief Handles events delivered to the underlying `QSettings` instance.
     *  @details In multithread builds, `QEvent::UpdateRequest` handling is serialized with backend operations to prevent
     *           concurrent access during automatic synchronization. Other events are forwarded without acquiring the
     *           backend mutex.
     *  @param event Event to handle.
     *  @return Result of the underlying `QSettings` event handler. */
    bool event(QEvent* event) final {
#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        if (event->type() == QEvent::UpdateRequest) {
            QMutexLocker locker{_backendMutex()};
            return QSettings::event(event);
        }
#endif

        return QSettings::event(event);
    }

private:
    Q_DISABLE_COPY(AppSettings);
#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    bool m_preserveConfig;
#else // DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    std::atomic<bool> m_preserveConfig;
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_APPSETTINGS_H
