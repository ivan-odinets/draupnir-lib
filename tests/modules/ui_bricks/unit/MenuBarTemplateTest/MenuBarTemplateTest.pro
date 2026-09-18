TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../../modules/UiBricks.pri)

SOURCES +=  \
    MenuBarTemplateTest.cpp

