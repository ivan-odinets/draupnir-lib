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

#include <QtTest>

#include "draupnir/settings_registry/core/AppSettings.h"

#include "draupnir-test/traits/settings/StringSettingTraits.h"

using namespace Draupnir::Settings;

/*! @class AppSettingsTest tests/modules/settings_registry/unit/AppSettingsTest.cpp
 *  @ingroup SettingsRegistryTests
 *  @brief Unit test for the @ref Draupnir::Settings::AppSettings in a multithread mode. */

class AppSettingsTest final : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir tempDir;
    QSettings* qSettings = nullptr;
    QString qSettingsFilePath;
    AppSettings* appSettings = nullptr;

    static const QStringList stringListOne;

private slots:
    void initTestCase() {
        QVERIFY(tempDir.isValid());
        qSettingsFilePath = tempDir.filePath("settings.ini");
    }

    void cleanup() {
        if (QFile::exists(qSettingsFilePath)) {
            QVERIFY(QFile::remove(qSettingsFilePath));
        }
    }

    void test_contains() {
        // Given
        QSettings* persistedSettings = new QSettings{qSettingsFilePath, QSettings::IniFormat};
        QVERIFY(!persistedSettings->contains(QStringListSettingTrait::key()));
        delete persistedSettings;
        persistedSettings = nullptr;
        // When
        qSettings = new QSettings{qSettingsFilePath, QSettings::IniFormat};
        appSettings = new Draupnir::Settings::AppSettings{qSettings};
        // Than
        QVERIFY(!appSettings->contains(QStringListSettingTrait::key()));
        QStringList value = appSettings->value(QStringListSettingTrait::key()).toStringList();
        QCOMPARE(value, QStringList{});

        // When
        appSettings->setValue(QStringListSettingTrait::key(), stringListOne);
        // Than
        QVERIFY(appSettings->contains(QStringListSettingTrait::key()));
        value = appSettings->value(QStringListSettingTrait::key()).toStringList();
        QCOMPARE(value, stringListOne);

        // Clean-up
        delete appSettings;
        appSettings = nullptr;
    }

    void test_value() {
        // Given
        QSettings* persistedSettings = new QSettings{qSettingsFilePath, QSettings::IniFormat};
        QVERIFY(!persistedSettings->contains(QStringListSettingTrait::key()));
        persistedSettings->setValue(QStringListSettingTrait::key(), stringListOne);
        persistedSettings->sync();
        delete persistedSettings;
        persistedSettings = nullptr;
        // When
        qSettings = new QSettings{qSettingsFilePath, QSettings::IniFormat};
        appSettings = new Draupnir::Settings::AppSettings{qSettings};
        // Than
        QVERIFY(appSettings->contains(QStringListSettingTrait::key()));
        const QStringList value = appSettings->value(QStringListSettingTrait::key()).toStringList();
        QCOMPARE(value, stringListOne);

        // Clean-up
        delete appSettings;
        appSettings = nullptr;
    }

    void test_set_value() {
        // When
        qSettings = new QSettings{qSettingsFilePath, QSettings::IniFormat};
        appSettings = new Draupnir::Settings::AppSettings{qSettings};
        appSettings->setValue(QStringListSettingTrait::key(), stringListOne);
        delete appSettings;
        appSettings = nullptr;

        // Than
        QSettings persistedSettings{qSettingsFilePath, QSettings::IniFormat};
        QVERIFY(persistedSettings.contains(QStringListSettingTrait::key()));
        const QStringList value = persistedSettings.value(QStringListSettingTrait::key()).toStringList();
        QCOMPARE(value, stringListOne);
    }
};

const QStringList AppSettingsTest::stringListOne{ "ONE", "TWO", "MAYBE NOW BOOM!" };

QTEST_MAIN(AppSettingsTest)

#include "AppSettingsTest.moc"
