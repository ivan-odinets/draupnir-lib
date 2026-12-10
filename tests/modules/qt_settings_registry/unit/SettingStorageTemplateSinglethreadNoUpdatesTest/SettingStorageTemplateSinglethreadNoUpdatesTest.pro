TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES

include(../../../../pri/helpers/TypeHelpers.pri)
include(../../../../pri/traits/SettingsTraits.pri)

include(../../../../../modules/QtSettingsRegistry.pri)

SOURCES += \
    SettingStorageTemplateSinglethreadNoUpdatesTest.cpp
