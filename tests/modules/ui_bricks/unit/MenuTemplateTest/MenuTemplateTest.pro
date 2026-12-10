TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)
include(../../../../pri/helpers/TypeHelpers.pri)

QT += widgets

DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../../modules/UiBricks.pri)

SOURCES +=  \
    MenuTemplateTest.cpp

