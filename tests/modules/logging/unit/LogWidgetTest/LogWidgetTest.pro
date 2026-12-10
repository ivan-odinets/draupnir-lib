TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_LOGGING_SINGLETHREAD
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../pri/mocks/MessageHandlerMock.pri)
include(../../../../pri/mocks/SettingsSourceMockTemplate.pri)

include(../../../../../modules/Logging.pri)

SOURCES += \
    LogWidgetTest.cpp

