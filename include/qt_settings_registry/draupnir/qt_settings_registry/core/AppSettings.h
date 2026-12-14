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
 *           The backend supports the standard settings operations exposed by
 *           @ref Draupnir::Settings::AbstractSettingsBackend and provides runtime control over whether
 *           write requests are forwarded to the underlying `QSettings` instance.
 *
 *           Writes are enabled by default. Disabling writes does not affect read operations
 *           or discard previously accepted changes.
 *
 *           In multithread builds, backend operations and the handling of `QEvent::UpdateRequest` events are serialized
 *           using the same mutex provided by @ref Draupnir::Settings::AbstractSettingsBackend.
 *           The write-enable flag is stored atomically.
 *
 * @note Static configuration methods inherited from `QSettings` affect its global configuration.
 *       Configuration should be performed before constructing backend instances and starting concurrent settings operations.
 * @warning The backend must be constructed and destroyed in its owning thread.
 *          All concurrent backend operations must complete before its destruction. */

class AppSettings final :
    public AbstractSettingsBackend,
    private QSettings
{
    /*! @brief Initial write-enable state shared by all constructors. */
    static constexpr inline bool defaultWritesEnabled = true;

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

    /*! @brief Constructs a backend using the default `QSettings` configuration.
     * @note Write operations are enabled initially. */
    AppSettings() :
        AbstractSettingsBackend{},
        QSettings{},
        m_writesEnabled{defaultWritesEnabled}
    {}

    explicit AppSettings(Scope scope) :
        AbstractSettingsBackend{},
        QSettings{scope},
        m_writesEnabled{defaultWritesEnabled}
    {}

    AppSettings(const QString& fileName, Format format) :
        AbstractSettingsBackend{},
        QSettings{fileName, format},
        m_writesEnabled{defaultWritesEnabled}
    {}

    explicit AppSettings(const QString& organization, const QString& application = QString{}) :
        AbstractSettingsBackend{},
        QSettings{organization, application},
        m_writesEnabled{defaultWritesEnabled}
    {}

    AppSettings(Scope scope, const QString& organization, const QString& application = QString{}) :
        AbstractSettingsBackend{},
        QSettings{scope, organization, application},
        m_writesEnabled{defaultWritesEnabled}
    {}

    AppSettings(Format format, Scope scope, const QString& organization, const QString& application = QString{}) :
        AbstractSettingsBackend{},
        QSettings{format, scope, organization, application},
        m_writesEnabled{defaultWritesEnabled}
    {}

    /*! @brief Synchronizes and destroys the underlying `QSettings` instance. */
    ~AppSettings() override final {
        QSettings::sync();
    }

    /*! @brief Enables or disables write operations through this backend.
     *  @param arg If `true`, write requests are forwarded to the underlying `QSettings` instance.
     *             If `false`, write requests are silently ignored.
     *  @details Changing the write-enable state does not affect read operations.
     *           Write requests are evaluated against the current write-enable state when
     *           they reach the underlying backend implementation.
     *
     * @note Disabling writes does not discard previously pending changes or interrupt ongoing write operations.
     * @note Enabling writes does not replay previously ignored write requests.
     * @note In multithread builds, changing the write-enable state is atomic but does not constitute
     *       a synchronization barrier for ongoing backend operations.
     * @todo Design: Review and define the interaction between backend write control and
     *       setting updates.
     *
     *       Currently, setting values modified while backend writes are disabled are updated in memory
     *       but are not written to the persistent backend. Re-enabling writes does not synchronize
     *       these values with the backend.
     *
     *       Subsequent attempts to set the same value may also skip persistence because the in-memory value remains
     *       unchanged.
     *
     *       Decide whether re-enabling writes should trigger synchronization of modified settings, whether subsequent
     *       setting updates should force persistence, or whether the current behavior should be preserved and explicitly
     *       documented. */
    void setWritesEnabled(bool arg) {
#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        m_writesEnabled = arg;
#else // DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        m_writesEnabled.store(arg, std::memory_order_relaxed);
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    }

    /*! @brief Returns whether write operations through this backend are enabled.
     *  @return `true` if write requests are forwarded to the underlying `QSettings` instance;
     *          `false` if they are ignored.
     * @note In multithread builds, the returned value represents the write-enable state observed
     *       at the time of the atomic read. */
    [[nodiscard]] bool writesEnabled() const {
#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        return m_writesEnabled;
#else // DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
        return m_writesEnabled.load(std::memory_order_relaxed);
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    }

    using AbstractSettingsBackend::value;
    using AbstractSettingsBackend::setValue;
    using AbstractSettingsBackend::contains;

protected:
    bool _containsImpl(const QString& key) const override final {
        return QSettings::contains(key);
    }

    /*! @brief Writes a value to the underlying `QSettings` instance if writes are enabled.
     *  @param key Persistent settings key.
     *  @param value Value to store.
     *  @details If writes are disabled, the request is silently ignored without modifying
     *           the underlying `QSettings` instance. */
    void _setValueImpl(const QString& key, const QVariant& value) override final {
        if (!writesEnabled())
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
    bool m_writesEnabled;
#else // DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    std::atomic<bool> m_writesEnabled;
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_APPSETTINGS_H
