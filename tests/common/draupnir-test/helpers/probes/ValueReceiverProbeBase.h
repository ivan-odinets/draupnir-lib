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

#ifndef VALUERECEIVERPROBEBASE_H
#define VALUERECEIVERPROBEBASE_H

#include <QObject>

/*! @class ValueReceiverProbeBase draupnir-test/helpers/probes/ValueReceiverProbeBase.h
 *  @ingroup TestHelpers
 *  @brief Thread-safe base class for test probes which track method invocations.
 *
 *  @details ValueReceiverProbeBase provides a lightweight invocation counter for test probes. Derived classes can call @ref
 *           incCallCount() whenever an observed callback, handler, or receiver method is invoked, while tests can inspect
 *           or reset the accumulated count through the public API.
 *
 *           The invocation counter is stored atomically, allowing calls to @ref incCallCount(), @ref callCount(), and @ref
 *           resetCallCount() from multiple threads without introducing data races in the test helper itself.
 *
 *           This class derives from `QObject` so derived probes can be used as `QObject` contexts or receivers where required
 *           by Qt connection APIs.
 *
 * @note This class does not require `Q_OBJECT`.
 * @note Thread safety applies only to the invocation counter maintained by this base class. Any additional state introduced by
 *       derived probes must provide its own synchronization when accessed concurrently. */

class ValueReceiverProbeBase : public QObject
{
public:
    /*! @brief Resets the recorded invocation count to zero.
     *  @details The reset is performed atomically and may be called concurrently with @ref callCount() or @ref incCallCount(). */
    void resetCallCount()        { m_callCount.store(0, std::memory_order_relaxed); }

    /*! @brief Returns the current number of recorded invocations.
     *  @return Number of invocations recorded by the probe.
     *  @details The counter is read atomically. */
    unsigned int callCount()          { return m_callCount; }

protected:
    /*! @brief Records a single invocation.
     *  @details Atomically increments the invocation counter by one. */
    void incCallCount() { m_callCount.fetch_add(1); }

private:
    std::atomic<unsigned int> m_callCount = 0;  /*!< @brief Number of calls. */
};

#endif // VALUERECEIVERPROBEBASE_H
