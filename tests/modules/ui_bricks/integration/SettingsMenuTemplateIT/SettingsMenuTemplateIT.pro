TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../pri/mocks/SettingsSourceMockTemplate.pri)
include(../../../../pri/helpers/Probes.pri)
include(../../../../pri/helpers/UiTestHelpers.pri)
include(../../../../pri/ui/MenuEntryTraits.pri)

include(../../../../../modules/UiBricks.pri)

SOURCES += \
    SettingsMenuTemplateIT.cpp
