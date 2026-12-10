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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSTORAGETEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSTORAGETEMPLATE_H

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
    #include <QObject>
#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    #include <QReadWriteLock>
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

#include "draupnir/qt_settings_registry/concepts/SettingsBackendConcepts.h"
#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/qt_settings_registry/serialization/SettingTraitSerializerTemplate.h"

namespace Draupnir::Settings
{

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES

/*! @class SettingStorageTemplateBase draupnir/qt_settings_registry/core/SettingStorageTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Non-template QObject base providing the common notification interface for setting storage instances.
 *
 *  @details This base class exists when setting-update notifications are enabled and provides the common Qt signal interface
 *           shared by all @ref SettingStorageTemplate instantiations. */

class SettingStorageTemplateBase : public QObject
{
    Q_OBJECT
public:
    /*! @brief Constructs the setting storage base object.
     *  @param parent Optional QObject parent. */
    explicit SettingStorageTemplateBase(QObject* parent = nullptr) :
        QObject{parent}
    {}

signals:
    /*! @brief Emitted after an effective value change completes successfully.
     *  @details The signal is emitted only when the newly assigned value differs from the previously stored value.
     *
     *           When the value is updated through @ref SettingStorageTemplate::setAndWriteTo(), the signal is emitted
     *           after the corresponding serializer invocation has completed.
     *
     *           In multithread mode the internal write lock is released before the signal is emitted. Connected code may
     *           therefore safely re-enter the storage to query or update its current value.
     * @note When several threads update the same storage concurrently, this signal reports that a change occurred rather than
     *       representing a snapshot of the value associated with a particular write operation.
     * @note The order in which signals are emitted or delivered is not guaranteed to match the order of value updates,
     *       particularly when concurrent or reentrant updates occur. */
    void valueChanged();
};

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES

/*! @class SettingStorageTemplate draupnir/qt_settings_registry/core/SettingStorageTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief In-memory storage for the current value of a single setting trait.
 *  @tparam SettingTrait Trait describing the stored setting.
 *
 *  @details @ref SettingStorageTemplate stores the current in-memory value of a setting described by `SettingTrait` and
 *           provides read and write access to that value.
 *
 *           The class supports two value update operations:
 *           - @ref set() updates the in-memory value without accessing a settings backend;
 *           - @ref setAndWriteTo() updates the in-memory value and writes it to the specified settings backend through
 *             the corresponding @ref SettingTraitSerializerTemplate specialization.
 *
 *           The storage does not own a settings backend and does not implement serialization itself.
 *
 *           `SettingTrait` must satisfy @ref SettingTraitConcept and provide:
 *           - `using Value` — the C++ type of the stored setting value;
 *           - `static Value defaultValue()` — the initial value used when constructing the storage.
 *
 *           When `DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD` is defined, no synchronization is performed and @ref get()
 *           returns the stored value by const reference.
 *
 *           Otherwise access to the stored value is protected by `QReadWriteLock`. In this mode @ref get() returns a copy
 *           created while the read lock is held so that no reference to protected internal state escapes after the lock has
 *           been released.
 *
 *           In multithread mode @ref setAndWriteTo() performs both the in-memory value update and the corresponding backend
 *           write operation while holding the same write lock. This prevents concurrent updates of the same storage
 *           from performing backend writes in an order inconsistent with the in-memory value updates.
 *
 *           When `DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES` is not defined,
 *           @ref SettingStorageTemplateBase::valueChanged is emitted after an effective value change completes successfully.
 *
 * @note Thread synchronization is performed independently for each storage instance. Concurrent operations involving
 *       different storage instances may access the same settings backend simultaneously. The backend must therefore
 *       provide its own synchronization when used in multithread mode.
 * @note Signal delivery and code executed by connected receivers follow normal Qt connection and threading semantics.
 * @warning Synchronized value updates do not provide transactional guarantees or guarantee successful persistence of
 *          setting values. */

template<SettingTraitConcept SettingTrait>
class SettingStorageTemplate
#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
    : public SettingStorageTemplateBase
#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
{
public:
    /*! @typedef Trait
     *  @brief Setting trait represented by this storage. */
    using Trait = SettingTrait;

    /*! @typedef Value
     *  @brief Value type stored by this storage. */
    using Value = typename SettingTrait::Value;

    /*! @brief Constructs the storage and initializes it with `SettingTrait::defaultValue()`.
     *  @param parent Optional QObject parent when setting-update notifications are enabled. */
#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
    explicit SettingStorageTemplate(QObject* parent = nullptr) :
        SettingStorageTemplateBase{parent},
#else
    SettingStorageTemplate() :
#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
        value{SettingTrait::defaultValue()}
    {}

#ifdef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    /*! @brief Returns the currently stored value.
     *  @return Const reference to the current setting value.
     *  @details No synchronization is performed in singlethread mode.
     * @warning The returned reference refers directly to internal storage and must not outlive the
     *          @ref SettingStorageTemplate object. Subsequent calls to @ref set() may modify the value observed through the
     *          reference. */
    [[nodiscard]] const Value& get() const {
        return value;
    }
#else // DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    /*! @brief Returns the currently stored value.
     *  @return Copy of the current setting value.
     *
     *  @details Access is protected by a read lock. The value is copied while the lock is held and returned after access to
     *           the protected internal state has completed. */
    [[nodiscard]] Value get() const {
        QReadLocker locker{&m_readWriteLock};
        return value;
    }
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

    /*! @brief Assigns a new in-memory value to the setting without writing it to a settings backend.
     *  @param value New setting value.
     *  @details If `value` equals the currently stored value, the operation has no effect.
     *
     *           Otherwise the stored value is replaced. When setting-update notifications are enabled,
     *           @ref SettingStorageTemplateBase::valueChanged is emitted after the value has been updated.
     *
     *           In multithread mode comparison and assignment are performed while holding the write lock. The lock is released
     *           before @ref SettingStorageTemplateBase::valueChanged is emitted so that connected code may safely re-enter
     *           the storage.
     *
     * @note This method does not perform serialization or access a settings backend.
     *       Use @ref setAndWriteTo() when the value update must be accompanied by a corresponding backend write.
     * @todo Feature: Prevent callbacks when that object. which changes settings is receiver (?) */
    void set(const Value& value) {
        {
#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
            QWriteLocker locker{&m_readWriteLock};
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
            if (value == this->value)
                return;

            this->value = value;
        }
#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
        emit valueChanged();
#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
    }

    /*! @brief Assigns a new value to the setting and writes it to the specified settings backend.
     *  @tparam Backend Settings backend type satisfying @ref SettingsBackendConcept.
     *  @param value New setting value.
     *  @param backend Pointer to the settings backend to which the value is written.
     *  @details If `value` equals the currently stored value, the operation has no effect and the settings backend
     *           is not accessed.
     *
     *           Otherwise the stored value is replaced and the corresponding @ref SettingTraitSerializerTemplate specialization
     *           is invoked to write the value to `backend`.
     *
     *           In multithread mode value comparison, assignment, and serializer invocation are performed while holding
     *           the same write lock. This prevents other operations on the same storage from interleaving with the value
     *           update and its corresponding backend write.
     *
     *           When setting-update notifications are enabled, @ref SettingStorageTemplateBase::valueChanged is emitted
     *           after the value has been updated and the serializer invocation has completed. In multithread mode the write
     *           lock is released before the signal is emitted so that connected code may safely re-enter the storage.
     *
     * @pre `backend` must point to a valid settings backend object that remains alive throughout the operation.
     * @note The storage does not take ownership of `backend`.
     * @note Synchronization is limited to this storage instance. Concurrent access to the same backend through different
     *       storage instances must be supported by the backend itself.
     * @warning The serializer and the backend implementation must not directly or indirectly re-enter the settings registry,
     *          its bundles, or its setting storage instances during the backend write operation. Such reentrant access may
     *          result in deadlocks in multithread mode.
     * @warning This operation does not provide transactional guarantees. If serialization or a backend write fails after
     *          the in-memory value has been updated, the in-memory value and its backend representation may become
     *          inconsistent. No rollback is performed.
     * @warning Successful completion of this method does not guarantee that the value has been physically persisted.
     *          The actual persistence behavior depends on the serializer and the settings backend. */
    template<Draupnir::Settings::SettingsBackendConcept Backend>
    void setAndWriteTo(const Value& value, Backend* backend) {
        Q_ASSERT(backend);
        {
#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
            QWriteLocker locker{&m_readWriteLock};
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
            if (value == this->value)
                return;

            SettingTraitSerializerTemplate<Trait>::set(backend, value);
            this->value = value;
        }
#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
        emit valueChanged();
#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES
    }

private:
#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
    /*! @brief Read/write lock protecting access to the stored value and its synchronized update operations.
     *  @details Protects value reads, comparisons, and assignments. During @ref setAndWriteTo() the write lock also covers
     *           the corresponding serializer invocation and backend write operation.
     *
     *           The lock is released before setting-update notifications are emitted.
     *
     *           Present when `DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD` is not defined. */
    mutable QReadWriteLock m_readWriteLock;
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

    /*! @brief Current in-memory setting value.
     *  @details Initialized from `SettingTrait::defaultValue()` when the storage is constructed. */
    Value value;
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CORE_SETTINGSTORAGETEMPLATE_H
