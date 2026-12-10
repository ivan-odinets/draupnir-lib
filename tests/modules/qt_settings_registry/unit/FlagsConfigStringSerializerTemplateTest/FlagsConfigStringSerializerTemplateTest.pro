TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../../modules/QtSettingsRegistry.pri)

include(../../../../pri/data_types/TestDataTypes.pri)

SOURCES += \
    FlagsConfigStringSerializerTemplateTest.cpp

