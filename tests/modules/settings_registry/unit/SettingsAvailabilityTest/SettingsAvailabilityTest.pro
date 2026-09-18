TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../pri/mocks/SettingsSourceMockTemplate.pri)
include(../../../../pri/traits/SettingsTraits.pri)

include(../../../../../modules/SettingsRegistry.pri)

SOURCES += \
    SettingsAvailabilityTest.cpp
