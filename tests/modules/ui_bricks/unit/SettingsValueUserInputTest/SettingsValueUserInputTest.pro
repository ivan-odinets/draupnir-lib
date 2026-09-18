TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

include(../../../../pri/helpers/UiTestHelpers.pri)
include(../../../../pri/traits/SettingsTraits.pri)

QT += widgets

DEFINES += DRAUPNIR_SETTINGS_REGUSTRY_CUSTOM_BACKEND

include(../../../../../modules/UiBricks.pri)

SOURCES += \
    SettingsValueUserInputTest.cpp

