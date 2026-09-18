TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

include(../../../../pri/mocks/SettingsSourceMockTemplate.pri)
include(../../../../pri/ui/DummyUiElements.pri)

include(../../../../../modules/UiBricks.pri)

SOURCES += \
    ViewManagerTemplateTest.cpp

