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

#ifndef DRAUPNIR_TEST_HELPERS_QDEBUGHELPERS_H
#define DRAUPNIR_TEST_HELPERS_QDEBUGHELPERS_H

#include <expected>

#include <QDebug>

#if defined(QT_NETWORK_LIB)
    #include <QNetworkProxy>
#endif // QT_NETWORK_LIB

#include "draupnir/utils/flags/flags.h"

inline QDebug operator<<(QDebug debug, long double value)
{
    std::ostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::setprecision(std::numeric_limits<long double>::max_digits10)
           << value;

    QDebugStateSaver saver{debug};
    debug.noquote() << QString::fromStdString(stream.str());
    return debug;
}

/*! @brief Writes a textual representation of an std::expected object to a QDebug stream.
 *  @ingroup TestHelpers
 *  @tparam Value Type of the expected value.
 *  @tparam Error Type of the unexpected value.
 *  @param debug QDebug stream to write to.
 *  @param result Object to be written to the stream.
 *  @return The QDebug stream.
 *
 *  @details Writes either expected(value) or unexpected(error), depending on the state
 *           of the provided object.
 *
 *           Both Value and Error must support output to a QDebug stream.
 *           The original formatting settings of the stream are preserved. */

template<typename Value, typename Error>
QDebug operator<<(QDebug debug, const std::expected<Value, Error>& result)
{
    QDebugStateSaver saver{debug};
    debug.nospace();

    if (result.has_value())
        debug << "expected(" << result.value() << ')';
    else
        debug << "unexpected(" << result.error() << ')';

    return debug;
}

template<draupnir::utils::flags_based_concept Flags>
QDebug operator<<(QDebug debug, const Flags& flags)
{
    using Unsigned = std::make_unsigned_t<typename Flags::primitive_integer>;
    const auto bits = static_cast<Unsigned>(flags.value());

    QDebugStateSaver saver{debug};
    debug.nospace().noquote()
        << "flags(0b" << QString::number(static_cast<qulonglong>(bits), 2) << ')';
    return debug;
}

#endif // DRAUPNIR_TEST_HELPERS_QDEBUGHELPERS_H
