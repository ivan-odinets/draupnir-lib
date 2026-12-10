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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_FLAGS_CONFIG_STRING_SERIALIZER_TEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_FLAGS_CONFIG_STRING_SERIALIZER_TEMPLATE_H

#include <expected>

#include <QObject>

#include "draupnir/qt_settings_registry/utils/ValueTokenMappingTemplate.h"
#include "draupnir/utils/adapters/string_source.h"
#include "draupnir/utils/flags/flags.h"

namespace Draupnir::Settings
{

/*! @struct FlagsMaskTokenEntryTemplate draupnir/qt_settings_registry/utils/FlagsConfigStringSerializerTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Describes a mapping between a preset flags mask and its stable config string representation.
 *  @tparam MaskProvider Preset mask value represented by this entry, or a nullary callable returning that value.
 *  @tparam TokenStringSource Compile-time string source providing the config token associated with the represented mask.
 *
 *  @details Preset mask entries provide stable names for complete mask values such as `none`, `all`, or other commonly used
 *           flag combinations.
 *
 *           `MaskProvider` may either contain the represented mask directly or be a nullary callable returning it. The produced
 *           value does not need to be the serializer's `Flags` type itself, but must be usable to construct that type.
 *
 *           The config representation is exposed both as a compile-time `std::string_view` and as a runtime `QString`. */

template<auto MaskProvider, draupnir::utils::string_source TokenStringSource>
struct FlagsMaskTokenEntryTemplate
{
    /*! @brief Returns the preset mask represented by this entry.
     *  @return Mask value produced by calling `MaskProvider`. */
    [[nodiscard]] static constexpr auto value() requires(requires { MaskProvider(); }) {
        return MaskProvider();
    }

    /*! @brief Returns the preset mask represented by this entry.
     *  @return Mask value provided directly through `MaskProvider`. */
    [[nodiscard]] static constexpr auto value() requires(!requires { MaskProvider(); }) {
        return MaskProvider;
    }

    /*! @brief Returns the compile-time config token associated with this preset mask. */
    [[nodiscard]] static constexpr std::string_view tokenView() {
        return TokenStringSource.to_string_view();
    }

    /*! @brief Returns the Qt config token associated with this preset mask. */
    [[nodiscard]] static QString tokenString() {
        return TokenStringSource.toQString();
    }
};

/*! @struct NoneFlagsMaskTemplate draupnir/qt_settings_registry/utils/FlagsConfigStringSerializerTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Provides the canonical preset mapping for an empty flags mask.
 *  @tparam Flags Flags type represented by this preset entry.
 *
 *  @details This entry maps the empty `Flags{}` value to the stable config token `"none"`.
 *
 *           It can be used as a convenience alternative to an explicit @ref FlagsMaskTokenEntryTemplate describing the same
 *           empty mask. */

template<draupnir::utils::flags_based_concept Flags>
struct NoneFlagsMaskTemplate
{
    /*! @brief Returns the empty flags mask represented by this preset.
     *  @return Default-constructed `Flags` value. */
    [[nodiscard]] static constexpr auto value() { return Flags{}; }

    /*! @brief Returns the compile-time config token associated with the empty flags mask.
     *  @return Stable config token `"none"`. */
    [[nodiscard]] static constexpr std::string_view tokenView() { return "none"; }

    /*! @brief Returns the Qt config token associated with the empty flags mask.
     *  @return Stable config token `"none"` as a `QString`. */
    [[nodiscard]] static QString tokenString() { return QString("none"); }
};

/*! @class FlagsConfigStringSerializerTemplate draupnir/qt_settings_registry/utils/FlagsConfigStringSerializerTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Serializes a flags value using individual flag tokens and named preset masks.
 *  @tparam Flags Flags type handled by this serializer.
 *  @tparam Entries Individual flag mappings and preset mask mappings defining the config grammar.
 *
 *  @details `Entries...` may contain:
 *           - @ref ValueTokenEntryTemplate instantiations describing individual flags;
 *           - @ref FlagsMaskTokenEntryTemplate instantiations describing named complete masks;
 *           - @ref NoneFlagsMaskTemplate instantiations describing the empty mask.
 *
 *           A config value may either be a single preset token or a comma-separated sequence of individual flag tokens.
 *
 *           The complete grammar is validated at compile time. In particular:
 *           - every entry must belong to one of the supported entry families;
 *           - individual entries must use exactly `Flags::flag_type`;
 *           - every flag declared as supported by `Flags` must have exactly one individual config mapping;
 *           - every individual mapping must correspond to a flag declared as supported by `Flags`;
 *           - preset values must be usable to construct `Flags`;
 *           - enum-based preset masks may contain only individually mapped flags;
 *           - an empty-mask preset must be provided;
 *           - config tokens must be non-empty, unique, and must not contain the comma separator;
 *           - every represented flags mask must be unique.
 *
 *           Runtime deserialization reports malformed or unknown config strings through `std::expected<Flags, QString>`.
 *
 * @todo Tests: Add compilation tests covering every static validation failure.
 * @todo User-friendliness: Improve error messages when sth is wrong.
 * @todo Feqture: Improve method _unknownSingleTokenError, as we not necessary need the preset masks.
 * @todo Feature: Add support of usage ConfigStringMappingTemplate as one of the arguments.
 * @todo Question: For MessageCategories mask All is int64 max. Should we allow this here? Or should we change MessageCategories? */

template<class Flags, class... Entries>
class FlagsConfigStringSerializerTemplate
{
    // Why not using concepts like here:
    // template<draupnir::utils::flags_based_concept Flags, class... Entries>
    // class FlagsConfigStringSerializerTemplate { ... } ?
    //
    // Reason to allow following use-case:
    // struct SomeFlags : public draupnir::utils::enum_flags<SomeEnum> {
    //     ...
    //     using Serializer = FlagsConfigStringSerializerTemplate<
    //         SomeFlags,
    //         {entries pack}
    //     >;
    // };
    // Although, this is compilable even when using concept restriction within FlagsConfigStringSerializerTemplate definition -
    // QtCreator syntax check fails. And this seems to be fragile.
    //
    // At that point SomeFlags is still incomplete and constraining the preset wrapper pack directly in the template parameter list
    // may force early instantiation of wrapper value() expressions and make otherwise valid self-referential declarations fragile
    // for compilers/tools.

    static_assert(draupnir::utils::flags_based_concept<Flags>,
        "FlagsConfigStringSerializerTemplate: Flags must satisfy draupnir::utils::flags_based_concept.");
    static_assert(sizeof...(Entries) > 0,
        "FlagsConfigStringSerializerTemplate: At least one config entry required.");

    template<class Entry>
    static inline constexpr bool isIndividualEntry_v = draupnir::utils::is_a2_instantiation_v<ValueTokenEntryTemplate, Entry>;

    template<class Entry>
    static inline constexpr bool isPresetEntry_v =
        (draupnir::utils::is_a2_instantiation_v<FlagsMaskTokenEntryTemplate, Entry>) ||
        std::is_same_v<NoneFlagsMaskTemplate<Flags>, Entry>;

    template<class Entry>
    static inline constexpr bool isSupportedEntry_v = isIndividualEntry_v<Entry> || isPresetEntry_v<Entry>;

    struct EntryValidationSummary {
        bool hasEmptyMask = false;
        std::size_t individualEntryCount = 0;
        Flags allKnownFlags{};
        Flags allPresetMasks{};

        constexpr EntryValidationSummary& operator+=(const EntryValidationSummary& other) {
            hasEmptyMask |= other.hasEmptyMask;
            individualEntryCount += other.individualEntryCount;
            allKnownFlags |= other.allKnownFlags;
            allPresetMasks |= other.allPresetMasks;
            return *this;
        }
    };

    template<class Entry>
    [[nodiscard]] static consteval EntryValidationSummary _validateEntry() {
        if constexpr (!isSupportedEntry_v<Entry>) {
            static_assert(isSupportedEntry_v<Entry>,
                "FlagsConfigStringSerializerTemplate: Only ValueTokenEntryTemplate-, FlagsMaskTokenEntryTemplate-based entries "
                "and NoneFlagsMaskTemplate are accepted.");
            return {};
        } else {
            static_assert(!Entry::tokenView().empty(),
                "FlagsConfigStringSerializerTemplate: Config tokens must not be empty.");
            static_assert(Entry::tokenView().find(',') == std::string_view::npos,
                "FlagsConfigStringSerializerTemplate: Config tokens must not contain ','.");

            EntryValidationSummary result{};

            if constexpr (isIndividualEntry_v<Entry>) {
                static constexpr bool hasValidValueType = std::same_as<typename Entry::ValueType, typename Flags::flag_type>;
                if constexpr (hasValidValueType) {
                    static_assert(Flags{Entry::value()}.is_single_bit_set(),
                        "FlagsConfigStringSerializerTemplate: Every individual ValueTokenEntryTemplate must represent exactly one"
                        " non-zero flag bit.");

                    if constexpr (Flags::has_supported_flags_v)
                        static_assert(Flags::is_flag_known(Entry::value()),
                                      "FlagsConfigStringSerializerTemplate: Every individual mapping must represent a flag registered as "
                                      "supported by Flags.");

                    result.individualEntryCount++;
                    result.allKnownFlags |= Entry::value();
                } else {
                    static_assert(hasValidValueType,
                        "FlagsConfigStringSerializerTemplate: Every individual ValueTokenEntryTemplate must represent exactly "
                        "Flags::flag_type.");
                }
            } else {
                static constexpr bool hasSupportedValueType =
                    draupnir::utils::brace_constructible_from<Flags, std::remove_cvref_t<decltype(Entry::value())>>;
                if constexpr (hasSupportedValueType) {
                    if constexpr (Flags::has_supported_flags_v)
                        static_assert(Flags::is_valid_mask(Entry::value()),
                                      "FlagsConfigStringSerializerTemplate: Preset mask contains flags not registered as supported by Flags.");

                    if constexpr (!Flags{Entry::value()})
                        result.hasEmptyMask = true;
                    result.allPresetMasks |= Entry::value();
                } else {
                    static_assert(hasSupportedValueType);
                }
            }
            return result;
        }
    }

    template<class Left, class Right>
    static consteval void _assertUniquePair() {
        static constexpr bool isRightSupported = isSupportedEntry_v<Right>;
        static constexpr bool isLeftSupported = isSupportedEntry_v<Left>;
        if constexpr (isRightSupported && isLeftSupported) {
            static_assert(Left::tokenView() != Right::tokenView(),
                "FlagsConfigStringSerializerTemplate: Config tokens must be unique.");
            static_assert(Flags{Left::value()} != Flags{Right::value()},
                "FlagsConfigStringSerializerTemplate: Every represented flags mask must be unique.");
        } else {
            static_assert(isRightSupported);
            static_assert(isLeftSupported);
        }
    }

    template<class First, class... Rest>
    [[nodiscard]] static consteval EntryValidationSummary _validateEntries() {
        EntryValidationSummary summary = _validateEntry<First>();

        if constexpr (sizeof...(Rest) > 0) {
            (_assertUniquePair<First, Rest>(), ...);
            constexpr EntryValidationSummary restSummary = _validateEntries<Rest...>();
            summary += restSummary;
        }
        return summary;
    }

    [[nodiscard]] static consteval Flags _supportedFlagsMask() {
        if constexpr (Flags::has_supported_flags_v)
            return Flags{Flags::get_supported_flags_mask().value()};
        else
            return Flags{};
    }

    static constexpr Flags supportedFlagsMask = _supportedFlagsMask();

    static constexpr EntryValidationSummary validationSummary = _validateEntries<Entries...>();

    static_assert(validationSummary.hasEmptyMask,
        "FlagsConfigStringSerializerTemplate requires a preset token for the empty flags mask.");
    static_assert(validationSummary.individualEntryCount > 0,
        "FlagsConfigStringSerializerTemplate: At least one individual ValueTokenEntryTemplate is required");
    static_assert(
        !Flags::has_supported_flags_v || validationSummary.allKnownFlags == supportedFlagsMask,
        "FlagsConfigStringSerializerTemplate: Every flag registered as supported by Flags must have exactly one "
        "individual ValueTokenEntryTemplate mapping.");
    static_assert(
        !draupnir::utils::enum_concept<typename Flags::flag_type> ||
        validationSummary.allPresetMasks.is_subset(validationSummary.allKnownFlags),
        "FlagsConfigStringSerializerTemplate: Enum-based preset masks may contain only individually mapped flags."
    );

public:
    /*! @typedef FlagType
     *  @brief Type used by `Flags` to represent an individual flag. */
    using FlagType = typename Flags::flag_type;

    /*! @var allKnownFlags
     *  @brief Mask containing every individually mapped flag supported by this serializer.
     *  @details The mask is formed exclusively from @ref ValueTokenEntryTemplate entries and does not include additional bits
     *           introduced only by preset masks. */
    static constexpr Flags allKnownFlags = validationSummary.allKnownFlags;

    /*! @brief Returns config tokens representing named preset masks. */
    [[nodiscard]] static QStringList supportedPresetTokenStrings() {
        QStringList result;
        ([&result] {
            if constexpr (isPresetEntry_v<Entries>)
                result.append(Entries::tokenString());
        }(), ...);
        return result;
    }

    /*! @brief Returns config tokens representing individual flags. */
    [[nodiscard]] static QStringList supportedIndividualTokenStrings() {
        QStringList result;
        ([&] {
            if constexpr (isIndividualEntry_v<Entries>)
                result.append(Entries::tokenString());
        }(), ...);
        return result;
    }

    /*! @brief Parses a flags mask from its config string representation.
     *  @param string Config string to parse.
     *  @return Parsed flags mask on success, or a localized diagnostic describing the malformed input.
     *  @details A single token may represent either a preset mask or one individual flag.
     *
     *           A multi-token string is interpreted as a comma-separated list of individual flags. Preset tokens may not be mixed
     *           with other tokens, duplicate flags are rejected, and empty tokens are reported explicitly. */
    [[nodiscard]] static std::expected<Flags, QString> fromConfigString(const QString& string) {
        if (string.isEmpty())
            return std::unexpected(_emptyInputError());

        const QStringList parts = string.split(',');

        if (parts.size() == 1) {
            const auto maybePresetMaskFlags = _presetMaskFromToken<Entries...>(string);
            if (maybePresetMaskFlags) return maybePresetMaskFlags.value();

            const auto maybeIndividualFlag = _individualFlagFromToken<Entries...>(string);
            if (maybeIndividualFlag.has_value())
                return Flags(maybeIndividualFlag.value());

            return std::unexpected(_unknownSingleTokenError(string));
        }

        Flags result{};

        for (int index = 0; index < parts.size(); ++index) {
            const QString& token = parts.at(index);
            const int position = index + 1;

            if (token.isEmpty())
                return std::unexpected(_emptyTokenError(position));

            if (_presetMaskFromToken<Entries...>(token))
                return std::unexpected(_presetCombinationError(token, position));

            const auto flag = _individualFlagFromToken<Entries...>(token);
            if (!flag)
                return std::unexpected(_unknownIndividualFlagError(token, position));

            if (result.test_flag(*flag))
                return std::unexpected(_duplicateFlagError(token));

            result.set_flag(*flag, true);
        }

        return result;
    }

    /*! @brief Converts a flags mask to its config string representation.
     *  @param flags Flags mask to serialize.
     *  @return Stable config representation of `flags`.
     *  @details Named preset masks are preferred over decomposition into individual flags. If no preset matches, individual flag
     *           tokens are emitted in declaration order.
     *
     *           Passing a mask containing bits not represented by this serializer is a programming error.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    [[nodiscard]] static QString toConfigString(const Flags& flags) {
        const auto maybePresetMaskTokenString = _presetMaskToTokenString<Entries...>(flags);
        if (maybePresetMaskTokenString.has_value())
            return maybePresetMaskTokenString.value();

        Q_ASSERT_X(flags.is_subset(allKnownFlags), Q_FUNC_INFO,
            "Attempted to serialize a flags mask containing unsupported or unmapped bits");

        if (!flags.is_subset(allKnownFlags))
            return QString();

        QStringList result;
        (_appendIndividualTokenString<Entries>(flags, result), ...);
        return result.join(',');
    }

private:
    [[nodiscard]] static QString _emptyInputError() {
        return QObject::tr("Flags config string must not be empty.");
    }

    [[nodiscard]] static QString _emptyTokenError(int position) {
        return QObject::tr("Empty flag token at position %1.").arg(position);
    }

    [[nodiscard]] static QString _duplicateFlagError(const QString& token) {
        return QObject::tr("Flag token '%1' is specified more than once.").arg(token);
    }

    [[nodiscard]] static QString _presetCombinationError(const QString& token, int position) {
        return QObject::tr("Preset mask token '%1' at position %2 cannot be combined with other tokens.")
            .arg(token).arg(position);
    }

    [[nodiscard]] static QString _unknownIndividualFlagError(const QString& token, int position) {
        return QObject::tr("Unknown individual flag token '%1' at position %2. Expected one of: %3.")
            .arg(token, QString::number(position), supportedIndividualTokenStrings().join(QLatin1String(", ")));
    }

    [[nodiscard]] static QString _unknownSingleTokenError(const QString& token) {
        const QStringList presets = supportedPresetTokenStrings();
        const QStringList individual = supportedIndividualTokenStrings();

        if (presets.isEmpty())
            return QObject::tr("Unknown flags config token '%1'. Expected one of: %2.")
                .arg(token, individual.join(QLatin1String(", ")));

        return QObject::tr("Unknown flags config token '%1'. Expected one preset token (%2) or one individual flag token (%3).")
            .arg(token, presets.join(QLatin1String(", ")), individual.join(QLatin1String(", ")));
    }

private:
    template<class Entry>
    static void _appendIndividualTokenString(const Flags& flags, QStringList& output) {
        if constexpr (isIndividualEntry_v<Entry>) {
            if (flags.test_flag(Entry::value()))
                output.append(Entry::tokenString());
        }
    }

    template<class First, class... Rest>
    [[nodiscard]] static std::optional<FlagType> _individualFlagFromToken(const QString& token) {
        if constexpr (isIndividualEntry_v<First>) {
            if (First::tokenString() == token)
                return First::value();
        }

        if constexpr (sizeof...(Rest) > 0)
            return _individualFlagFromToken<Rest...>(token);
        else
            return std::nullopt;
    }

    template<class First, class... Rest>
    [[nodiscard]] static std::optional<Flags> _presetMaskFromToken(const QString& token) {
        if constexpr (isPresetEntry_v<First>) {
            if (First::tokenString() == token)
                return Flags{First::value()};
        }

        if constexpr (sizeof...(Rest) > 0)
            return _presetMaskFromToken<Rest...>(token);
        else
            return std::nullopt;
    }

    template<class First, class... Rest>
    [[nodiscard]] static std::optional<QString> _presetMaskToTokenString(const Flags& flags) {
        if constexpr (isPresetEntry_v<First>) {
            if (flags == Flags{First::value()})
                return First::tokenString();
        }

        if constexpr (sizeof...(Rest) > 0)
            return _presetMaskToTokenString<Rest...>(flags);
        else
            return std::nullopt;
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_FLAGS_CONFIG_STRING_SERIALIZER_TEMPLATE_H
