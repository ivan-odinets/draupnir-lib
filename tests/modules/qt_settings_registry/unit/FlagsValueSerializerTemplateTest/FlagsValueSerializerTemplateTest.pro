TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../pri/data_types/TestDataTypes.pri)
include(../../../../pri/helpers/QDebugHelpers.pri)

include(../../../../../modules/QtSettingsRegistry.pri)

SOURCES += \
    FlagsValueSerializerTemplateTest.cpp
