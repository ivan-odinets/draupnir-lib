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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGTRAITCONCEPT_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGTRAITCONCEPT_H

#include <string_view>

#include <QString>

#include "draupnir/utils/concepts/operator_concepts.h"
#include "draupnir/utils/concepts/std_array_of_concept.h"
#include "draupnir/utils/meta/macro/concept_adapter.h"

namespace Draupnir::Settings
{

/*! @namespace SettingTrait
 *  @ingroup QtSettingsRegistry
 *  @brief Contains concepts and compile-time validation helpers describing individual elements of setting trait interfaces.
 * @todo User-friendliness: Improve validation messages and improve validations all over the QtSettingsRegistry.
 * @todo Tests: Add compile-time tests for SettingTrait validation. */

namespace SettingTrait
{

/*! @concept HasValueType draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to expose a nested `Value` type. */

template<class Candidate>
concept HasValueType = requires { typename Candidate::Value; };

/*! @concept DeclaresSettingKeyViewMethod draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether `Candidate` declares an accessible static `settingKeyView()` method.
 *
 *  @details This concept checks only whether the expression `Candidate::settingKeyView()` is valid. It does not validate
 *           the returned type or whether the method is usable in a constant expression. */

template<class Candidate>
concept DeclaresSettingKeyViewMethod = requires {
    { Candidate::settingKeyView() };
};

/*! @concept HasSettingKeyViewMethod draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to provide a valid compile-time `settingKeyView()` interface.
 *
 *  @details The method must:
 *           - be publicly accessible and static;
 *           - return exactly `std::string_view`;
 *           - be usable in a constant expression.
 *
 *           This interface is used by primitive setting traits represented by a single persistent backend key. */

template<class Candidate>
concept HasSettingKeyViewMethod =
    DeclaresSettingKeyViewMethod<Candidate> &&
    requires {
        { Candidate::settingKeyView() } -> std::same_as<std::string_view>;
        typename std::bool_constant<(Candidate::settingKeyView(), true)>;
    };

/*! @concept DeclaresSettingKeyViewsArrayMethod draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether `Candidate` declares an accessible static `settingKeyViewsArray()` method.
 *
 *  @details This concept checks only whether the expression `Candidate::settingKeyViewsArray()` is valid. It does not validate
 *           the returned type or whether the method is usable in a constant expression. */

template<class Candidate>
concept DeclaresSettingKeyViewsArrayMethod = requires {
    { Candidate::settingKeyViewsArray() };
};

/*! @concept HasSettingKeyViewsArrayMethod draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to provide a valid compile-time `settingKeyViewsArray()` interface.
 *
 *  @details The method must:
 *           - be publicly accessible and static;
 *           - return an instantiation of `std::array<std::string_view, N>` for some compile-time size `N`;
 *           - be usable in a constant expression.
 *
 *           This interface is used by complex setting traits represented by multiple persistent backend keys. */

template<class Candidate>
concept HasSettingKeyViewsArrayMethod =
    DeclaresSettingKeyViewsArrayMethod<Candidate> &&
    requires {
        { Candidate::settingKeyViewsArray() } -> draupnir::utils::std_array_of_concept<std::string_view>;
        typename std::bool_constant<(Candidate::settingKeyViewsArray(), true)>;
    };

/*! @concept HasDefaultValueMethod draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to provide a public static `defaultValue()` method returning exactly `Candidate::Value`. */

template<class Candidate>
concept HasDefaultValueMethod = requires {
    { Candidate::defaultValue() } -> std::same_as<typename Candidate::Value>;
};

/*! @concept HasConstexprDefaultValueMethod draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate::defaultValue()` to satisfy @ref HasDefaultValueMethod and be usable in a constant expression. */

template<class Candidate>
concept HasConstexprDefaultValueMethod =
    HasDefaultValueMethod<Candidate> &&
    requires {
        typename std::bool_constant<(Candidate::defaultValue(), true)>;
    };

/*! @concept DeclaresMinimalValueMethod draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether `Candidate` declares an accessible static `minimalValue()` method.
 *
 *  @details This concept checks only whether the expression `Candidate::minimalValue()` is valid. It does not validate
 *           the returned type, constant-expression usability, or semantic correctness of the declared minimum. */

template<class Candidate>
concept DeclaresMinimalValueMethod = requires {
    Candidate::minimalValue();
};

/*! @concept HasMinimalValue draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to provide a valid compile-time `minimalValue()` interface.
 *
 *  @details The method must:
 *           - be publicly accessible and static;
 *           - return exactly `Candidate::Value`;
 *           - be usable in a constant expression. */

template<class Candidate>
concept HasMinimalValue =
    DeclaresMinimalValueMethod<Candidate> &&
    requires {
        { Candidate::minimalValue() } -> std::same_as<typename Candidate::Value>;
        typename std::bool_constant<(Candidate::minimalValue(), true)>;
    };

/*! @concept DeclaresMaximalValueMethod draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether `Candidate` declares an accessible static `maximalValue()` method.
 *
 *  @details This concept checks only whether the expression `Candidate::maximalValue()` is valid. It does not validate
 *           the returned type, constant-expression usability, or semantic correctness of the declared maximum. */

template<class Candidate>
concept DeclaresMaximalValueMethod = requires {
    Candidate::maximalValue();
};

/*! @concept HasMaximalValue draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to provide a valid compile-time `maximalValue()` interface.
 *
 *  @details The method must:
 *           - be publicly accessible and static;
 *           - return exactly `Candidate::Value`;
 *           - be usable in a constant expression. */

template<class Candidate>
concept HasMaximalValue =
    DeclaresMaximalValueMethod<Candidate> &&
    requires {
        { Candidate::maximalValue() } -> std::same_as<typename Candidate::Value>;
        typename std::bool_constant<(Candidate::maximalValue(), true)>;
    };

/*! @concept HasSignificantDigits draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to provide a public static `significantDigits()` method returning a value convertible to `unsigned
 *         int` and usable in a constant expression. */

template<class Candidate>
concept HasSignificantDigits = requires {
    { Candidate::significantDigits() } -> std::convertible_to<unsigned int>;
    typename std::bool_constant<(Candidate::significantDigits(), true)>;
};

/*! @concept HasMenuDisplayName draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to provide a public static `menuDisplayName()` method returning exactly `QString`. */

template<class Candidate>
concept HasMenuDisplayName = requires {
    { Candidate::menuDisplayName() } -> std::same_as<QString>;
};

/*! @concept HasSettingDescription draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to provide a public static `settingDescription()` method returning exactly `QString`. */

template<class Candidate>
concept HasSettingDescription = requires {
    { Candidate::settingDescription() } -> std::same_as<QString>;
};

/*! @namespace Draupnir::Settings::SettingTrait::Private
 *  @ingroup QtSettingsRegistry
 *  @brief Contains internal consteval helpers used to validate the SettingTrait contract.
 *
 * @warning This namespace contains implementation details that may change from one commit to another. Use at your own risk. */

namespace Private
{

template<class Candidate, bool ShouldAssert>
[[nodiscard]] static consteval bool hasValidSettingKeysDeclaration()
{
    constexpr bool declaresSettingKeyView = DeclaresSettingKeyViewMethod<Candidate>;
    constexpr bool declaresSettingKeyViewsArray = DeclaresSettingKeyViewsArrayMethod<Candidate>;

    // We should have either SettingTrait::settingKeyView() or SettingTrait::settingKeyViewsArray(), but not both
    if constexpr (declaresSettingKeyView == declaresSettingKeyViewsArray) {
        if constexpr (ShouldAssert)
            static_assert(declaresSettingKeyView != declaresSettingKeyViewsArray,
                "SettingTrait must declare exactly one persistent-key interface: settingKeyView() or settingKeyViewsArray().");
        return false;
    }

    // If we have SettingTrait::settingKeyView()
    if constexpr (declaresSettingKeyView) {
        // SettingTrait::settingKeyView() should return std::string_view
        if constexpr (!HasSettingKeyViewMethod<Candidate>) {
            if constexpr (ShouldAssert)
                static_assert(HasSettingKeyViewMethod<Candidate>,
                    "SettingTrait::settingKeyView() must be constexpr and return std::string_view.");
            return false;
        }

        // SettingTrait::settingKeyView() should return non-empty std::string_view
        if constexpr (Candidate::settingKeyView().empty()) {
            if constexpr (ShouldAssert)
                static_assert(!Candidate::settingKeyView().empty(),
                    "SettingTrait::settingKeyView() must not return an empty key.");
            return false;
        }

        // Ok, we are fine.
        return true;
    }

    // If we have SettingTrait::settingKeyViewsArray()
    if constexpr (declaresSettingKeyViewsArray) {
        // SettingTrait::settingKeyViewsArray() should return std::array<std::string_view, N>
        if constexpr (!HasSettingKeyViewsArrayMethod<Candidate>) {
            if constexpr (ShouldAssert)
                static_assert(HasSettingKeyViewsArrayMethod<Candidate>,
                    "SettingTrait::settingKeyViewsArray() must be constexpr and return std::array<std::string_view, N>.");
            return false;
        }

        constexpr auto keys = Candidate::settingKeyViewsArray();
        // SettingTrait::settingKeyViewsArray() should return non-empty std::array<std::string_view, N>
        if constexpr (keys.empty()) {
            if constexpr (ShouldAssert)
                static_assert(!keys.empty(),
                    "SettingTrait::settingKeyViewsArray() must contain at least one key.");
            return false;
        }

        // SettingTrait::settingKeyViewsArray() should return std::array<std::string_view, N> w/o empty keys
        constexpr bool allKeysAreNonEmpty = std::ranges::all_of(keys,
            [](std::string_view key) { return !key.empty(); }
        );
        if constexpr (!allKeysAreNonEmpty) {
            if constexpr (ShouldAssert)
                static_assert(allKeysAreNonEmpty,
                    "SettingTrait::settingKeyViewsArray() must not contain empty keys.");
            return false;
        }

        // SettingTrait::settingKeyViewsArray() should return std::array<std::string_view, N> w/o duplicates
        constexpr bool allKeysAreUnique = std::ranges::all_of(keys,
            [&keys](std::string_view key) { return std::ranges::count(keys, key) == 1; }
        );

        if constexpr (!allKeysAreUnique) {
            if constexpr (ShouldAssert)
                static_assert(allKeysAreUnique, "SettingTrait::settingKeyViewsArray() must not contain duplicate keys.");
            return false;
        }

        return true;
    }

    // Ok, but this should not happen
    return false;
}

/*! @headerfile draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Validates compile-time value limits declared by a setting trait.
 *  @tparam Trait Candidate setting trait whose optional value limits should be validated.
 *  @tparam ShouldAssert Whether invalid declarations should additionally produce descriptive `static_assert` diagnostics.
 *  @return `true` when all declared value restrictions are valid; otherwise `false`.
 *
 *  @details `minimalValue()` and `maximalValue()` are optional and may be declared independently.
 *
 *           If either limit is declared:
 *           - `Trait::Value` must satisfy @ref RangeCompatibleValue;
 *           - `defaultValue()` must be usable in a constant expression;
 *           - the corresponding limit method must return exactly `Trait::Value`;
 *           - the corresponding limit method must be usable in a constant expression.
 *
 *           Declared limits are validated according to the following rules:
 *           - `minimalValue()` must not exceed `defaultValue()`;
 *           - `defaultValue()` must not exceed `maximalValue()`;
 *           - when both limits are present, `minimalValue()` must not exceed `maximalValue()`.
 *
 *           The required comparison expressions must themselves be usable in a constant expression.
 *
 *           When `ShouldAssert` is `true`, the first detected validation failure additionally produces a descriptive compile-time
 *           diagnostic. When `ShouldAssert` is `false`, validation fails silently by returning `false`.
 *
 * @note This function validates the setting trait declaration itself. Validation of runtime values loaded from or written to a
 *       settings backend is a separate responsibility. */

template<class Trait, bool ShouldAssert>
static consteval bool hasValidSettingTraitValuePolicies()
{
    if constexpr (!HasValueType<Trait>) {
        if constexpr (ShouldAssert)
            static_assert(HasValueType<Trait>, "SettingTrait must expose a nested Value type.");
        return false;
    }

    if constexpr (!HasDefaultValueMethod<Trait>) {
        if constexpr (ShouldAssert)
            static_assert(HasDefaultValueMethod<Trait>, "SettingTrait::defaultValue() must return exactly Value.");
        return false;
    }

    constexpr bool declaresMinimalValue = DeclaresMinimalValueMethod<Trait>;
    constexpr bool declaresMaximalValue = DeclaresMaximalValueMethod<Trait>;

    // If we have neither SettingTrait::minimalValue() nor SettingTrait::maximalValue() - we are fine with value-related stuff.
    if constexpr (declaresMinimalValue || declaresMaximalValue) {
        // Ok, we have either SettingTrait::minimalValue() or SettingTrait::maximalValue() - than Trait::Value should be comparable.
        constexpr bool comparableValue =
            draupnir::utils::less_than_comparable<typename Trait::Value, typename Trait::Value>;
        if constexpr (!comparableValue) {
            if constexpr (ShouldAssert)
                static_assert(comparableValue,
                    "SettingTrait::Value must be less-than comparable when minimalValue() or maximalValue() is declared.");
            return false;
        }

        // And SettingTrait::defaultValue() should be constexpr-friendly
        if constexpr (!HasConstexprDefaultValueMethod<Trait>) {
            if constexpr (ShouldAssert)
                static_assert(HasConstexprDefaultValueMethod<Trait>,
                    "SettingTrait::defaultValue() must be static constexpr when minimalValue() or maximalValue() is declared.");
            return false;
        }

        // Ok, we have SettingTrait::minimalValue() lets validate this part.
        if constexpr (declaresMinimalValue) {
            if constexpr (!HasMinimalValue<Trait>) {
                if constexpr (ShouldAssert)
                    static_assert(HasMinimalValue<Trait>,
                        "SettingTrait::minimalValue() must be static constexpr and return exactly Value.");
                return false;
            }

            constexpr bool minConstexprComparable = requires {
                typename std::bool_constant<(Trait::defaultValue() < Trait::minimalValue())>;
            };
            if constexpr (!minConstexprComparable) {
                if constexpr (ShouldAssert)
                    static_assert(minConstexprComparable,
                        "SettingTrait::defaultValue() and SettingTrait::minimalValue() must be comparable in a constant expression.");
                return false;
            }

            if constexpr (Trait::defaultValue() < Trait::minimalValue()) {
                if constexpr (ShouldAssert)
                    static_assert(false,
                        "SettingTrait::defaultValue() must not be less than SettingTrait::minimalValue().");
                return false;
            }
        }

        if constexpr (declaresMaximalValue) {
            if constexpr (!HasMaximalValue<Trait>) {
                if constexpr (ShouldAssert)
                    static_assert(HasMaximalValue<Trait>,
                        "SettingTrait::maximalValue() must be static constexpr and return exactly Value.");
                return false;
            }

            constexpr bool maxConstexprComparable = requires {
                typename std::bool_constant<(Trait::maximalValue() < Trait::defaultValue())>;
            };
            if constexpr (!maxConstexprComparable) {
                if constexpr (ShouldAssert)
                    static_assert(maxConstexprComparable,
                        "SettingTrait::maximalValue() and SettingTrait::defaultValue() must be comparable in a constant expression.");
                return false;
            }

            if constexpr (Trait::maximalValue() < Trait::defaultValue()) {
                if constexpr (ShouldAssert)
                    static_assert(false,
                        "SettingTrait::defaultValue() must not exceed SettingTrait::maximalValue().");
                return false;
            }
        }
    }

    return true;
}

/*! @headerfile draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Validates whether a type satisfies the complete setting-trait contract.
 *  @tparam MaybeTrait Candidate type to validate.
 *  @tparam ShouldAssert Whether invalid declarations should additionally produce descriptive `static_assert` diagnostics.
 *  @return `true` when `MaybeTrait` satisfies the complete setting-trait contract; otherwise `false`.
 *
 *  @details A valid setting trait must:
 *           - expose a nested `Value` type;
 *           - provide a public static `defaultValue()` method returning exactly `Value`;
 *           - declare exactly one persistent-key interface;
 *           - provide that interface with the required return type and constant-expression usability;
 *           - expose at least one non-empty persistent key;
 *           - not contain duplicate keys in a multi-key interface;
 *           - satisfy all optional compile-time value-limit requirements validated by @ref validateSettingTraitLimits.
 *
 *           When `ShouldAssert` is `true`, the first detected validation failure additionally produces a descriptive compile-time
 *           diagnostic. When `ShouldAssert` is `false`, validation fails silently by returning `false`. */

template<class MaybeTrait, bool ShouldAssert>
static consteval bool validateSettingTrait()
{
    constexpr bool validSettingTrait =
        hasValidSettingTraitValuePolicies<MaybeTrait, ShouldAssert>() &&
        hasValidSettingKeysDeclaration<MaybeTrait, ShouldAssert>();
    if constexpr (ShouldAssert)
        static_assert(validSettingTrait);
    return validSettingTrait;
}

} // namespace Draupnir::Settings::SettingTrait::Private

} // namespace SettingTrait

/*! @concept SettingTraitConcept draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Defines the complete contract required from every setting trait.
 *
 *  @details A setting trait must provide:
 *           - a nested `Value` type;
 *           - a public static `defaultValue()` method returning exactly `Value`;
 *           - exactly one persistent-key interface:
 *             - `settingKeyView()` for a single-key setting; or
 *             - `settingKeyViewsArray()` for a multi-key setting.
 *
 *           The selected persistent-key interface must satisfy its corresponding compile-time contract, including the required
 *           return type and usability in a constant expression.
 *
 *           Persistent keys must be non-empty. A multi-key setting must expose at least one key and may not contain duplicate keys.
 *
 *           Optional `minimalValue()` and `maximalValue()` declarations must satisfy the compile-time range contract validated by
 *           @ref Draupnir::Settings::SettingTrait::validateSettingTraitLimits.
 *
 *           A type exposing neither persistent-key interface, exposing both interfaces simultaneously, exposing an invalid
 *           persistent-key interface, or violating any setting-trait semantic invariant does not satisfy this concept.
 *
 *           @ref PrimitiveSettingTraitConcept and @ref ComplexSettingTraitConcept refine this concept for the corresponding
 *           persistence layouts. */

template<class Candidate>
concept SettingTraitConcept =
    SettingTrait::HasValueType<Candidate> &&
    SettingTrait::HasDefaultValueMethod<Candidate> && (
        SettingTrait::DeclaresSettingKeyViewMethod<Candidate> !=
        SettingTrait::DeclaresSettingKeyViewsArrayMethod<Candidate>
        ) && (
        SettingTrait::HasSettingKeyViewMethod<Candidate> ||
        SettingTrait::HasSettingKeyViewsArrayMethod<Candidate>
        );

/*! @concept PrimitiveSettingTraitConcept draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Refines @ref SettingTraitConcept for setting traits represented by a single persistent backend key.
 *
 *  @details In addition to satisfying @ref SettingTraitConcept, a primitive setting trait must provide a
 *           `settingKeyView()` interface returning exactly `std::string_view` and usable in a constant expression.
 *
 *           Primitive setting traits are suitable for settings whose persistence can be represented as a single key-value
 *           backend entry. */

template<class Candidate>
concept PrimitiveSettingTraitConcept =
    SettingTraitConcept<Candidate> &&
    SettingTrait::HasSettingKeyViewMethod<Candidate>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(PrimitiveSettingTraitConcept, Adapter)

/*! @concept ComplexSettingTraitConcept draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Refines @ref SettingTraitConcept for setting traits represented by multiple persistent backend keys.
 *
 *  @details In addition to satisfying @ref SettingTraitConcept, a complex setting trait must provide a
 *           `settingKeyViewsArray()` interface returning `std::array<std::string_view, N>` for some compile-time size `N`
 *           and usable in a constant expression.
 *
 *           The returned array describes all persistent backend keys used to represent the logical setting. */

template<class Candidate>
concept ComplexSettingTraitConcept =
    SettingTraitConcept<Candidate> &&
    SettingTrait::HasSettingKeyViewsArrayMethod<Candidate>;

/*! @concept HasNestedSettingTrait draupnir/qt_settings_registry/concepts/SettingTraitConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Requires `Candidate` to expose a nested `SettingTrait` type satisfying @ref SettingTraitConcept. */

template<class Candidate>
concept HasNestedSettingTrait =
    requires { typename Candidate::SettingTrait; } &&
    SettingTraitConcept<typename Candidate::SettingTrait>;

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGTRAITCONCEPT_H
