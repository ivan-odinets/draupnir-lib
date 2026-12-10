TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../pri/mocks/SettingsSourceMockTemplate.pri)

include(../../../../../modules/UiBricks.pri)

SOURCES +=  \
    CheckableUiElementHelperTest.cpp

