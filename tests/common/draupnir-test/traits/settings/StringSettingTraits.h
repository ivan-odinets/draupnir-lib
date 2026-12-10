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

#ifndef STRINGSETTINGTRAITS_H
#define STRINGSETTINGTRAITS_H

#include <QObject>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

/*! @class QStringSettingTrait draupnir-test/traits/settings/StringSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom QString setting trait for testing. */

class QStringSettingTrait
{
public:
    using Value = QString;
    static constexpr std::string_view settingKeyView() { return "randomQString"; }
    static QString defaultValue() { return "QString"; }
    static QString menuDisplayName() { return QObject::tr("Non Checkable Entry"); }
};

static_assert(Draupnir::Settings::SettingTraitConcept<QStringSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMenuDisplayName<QStringSettingTrait>);

/*! @class QStringSettingTrait draupnir-test/traits/settings/StringSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom QString setting trait for testing. */

class QStringListSettingTrait
{
public:
    using Value = QStringList;
    static constexpr std::string_view settingKeyView() { return "randomQStringList"; }
    static QStringList defaultValue() { return QStringList{"QStringList","Random"}; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<QStringListSettingTrait>);

/*! @class StdSettingTrait draupnir-test/traits/settings/StringSettingsTraits.h
 *  @ingroup TestHelpers
 *  @brief Some custom std::string setting trait for testing. */

class StdStringSettingTrait
{
public:
    using Value = std::string;
    static constexpr std::string_view settingKeyView() { return "randomStdString"; }
    static std::string defaultValue() { return "StdString"; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<StdStringSettingTrait>);

#include "draupnir/qt_settings_registry/serialization/values/QStringSerializer.h" // IWYU pragma: keep
#include "draupnir/qt_settings_registry/serialization/values/QStringListSerializer.h" // IWYU pragma: keep

#endif // STRINGSETTINGTRAITS_H
