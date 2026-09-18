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

#include <QtTest>
#include <QCoreApplication>

#include "draupnir/logging/traits/settings/log_widget/DisplayedMessageCategoriesSettingTrait.h"
#include "draupnir/logging/traits/settings/log_widget/DisplayedMessageLevelsSettingTrait.h"
#include "draupnir/logging/traits/settings/log_widget/DisplayedMessageViewItemFieldsSettingTrait.h"
#include "draupnir/logging/traits/settings/log_widget/IconSizeSetting.h"
#include "draupnir/logging/utils/MessageCategoriesRuntimeConfiguratorTemplate.h"
#include "draupnir/logging/traits/categories/DefaultMessageCategoryTrait.h"
#include "draupnir/logging/traits/categories/NetworkMessageCategoryTrait.h"

#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"

using namespace Draupnir::Logging;
using namespace Draupnir::Logging::Settings::LogWidget;
using namespace Draupnir::Settings;

/*! @class LoggingSettingsIT tests/modules/logging/integration/LoggingSettingsIT.cpp
 *  @ingroup LoggingTests
 *  @brief Integration tests for storing settings reuqired for the @ref Logging module. */

class LoggingSettingsIT final : public QObject
{
    Q_OBJECT
private:
    using SettingsSource = SettingsSourceMockTemplate<
        DisplayedMessageViewItemFieldsSettingTrait,
        DisplayedMessageLevelsSettingTrait,
        DisplayedMessageCategoriesSettingTrait,
        IconSizeSettingTrait
    >;
    SettingsSource settingsSource;

private slots:
    void initTestCase() {
        MessageCategoriesRuntimeConfiguratorTemplate<
            DefaultMessageCategoryTrait, NetworkMessageCategoryTrait
        >::configure();
    }

    void cleanup() { settingsSource.reset(); }

    void test_message_categories_setting() {
        // Check if individual things are written properly
        settingsSource.set<DisplayedMessageCategoriesSettingTrait>(DefaultMessageCategoryTrait::value());
        QCOMPARE(
            settingsSource.backend()->value(DisplayedMessageCategoriesSettingTrait::key()).toString(),
            DefaultMessageCategoryTrait::configString()
        );

        // Check if All is written properly
        settingsSource.set<DisplayedMessageCategoriesSettingTrait>(MessageCategories::All);
        QCOMPARE(
            settingsSource.backend()->value(DisplayedMessageCategoriesSettingTrait::key()).toString(),
            MessageCategories::allConfigKey()
        );

        // Check if None is written properly
        settingsSource.set<DisplayedMessageCategoriesSettingTrait>(MessageCategories::None);
        QCOMPARE(
            settingsSource.backend()->value(DisplayedMessageCategoriesSettingTrait::key()).toString(),
            MessageCategories::noneConfigKey()
        );
    }

    void test_message_fields_setting() {
        // Check if individual things are written properly
        settingsSource.set<DisplayedMessageViewItemFieldsSettingTrait>(MessageViewItemField::Brief);
        QCOMPARE(
            settingsSource.backend()->value(DisplayedMessageViewItemFieldsSettingTrait::key()).toString(),
            MessageViewItemField::briefConfigToken()
        );
        settingsSource.set<DisplayedMessageViewItemFieldsSettingTrait>(MessageViewItemField::What);
        QCOMPARE(
            settingsSource.backend()->value(DisplayedMessageViewItemFieldsSettingTrait::key()).toString(),
            MessageViewItemField::whatConfigToken()
        );

        // Check if All is written properly
        settingsSource.set<DisplayedMessageViewItemFieldsSettingTrait>(MessageViewItemFields::All);
        QCOMPARE(
            settingsSource.backend()->value(DisplayedMessageViewItemFieldsSettingTrait::key()).toString(),
            MessageViewItemFields::allConfigToken()
        );
    }

    void test_message_levels_setting() {
        // Check if individual things are written properly
        settingsSource.set<DisplayedMessageLevelsSettingTrait>(MessageLevel::Warning);
        QCOMPARE(
            settingsSource.backend()->value(DisplayedMessageLevelsSettingTrait::key()).toString(),
            MessageLevel::warningToken()
        );

        // Check if All written properly
        settingsSource.set<DisplayedMessageLevelsSettingTrait>(MessageLevels::All);
        QCOMPARE(
            settingsSource.backend()->value(DisplayedMessageLevelsSettingTrait::key()).toString(),
            MessageLevels::allToken()
        );
    }

    void test_icon_size_setting() {
        const QSize newSize{42,42};
        const QVariant newSizeVariant = ValueSerializerTemplate<QSize>::toQVariant(newSize);
        QVERIFY(newSize != settingsSource.get<IconSizeSettingTrait>());

        // Check if individual things are written properly
        settingsSource.set<IconSizeSettingTrait>(newSize);
        QCOMPARE(
            settingsSource.backend()->value(IconSizeSettingTrait::key()),
            newSizeVariant
        );
    }
};

QTEST_MAIN(LoggingSettingsIT)

#include "LoggingSettingsIT.moc"
