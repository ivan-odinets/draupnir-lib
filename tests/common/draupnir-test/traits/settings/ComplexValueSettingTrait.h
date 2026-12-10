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

#ifndef COMPLEXVALUESETTINGTRAIT_H
#define COMPLEXVALUESETTINGTRAIT_H

#include <expected>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

/*! @class ComplexValue draupnir-test/traits/settings/ComplexValueSettingTrait.h
 *  @ingroup TestHelpers
 *  @brief Some complex value to store in a custom way. */

struct ComplexValue
{
    int firstInteger;
    int secondInteger;

    bool operator==(const ComplexValue& other) const = default;
    auto operator<=>(const ComplexValue& other) const = default;
};

/*! @class ComplexValueSettingTrait draupnir-test/traits/settings/ComplexValueSettingTrait.h
 *  @ingroup TestHelpers
 *  @brief Setting trait for tests, which should be serialized in the non-standart manner. */

class ComplexValueSettingTrait
{
public:
    using Value = ComplexValue;
    static constexpr std::string_view settingKeyView() { return "RandomComplexThing"; }
    static ComplexValue defaultValue() { return ComplexValue{0,0}; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<ComplexValueSettingTrait>);

#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"

namespace Draupnir::Settings
{

template<>
class ValueSerializerTemplate<ComplexValue>
{
public:
    static QVariant toVariant(const ComplexValue& value) {
        return QVariant{QString{"%1,%2"}.arg(value.firstInteger).arg(value.secondInteger)};
    }

    static std::expected<ComplexValue, QString> fromVariant(const QVariant& value) {
        if (!value.canConvert<QString>())
            return std::unexpected<QString>("");

        const QStringList stringParts = value.toString().split(',');
        if (stringParts.count() != 2)
            return std::unexpected<QString>("");

        bool ok = false;

        const int firstNumber = stringParts.at(0).toInt(&ok);
        if (!ok)
            return std::unexpected<QString>("");

        const int secondNumber = stringParts.at(1).toInt(&ok);
        if (!ok)
            return std::unexpected<QString>("");

        return std::expected<ComplexValue, QString>{ComplexValue{firstNumber, secondNumber}};
    }
};

}; // namespace Draupnir::Settings

#endif // COMPLEXVALUESETTINGTRAIT_H
