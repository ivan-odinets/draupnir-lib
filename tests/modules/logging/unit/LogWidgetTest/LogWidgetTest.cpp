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

#include <QCoreApplication>

#include "draupnir/logging/traits/categories/DefaultMessageCategoryTrait.h"
#include "draupnir/logging/traits/categories/NetworkMessageCategoryTrait.h"
#include "draupnir/logging/utils/MessageCategoriesRuntimeConfiguratorTemplate.h"
#include "draupnir/logging/ui/widgets/LogWidget.h"
#include "draupnir/logging/ui/widgets/MessageListView.h"
#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"

#include <QtTest>

#include "draupnir-test/mocks/SettingsSourceMockTemplate.h"

namespace Draupnir::Logging
{

using namespace Draupnir::Logging::Settings::LogWidget;

/*! @class LogWidgetTest tests/modules/logging/unit/LogWidgetTest.cpp
 *  @ingroup LoggingTests
 *  @brief Unit test for @ref Draupnir::Logging::LogWidget class.
 * @todo Tests: Extend this test, in particular: MessageListModel loading, SettingsRegistry loading and clicking through the UI. */

class LogWidgetTest final : public QObject
{
    Q_OBJECT
private:
    using SettingsSource = Draupnir::Settings::SettingsTraitsConcatenator<
         LogWidget::SettingsBundle
    >::to<Draupnir::Settings::SettingsSourceMockTemplate>;
    SettingsSource settingsSource;

    LogWidget* widget = nullptr;

private slots:
    void initTestCase() {
        MessageCategoriesRuntimeConfiguratorTemplate<
            DefaultMessageCategoryTrait, NetworkMessageCategoryTrait
        >::configure();
    }
    void init() { widget = new LogWidget; }
    void cleanup() { delete widget; widget = nullptr; }

    void test_icon_size_behaviour() {
        const QSize oldSize = settingsSource.template get<IconSizeSettingTrait>();
        const QSize newSize{42,42};
        QVERIFY(widget->w_messagesListView->iconSize() != newSize);
        settingsSource.template set<IconSizeSettingTrait>(newSize);
        // Load settings
        widget->loadSettings(&settingsSource);
        // Check if icon size is loaded
        QCOMPARE(widget->w_messagesListView->iconSize(), newSize);
        QCOMPARE(widget->w_iconSizeSlider->value(), newSize.width());

        // Restore state
        settingsSource.template set<IconSizeSettingTrait>(oldSize);
    }
};

} // namespace Draupnir::Logging

QTEST_MAIN(Draupnir::Logging::LogWidgetTest)

#include "LogWidgetTest.moc"
