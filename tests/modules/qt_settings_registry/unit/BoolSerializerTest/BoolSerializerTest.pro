TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../pri/helpers/QDebugHelpers.pri)
include(../../../../pri/traits/SettingsTraits.pri)

include(../../../../../modules/QtSettingsRegistry.pri)

SOURCES += \
    BoolSerializerTest.cpp
