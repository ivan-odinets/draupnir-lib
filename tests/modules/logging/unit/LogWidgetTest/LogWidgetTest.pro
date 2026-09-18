TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
DEFINES += DRAUPNIR_LOGGING_SINGLETHREAD

include(../../../../pri/mocks/MessageHandlerMock.pri)
include(../../../../pri/mocks/SettingsSourceMockTemplate.pri)

include(../../../../../modules/Logging.pri)

SOURCES += \
    LogWidgetTest.cpp

