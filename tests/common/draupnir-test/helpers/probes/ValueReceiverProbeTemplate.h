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

#ifndef VALUERECEIVERPROBETEMPLATE_H
#define VALUERECEIVERPROBETEMPLATE_H

#include "draupnir-test/helpers/probes/ValueReceiverProbeBase.h"

#include <QMutex>
#include <QMutexLocker>

/*! @class ValueReceiverProbeTemplate draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h
 *  @ingroup TestHelpers
 *  @brief Thread-safe QObject-based test probe for receiving values and tracking invocations.
 *  @tparam Value Type of value received and stored by the probe.
 *
 *  @details ValueReceiverProbeTemplate is intended for tests which need a lightweight QObject-based receiver for callbacks,
 *           slots, or signal-related mechanisms.
 *
 *           Each call to set() stores the provided value and increments the invocation counter inherited from its base class
 *           @ref ValueReceiverProbeBase. The most recently received value can later be inspected with @ref get().
 *
 *           Access to the stored value is synchronized, allowing @ref set() and @ref get() to be called concurrently from
 *           multiple threads. Synchronization is local to the probe and is intended only to keep the test helper itself free
 *           of data races; it does not provide synchronization for the object under test.
 *
 *           This class does not require `Q_OBJECT` and can be used together with `QObject::connect()` through a pointer-to-member
 *           function.
 *
 *  @note ValueReceiverProbeTemplate is a test utility and does not impose any thread-affinity guarantees on callbacks.
 *        The thread in which set() is invoked depends on the mechanism used by the test to deliver the callback or signal.
 *
 * @todo Feature: Allow colelcting multiple call results.
 * @todo Optional: Allow selecting thread-safety using macro definitions. */

template<class Value>
class ValueReceiverProbeTemplate : public ValueReceiverProbeBase
{
public:
    /*! @brief Creates an unconnected value receiver probe. */
    ValueReceiverProbeTemplate() = default;

    /*! @brief Creates a value receiver probe connected to the specified signal.
     *  @tparam Sender Type of the signal-emitting QObject.
     *  @tparam Func Signal member-function pointer type.
     *  @param sender Object emitting the signal.
     *  @param signal Signal to connect to the probe.
     *  @details The specified signal is connected to set(), allowing the probe to capture values emitted by the sender. */
    template<class Sender, class Func>
    ValueReceiverProbeTemplate(const Sender* sender, Func signal) {
        QObject::connect(sender, signal, this, &ValueReceiverProbeTemplate<Value>::set);
    }

    /*! @brief Resets state of this ValueReceiverTemplate. */
    void reset() { resetCallCount(); m_value = Value{}; }

    /*! @brief Stores a received value and increments the invocation counter.
     *  @param value Value to store.
     *  @details Access to the stored value is synchronized and may safely occur concurrently with @ref get(). */
    void set(Value value)    { incCallCount(); QMutexLocker locker{&m_mutex}; m_value = std::move(value); }

    /*! @brief Returns the most recently received value.
     *  @return Copy of the currently stored value.
     *  @details Access to the stored value is synchronized and may safely occur concurrently with @ref set(). */
    [[deprecated]] Value get()              { QMutexLocker locker{&m_mutex}; return m_value; }

    /*! @brief Returns the most recently received value.
     *  @return Copy of the currently stored value.
     *  @details Access to the stored value is synchronized and may safely occur concurrently with @ref set(). */
    [[nodiscard]] Value lastValue() { QMutexLocker{&m_mutex}; return m_value; }

private:
    mutable QMutex m_mutex;  /*!< @brief Protects concurrent access to the stored value. */
    Value m_value{};         /*!< @brief Most recently received value. */
};

/*! @class ValueReceiverProbeTemplate<void> draupnir-test/helpers/probes/ValueReceiverProbeTemplate.h
 *  @ingroup TestHelpers
 *  @brief Specialization of ValueReceiverProbeTemplate for callbacks which do not receive a value.
 *
 *  @details This specialization stores no value and only tracks how many times `call()` has been invoked.
 *
 *           It is intended for testing parameterless callbacks, slots, and signals where only invocation count matters.
 *           Thread-safety of the invocation counter is provided by ValueReceiverProbeBase. */

template<>
class ValueReceiverProbeTemplate<void> : public ValueReceiverProbeBase
{
public:
    /*! @brief Creates an unconnected value receiver probe. */
    ValueReceiverProbeTemplate() = default;

    /*! @brief Creates a value receiver probe connected to the specified signal.
     *  @tparam Sender Type of the signal-emitting QObject.
     *  @tparam Func Signal member-function pointer type.
     *  @param sender Object emitting the signal.
     *  @param signal Signal to connect to the probe.
     *  @details The specified signal is connected to call(), allowing the probe to count signal emissions. */
    template<class Sender, class Func>
    ValueReceiverProbeTemplate(const Sender* sender, Func signal) {
        QObject::connect(sender, signal, this, &ValueReceiverProbeTemplate<void>::call);
    }

    /*! @brief Resets state of this ValueReceiverTemplate. */
    void reset() { resetCallCount(); }

    /*! @brief Records a single invocation.
     *  @details Increments the invocation counter inherited from ValueReceiverProbeBase. */
    void call() { incCallCount(); }
};

#endif // VALUERECEIVERPROBETEMPLATE_H
