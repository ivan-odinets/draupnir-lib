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

#ifndef CONCURRENCYTESTHELPERS_H
#define CONCURRENCYTESTHELPERS_H

#include <QtConcurrent>

/*! @class ConcurrencyTestHelpers draupnir-test/helpers/ConcurrencyTestHelpers.h
 *  @ingroup TestHelpers
 *  @brief Provides helper functions for concurrent and multithreaded tests.
 *
 *  @details Contains utilities for repeatedly invoking test callables from multiple worker threads, primarily for stress-testing
 *           thread-safety and synchronization behavior. */

class ConcurrencyTestHelpers
{
public:
    ConcurrencyTestHelpers() = delete;

    template<std::invocable F>
    static QList<QFuture<void>> startSpamCalls(const unsigned int threadCount, const unsigned int callCount, const F& callable) {
        QList<QFuture<void>> result;
        result.reserve(threadCount);

        // Start threads
        for (unsigned int i = 0; i < threadCount; i++) {
            auto future = QtConcurrent::run([callable,callCount](){
                for (unsigned int j = 0; j < callCount; j++)
                    std::invoke(callable);
            });
            result.append(std::move(future));
        }

        return result;
    }

    template<class FuturesList>
    static void waitForFinishedWithEventLoop(FuturesList& futureList) {
        bool allFinished = false;

        while (!allFinished) {
            QCoreApplication::processEvents();
            allFinished = true;
            for (const auto& future : futureList) {
                if (!future.isFinished()) {
                    allFinished = false;
                    break;
                }
            }

            if (!allFinished)
                QThread::msleep(1);
        }

        for (auto& future : futureList)
            future.waitForFinished();
        QCoreApplication::processEvents();
    }

    /*! @brief Executes a callable concurrently from multiple worker threads.
     *  @param threadCount Number of worker threads to start.
     *  @param callCount Number of callable invocations performed by each thread.
     *  @param callable Callable object invoked by every worker thread.
     *  @details The function blocks until all worker threads have finished. */
    template<std::invocable F>
    static void performSpamCalls(const unsigned int threadCount, const unsigned int callCount, const F& callable) {
        QList<QFuture<void>> futureList = startSpamCalls(threadCount, callCount, callable);

        // Wait for threads to be finished
        for (auto& future : futureList)
            future.waitForFinished();
    }

    /*! @brief Executes a callable concurrently while processing Qt events in the calling thread.
     *  @param threadCount Number of worker tasks to schedule.
     *  @param callCount Number of callable invocations performed by each task.
     *  @param callable Callable object copied into and invoked by each worker task.
     *  @details Blocks until all scheduled tasks have finished while periodically processing Qt events in the calling thread.
     *
     *           The number of simultaneously executing tasks depends on the available capacity of the Qt thread pool.
     *
     *  @note Requires a QCoreApplication instance and an event dispatcher in the calling thread for event processing.
     *  @warning Processing events may result in reentrant execution of code in the calling thread. */
    template<std::invocable F>
    static void performSpamCallsWithEventProcessing(const unsigned int threadCount, const unsigned int callCount, const F& callable) {
        QList<QFuture<void>> futureList = startSpamCalls(threadCount, callCount, callable);
        waitForFinishedWithEventLoop(futureList);
    }
};

#endif // CONCURRENCYTESTHELPERS_H
