TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

include(../../../../pri/helpers/TypeHelpers.pri)

include(../../../../../modules/UiBricks.pri)

SOURCES += \
    MenuEntriesContainerTemplateTest.cpp

