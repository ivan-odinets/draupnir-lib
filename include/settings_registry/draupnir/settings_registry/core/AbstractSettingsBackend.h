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

#ifndef ABSTRACTSETTINGSBACKEND_H
#define ABSTRACTSETTINGSBACKEND_H

#include <QVariant>
#include <QString>

#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    #include <QMutex>
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

namespace Draupnir::Settings
{

/*! @class AbstractSettingsBackend draupnir/core/AbstractSettingsBackend.h
 *  @ingroup SettingsRegistry
 *  @brief Base interface for custom settings backends used by the Settings Registry.
 *
 *  @details AbstractSettingsBackend provides a common interface for custom persistent settings backends.
 *
 *           Derived classes implement the backend-specific operations through the protected implementation methods:
 *           - `_containsImpl();`
 *           - `_valueImpl();`
 *           - `_setValueImpl().`
 *
 *           The public methods form a non-virtual interface and forward requests to the corresponding implementation methods.
 *
 *           When thread safety is enabled, access to the backend implementation is serialized internally. Derived classes
 *           therefore do not need to provide additional synchronization for calls originating through this interface.
 *
 *           When `DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD` is defined, internal synchronization is omitted.
 *
 * @note Backend implementation methods are called while the backend synchronization lock is held in thread-safe builds.
 *       Implementations must not re-enter the public interface of the same backend, directly or indirectly.
 * @note Derived implementations should treat the protected implementation methods as leaf operations. They should perform only
 *       the operation requested by the interface and should not invoke callbacks or other code which may re-enter this backend.
 * @note This class is available only when DRAUPNIR_SETTINGS_USE_CUSTOM is defined. */

class AbstractSettingsBackend
{
public:
    /*! @brief Virtual trivial destructor. */
    virtual ~AbstractSettingsBackend() = default;

    /*! @brief Checks whether a value associated with the specified key exists.
     *  @param key Key whose presence should be checked.
     *  @return `true` if a value associated with `key` exists; otherwise `false`.
     * @note In thread-safe builds, access to the backend implementation is serialized internally.
     * @todo Question: Do we need this method? */
    bool contains(const QString& key) const;

    /*! @brief Returns the value associated with the specified key.
     *  @param key Key whose value should be retrieved.
     *  @param defaultValue Value returned when the backend does not contain `key`.
     *  @return Value associated with `key`, or `defaultValue` when no such value exists.
     * @note In thread-safe builds, access to the backend implementation is serialized internally. */
    QVariant value(const QString& key, const QVariant& defaultValue = QVariant{}) const;

    /*! @brief Stores a value under the specified key.
     *  @param key Key under which the value should be stored.
     *  @param value Value to store.
     * @note In thread-safe builds, access to the backend implementation is serialized internally. */
    void setValue(const QString& key, const QVariant& value);

protected:
///@name Backend implementation interface
///@{
    /*! @brief Implements checking whether a value exists for the specified key.
     *  @param key Key whose presence should be checked.
     *  @return `true` if a value associated with `key` exists; otherwise `false`.
     * @note Calls to this method are serialized by AbstractSettingsBackend in thread-safe builds. No additional
     *       synchronization is required solely to protect this backend from concurrent calls through its public
     *       interface.
     * @warning This method must not re-enter the public interface of this backend. */
    virtual bool _containsImpl(const QString& key) const = 0;

    /*! @brief Implements retrieval of a value associated with the specified key.
     *  @param key Key whose value should be retrieved.
     *  @param defaultValue Value to return when `key` does not exist.
     *  @return Value associated with `key`, or `defaultValue` when no such value exists.
     * @note Calls to this method are serialized by AbstractSettingsBackend in thread-safe builds. No additional
     *       synchronization is required solely to protect this backend from concurrent calls through its public
     *       interface.
     * @warning This method must not re-enter the public interface of this backend. */
    virtual QVariant _valueImpl(const QString& key, const QVariant& defaultValue) const = 0;

    /*! @brief Implements storing a value under the specified key.
     *  @param key Key under which the value should be stored.
     *  @param value Value to store.
     * @note Calls to this method are serialized by AbstractSettingsBackend in thread-safe builds. No additional
     *       synchronization is required solely to protect this backend from concurrent calls through its public
     *       interface.
     * @warning This method must not re-enter the public interface of this backend. */
    virtual void _setValueImpl(const QString& key, const QVariant& value) = 0;
///@}

private:
#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    /*! @brief Serializes access to the backend implementation in thread-safe builds. */
    mutable QMutex m_mutex;
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
};

}; // namespace Draupnir::Settings

#endif // ABSTRACTSETTINGSBACKEND_H
