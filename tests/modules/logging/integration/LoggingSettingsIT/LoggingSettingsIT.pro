TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
DEFINES += DRAUPNIR_MESSAGE_SYSTEM_SINGLETHREAD

include(../../../../pri/mocks/SettingsSourceMockTemplate.pri)

include(../../../../../modules/Logging.pri)

SOURCES += \
    LoggingSettingsIT.cpp

