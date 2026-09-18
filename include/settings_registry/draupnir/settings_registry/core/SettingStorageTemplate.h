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

#ifndef SETTINGSTORAGETEMPLATE_H
#define SETTINGSTORAGETEMPLATE_H

#include <QObject>

#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    #include <QReadWriteLock>
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

#include "draupnir/settings_registry/concepts/SettingTraitConcept.h"

namespace Draupnir::Settings
{

/*! @class SettingStorageTemplateBase draupnir/settings_registry/core/SettingStorageTemplate.h
 *  @ingroup SettingsRegistry
 *  @brief Non-template QObject base for setting storage instances.
 *
 *  @details Provides the common Qt signal interface used by all @ref SettingStorageTemplate instantiations. */

class SettingStorageTemplateBase : public QObject
{
    Q_OBJECT
public:
    /*! @brief Constructs the storage base object.
     *  @param parent Optional QObject parent. */
    explicit SettingStorageTemplateBase(QObject* parent = nullptr) :
        QObject{parent}
    {}

signals:
    /*! @brief Emitted after the stored value has changed.
     *  @details The signal is emitted only when the newly assigned value differs from the currently stored value.
     * @note In multithread mode the internal write lock is released before this signal is emitted. */
    void valueChanged();
};

/*! @class SettingStorageTemplate draupnir/settings_registry/core/SettingStorageTemplate.h
 *  @ingroup SettingsRegistry
 *  @brief In-memory storage for a single setting trait.
 *  @tparam SettingTrait Trait describing the stored setting.
 *
 *  @details SettingStorageTemplate stores the current in-memory value of a setting described by `SettingTrait` and provides basic
 *           read/write access to it.
 *
 *           Persistence is intentionally outside the responsibility of this class. Loading, serialization, and backend interaction
 *           are handled by higher-level `SettingsRegistry` components (@ref Draupnir::Settings::SettingsBundleTemplate and @ref
 *           Draupnir::Settings::SettingsRegistryTemplate).
 *
 *           `SettingTrait` must satisfy @ref SettingTraitConcept and provide:
 *           - `using Value` — C++ type of the setting value;
 *           - `static Value defaultValue()` — initial value of the setting.
 *
 *           When `DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD` is defined, the storage performs no synchronization and @ref get() returns
 *           the stored value by const reference.
 *
 *           Otherwise access to the stored value is protected by a `QReadWriteLock`. In this mode @ref get() returns a copy so that
 *           no reference to the protected state escapes after the read lock has been released.
 *
 * @note Thread-safe mode protects only access to the stored value itself. Signal delivery and code executed by connected receivers
 *       follow normal Qt connection and threading semantics.
 * @todo Feature: Allow conditional disabling of the settings updates. */

template<SettingTraitConcept SettingTrait>
class SettingStorageTemplate : public SettingStorageTemplateBase
{
public:
    using Trait = SettingTrait;
    using Value = typename SettingTrait::Value;

    /*! @brief Constructs the setting with its default value. */
    explicit SettingStorageTemplate(QObject* parent = nullptr) :
        SettingStorageTemplateBase{parent},
        value{SettingTrait::defaultValue()}
    {}

#ifdef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    /*! @brief Returns the currently stored value.
     *  @return Const reference to the current setting value.
     *  @details No synchronization is performed in singlethread mode.
     * @warning The returned reference refers directly to the internal storage and must not outlive the @ref SettingStorageTemplate
     *          object. Subsequent calls to @ref set() may change the value observed through the reference. */
    [[nodiscard]] const Value& get() const {
        return value;
    }
#else // DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    /*! @brief Returns the currently stored value.
     *  @return Copy of the current setting value.
     *  @details Access is protected by a read lock. The value is copied while the lock is held and returned after leaving the
     *           protected storage. */
    [[nodiscard]] Value get() const {
        QReadLocker locker{&m_readWriteLock};
        return value;
    }
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

    /*! @brief Assigns a new value to the setting.
     *  @param value New setting value.
     *  @details If `value` equals the currently stored value, the operation has no effect. Signal from the base class @ref
     *           Draupnir::Settings::valueChanged is emitted only when the stored value actually changes.
     *
     *           In multithread mode comparison and assignment are performed while holding the write lock. The lock is released
     *           before @ref Draupnir::Settings::valueChanged is emitted so that connected code may safely re-enter the storage.
     * @todo Feature: Prevent callbacks when that object. which changes settings is receiver (?) */
    void set(const Value& value) {
        {
#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
            QWriteLocker locker{&m_readWriteLock};
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
            if (value == this->value)
                return;

            this->value = value;
        }

        emit valueChanged();
    }

private:
#ifndef DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
    /*! @brief Protects access to the stored value. Available when no macro `DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD` defined. */
    mutable QReadWriteLock m_readWriteLock;
#endif // !DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

    /*! @brief Current in-memory setting value.
     * @note Initialized from SettingTrait::defaultValue(). */
    Value value;
};

} // namespace Draupnir::Settings

#endif // SETTINGSTORAGETEMPLATE_H
