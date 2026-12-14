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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_SETTINGTRAITSERIALIZERTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_SETTINGTRAITSERIALIZERTEMPLATE_H

#include <expected>
#include <math.h>

#include <QDebug>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/qt_settings_registry/concepts/SettingsBackendConcepts.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"

namespace Draupnir::Settings
{

/*! @class SettingTraitSerializerTemplate draupnir/qt_settings_registry/serialization/SettingTraitSerializerTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Provides backend persistence for a specific setting trait.
 *  @tparam Trait Setting trait satisfying @ref SettingTraitConcept.
 *
 *  @details The primary template intentionally has no usable implementation and requires specialization for setting traits
 *           whose persistence layout is not supported by a provided specialization.
 *
 *           A default specialization is provided for setting traits satisfying
 *           @ref SingleKeySettingTraitConcept. Such traits are represented by a single persistent backend key exposed through
 *           `settingKeyView()`.
 *
 *           The primitive specialization:
 *           - initializes missing backend entries with the trait's default value;
 *           - reads existing backend values and deserializes them through @ref ValueSerializerTemplate;
 *           - rounds floating-point values or their individual components to the declared number of significant digits,
 *             if applicable;
 *           - validates the resulting value against the declared minimum and maximum value limits, if present;
 *           - falls back to `defaultValue()` when the backend entry cannot be deserialized, cannot be rounded,
 *             or violates declared value limits;
 *           - writes values serialized through @ref ValueSerializerTemplate under the trait's persistent key, using the
 *             declared number of significant digits, if applicable.
 *
 *           During loading, rounding is performed before value limit validation. Diagnostic warnings are emitted when
 *           deserialization, rounding, or value limit validation fails, as well as when a stored value is detected to
 *           have changed during rounding.
 *
 *           Missing backend entries are initialized during loading. Existing backend entries are not modified by loading,
 *           even when their values require rounding or are rejected in favor of the trait's default value.
 *
 *           Complex or otherwise custom persistence layouts may be supported by providing an appropriate specialization of
 *           SettingTraitSerializerTemplate.
 *
 * @see @ref setting_trait_serializer_customization
 * @todo Cleanup: Move Rounder class into seperate file / module. */

template<SettingTraitConcept Trait>
class SettingTraitSerializerTemplate
{
    static_assert(!std::is_same_v<Trait, Trait>,
        "SettingTraitSerializerTemplate must be specialized for any Trait which is not "
        "Draupnir::Settings::SingleKeySettingTraitConcept");
};

template<SingleKeySettingTraitConcept Trait>
class SettingTraitSerializerTemplate<Trait>
{
private:
    static const QString& _settingKeyString() {
        static const QString settingKeyString = QString::fromUtf8(
            Trait::settingKeyView().data(), Trait::settingKeyView().size());
        return settingKeyString;
    }

    template<class Value>
    class Rounder
    {
    private:
        template<int digits, std::floating_point Float>
        [[nodiscard]] static std::optional<Float> roundToSignificantDigits(Float value) {
            static_assert(digits > 0);
            if (value == 0 || !std::isfinite(value) || digits >= std::numeric_limits<Float>::max_digits10)
                return value;

            const int exponent = static_cast<int>(std::floor(std::log10(std::abs(value))));
            const int shift = digits - 1 - exponent;
            const Float scale = std::pow(Float{10}, static_cast<Float>(std::abs(shift)));

            if (!std::isfinite(scale))
                return std::nullopt;

            const Float rounded = shift >= 0 ?
                std::round(value * scale) / scale :
                std::round(value / scale) * scale;

            if (!std::isfinite(rounded) || rounded == 0)
                return std::nullopt;
            return rounded;
        }

    public:
        template<int digits>
        [[nodiscard]] static std::optional<Value> roundValue(const Value& value)
            requires std::floating_point<Value>
        {
            return roundToSignificantDigits<digits>(value);
        }

        template<int digits>
        [[nodiscard]] static std::optional<Value> roundValue(const Value& value)
            requires (std::is_same_v<Value, QSizeF>)
        {
            const auto maybeRoundedHeight = roundToSignificantDigits<digits>(value.height());
            if (!maybeRoundedHeight.has_value())
                return std::nullopt;

            const auto maybeRoundedWidth = roundToSignificantDigits<digits>(value.width());
            if (!maybeRoundedWidth.has_value())
                return std::nullopt;

            return Value(maybeRoundedWidth.value(), maybeRoundedHeight.value());
        }

        template<int digits>
        [[nodiscard]] static std::optional<Value> roundValue(const Value& value)
            requires (std::is_same_v<Value, QPointF>)
        {
            const auto maybeRoundedX = roundToSignificantDigits<digits>(value.x());
            if (!maybeRoundedX.has_value())
                return std::nullopt;

            const auto maybeRoundedY = roundToSignificantDigits<digits>(value.y());
            if (!maybeRoundedY.has_value())
                return std::nullopt;

            return Value(maybeRoundedX.value(), maybeRoundedY.value());
        }
    };

    [[nodiscard]] static QString _valueToString(const typename Trait::Value& value) {
        if constexpr (SettingTrait::HasSignificantDigits<Trait>)
            return ValueSerializerTemplate<typename Trait::Value>::toVariant(value, QLocale::FloatingPointShortest).toString();
        else
            return ValueSerializerTemplate<typename Trait::Value>::toVariant(value).toString();
    }

public:
    /*! @brief Value type associated with the setting trait. */
    using Value = typename Trait::Value;

    /*! @brief Loads the setting value from the backend, initializing the persistent entry if necessary.
     *  @tparam Backend Settings backend type satisfying @ref SettingsBackendConcept.
     *  @param settings Pointer to the backend (must not be nullptr).
     *  @return The deserialized and, if applicable, rounded setting value on success, otherwise the trait's default value.
     *  @details If the persistent backend entry does not exist, the trait's default value is written to the backend
     *           through @ref save() and returned to the caller.
     *
     *           Otherwise, the stored value is retrieved using the persistent key declared by the setting trait and
     *           deserialized through @ref ValueSerializerTemplate.
     *
     *           If the setting trait declares a number of floating-point significant digits, the deserialized value is
     *           rounded accordingly. For supported compound value types, each floating-point component is rounded independently.
     *           Failure to round any component causes the entire value to be rejected.
     *
     *           The resulting value is then validated against the declared minimum and maximum value limits, if present.
     *           Both limits are inclusive. Validation is performed after rounding.
     *
     *           The trait's default value is returned if:
     *           - the persistent backend entry does not exist;
     *           - deserialization fails;
     *           - rounding fails due to floating-point range limitations;
     *           - the resulting value violates a declared value limit.
     *
     *           Diagnostic warnings are emitted when deserialization, rounding, or value limit validation fails, as well as
     *           when a stored value is detected to have changed during rounding. A missing backend entry does not produce
     *           a warning.
     *
     *           Existing backend entries are not modified by this method. Neither rounding nor falling back to the default
     *           value causes an existing entry to be overwritten.
     *
     *           The default value is returned as declared by the setting trait, without additional rounding or runtime
     *           validation by this method. When initializing a missing backend entry, the default value is persisted
     *           according to the serialization and validation rules of set().
     *
     * @note Initialization of missing backend entries is subject to the backend's write behavior, including configuration
     *       preservation policies, if supported.
     * @note Checking for the presence of a backend entry and initializing it are separate operations and are not performed
     *       atomically. Concurrent modifications of the corresponding backend entry must be prevented by the caller.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<Draupnir::Settings::SettingsBackendConcept Backend>
    [[nodiscard]] inline static Value load(Backend* settings) {
        Q_ASSERT_X(settings, Q_FUNC_INFO, "Provided settings pointer is nullptr.");

        if (!settings->contains(_settingKeyString())) {
            save<Backend>(settings, Trait::defaultValue());
            return Trait::defaultValue();
        }

        const auto maybeValue = ValueSerializerTemplate<Value>::fromVariant(settings->value(_settingKeyString()));
        static_assert(std::is_same_v<std::remove_cvref_t<decltype(maybeValue)>, std::expected<Value, QString>>);
        if (!maybeValue.has_value()) {
            qWarning().noquote()
                << QObject::tr("Failed to parse stored value for setting '%1'. The default (%2) will be used. Reason: %3")
                .arg(_settingKeyString(), _valueToString(Trait::defaultValue()), maybeValue.error());
            return Trait::defaultValue();
        }
        Value value = maybeValue.value();

        if constexpr (SettingTrait::HasSignificantDigits<Trait>) {
            const auto maybeRounded = Rounder<typename Trait::Value>::template roundValue<Trait::significantDigits()>(value);
            // If we have overflown - lets show a warning
            if (maybeRounded.has_value()) {
                if (value != maybeRounded.value()) {
                    const QString typeName = QString::fromLatin1(QMetaType::fromType<Value>().name());
                    const QString valueString = _valueToString(value);
                    const QString digitsString = QString::number(Trait::significantDigits());
                    const QString newValue = _valueToString(maybeRounded.value());
                    qWarning().noquote()
                        << QObject::tr("Rounded stored value for setting '%1' of type '%2' (%3) to %4 significant digits (%5).")
                        .arg(_settingKeyString(), typeName, valueString, digitsString, newValue);
                }
                value = maybeRounded.value();
            } else {
                const QString typeName = QString::fromLatin1(QMetaType::fromType<Value>().name());
                const QString valueString = _valueToString(value);
                const QString defaultValue = _valueToString(Trait::defaultValue());
                const QString digitsString = QString::number(Trait::significantDigits());
                qWarning().noquote()
                    << QObject::tr("Failed to round stored value for setting '%1' of type '%2' (%3) to %4 significant digits "
                                   "due to floating-point range limitations. The default value (%5) will be used.")
                    .arg(_settingKeyString(), typeName, valueString, digitsString, defaultValue);
                return Trait::defaultValue();
            }
        }

        static constexpr bool hasMinimumValueMethod = Draupnir::Settings::SettingTrait::HasMinimumValue<Trait>;
        static constexpr bool HasMaximumValueMethod = Draupnir::Settings::SettingTrait::HasMaximumValue<Trait>;

        if constexpr (hasMinimumValueMethod || HasMaximumValueMethod) {
            static_assert(Draupnir::Settings::SettingTrait::Private::validateSettingTrait<Trait, true>());

            if constexpr (hasMinimumValueMethod) {
                if (value < Trait::minimumValue()) {
                    const QString minimumValueString = _valueToString(Trait::minimumValue());
                    const QString defaultValueString = _valueToString(Trait::defaultValue());
                    const QString valueString = _valueToString(value);
                    qWarning().noquote()
                        << QObject::tr("Value stored for setting '%1' (%2) is below minimum allowed value (%3). The default value "
                                       "(%4) will be used."
                        ).arg(_settingKeyString(), valueString, minimumValueString, defaultValueString);
                    return Trait::defaultValue();
                }
            }

            if constexpr (HasMaximumValueMethod) {
                if (Trait::maximumValue() < value) {
                    const QString maximumValueString = _valueToString(Trait::maximumValue());
                    const QString defaultValueString = _valueToString(Trait::defaultValue());
                    const QString valueString = _valueToString(value);
                    qWarning().noquote()
                        << QObject::tr("Value stored for setting '%1' (%2) is above maximum allowed value (%3). The default value "
                                       "(%4) will be used."
                        ).arg(_settingKeyString(), valueString, maximumValueString, defaultValueString);
                    return Trait::defaultValue();
                }
            }
        }

        return value;
    }

    /*! @brief Serializes and stores the setting value into the backend.
     *  @tparam Backend Settings backend type satisfying @ref SettingsBackendConcept.
     *  @param settings Pointer to the backend (must not be `nullptr`).
     *  @param value Value to persist.
     *  @details The value is serialized through @ref ValueSerializerTemplate and stored under the persistent key declared
     *           by the setting trait.
     *
     *           If the setting trait declares a number of floating-point significant digits, this number is passed to the
     *           value serializer as the serialization precision. Otherwise, the default serialization behavior is used.
     *
     *           If the setting trait declares minimum or maximum value limits, the supplied value is checked against these
     *           limits using assertions before serialization.
     *
     * @note Value limit assertions are evaluated against the supplied value before serialization. The serialized value
     *       is not additionally validated after precision-dependent formatting.
     * @warning Value limit validation is assertion-based and is not performed when Qt assertions are disabled.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<Draupnir::Settings::SettingsBackendConcept Backend>
    inline static void save(Backend* settings, const Value& value) {
        Q_ASSERT_X(settings, Q_FUNC_INFO, "Provided settings pointer is nullptr.");

        if constexpr (SettingTrait::HasMinimumValue<Trait>)
            Q_ASSERT(!(value < Trait::minimumValue()));
        if constexpr (SettingTrait::HasMaximumValue<Trait>)
            Q_ASSERT(!(Trait::maximumValue() < value));

        if constexpr (SettingTrait::HasSignificantDigits<Trait>)
            settings->setValue(_settingKeyString(), ValueSerializerTemplate<typename Trait::Value>::toVariant(value, Trait::significantDigits()));
        else
            settings->setValue(_settingKeyString(), ValueSerializerTemplate<typename Trait::Value>::toVariant(value));
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_SETTINGTRAITSERIALIZERTEMPLATE_H
