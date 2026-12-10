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

#ifndef WIDGETENTRIES_H
#define WIDGETENTRIES_H

#include "draupnir/ui_bricks/core/UiEntryBaseTemplate.h"

#include "draupnir/ui_bricks/concepts/WidgetEntryConcepts.h"

#include <QLineEdit>

struct LineEditEntry :
    public Draupnir::Ui::UiEntryBaseTemplate<
        LineEditEntry,
        QLineEdit
    >
{
    static QString displayName() {
        return QString{"LineEdit"};
    }
};

static_assert(Draupnir::Ui::NamedWidgetEntryConcept<LineEditEntry>);

#include <QPushButton>

struct PushButtonEntry :
    public Draupnir::Ui::UiEntryBaseTemplate<
        PushButtonEntry, QPushButton
    >
{
    static QString displayName() {
        return QString{"Button"};
    }

    static QString tooltip() {
        return QString{"tooltip"};
    }
};

static_assert(Draupnir::Ui::NamedWidgetEntryConcept<PushButtonEntry>);
static_assert(Draupnir::Ui::NamedWidgetWithTooltipEntryConcept<PushButtonEntry>);

#include "draupnir-test/ui/widgets/NonDefaultConstructibleDummyWidget.h"

struct NonDefaultConstructibleEntry :
    public Draupnir::Ui::UiEntryBaseTemplate<
        NonDefaultConstructibleEntry,
        NonDefaultConstructibleDummyWidget
    >
{
    NonDefaultConstructibleDummyWidget* createElement() {
        return new NonDefaultConstructibleDummyWidget(displayName());
    }

    static QString displayName() {
        return QString{"Random"};
    }
};

#include "draupnir-test/traits/settings/BoolSettingTraits.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"
#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"

class WidgetWithSettings final : public QWidget
{
    Q_OBJECT
public:
    using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<
        BoolSettingTrait, QStringSettingTrait
    >;

    explicit WidgetWithSettings(QWidget* parent = nullptr) :
        QWidget{parent}
    {}

    ~WidgetWithSettings() final = default;

    template<class SettingsRegistry>
    void loadSettings(SettingsRegistry* registry) {
        settingsBundle = registry->template getSettingsBundle<SettingsBundle>();
    }

    SettingsBundle settingsBundle;
};

struct WidgetWithSettingsEntry :
    public Draupnir::Ui::UiEntryBaseTemplate<
        WidgetWithSettingsEntry, WidgetWithSettings
    >
{
    using SettingsBundle = WidgetWithSettings::SettingsBundle;

    static QString displayName() { return QString{"Test"}; }
};

#endif // WIDGETENTRIES_H
