TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../../modules/SettingsRegistry.pri)

include(../../../../pri/data_types/TestDataTypes.pri)

SOURCES += \
    FlagsMaskConfigSerializerTemplateTest.cpp

