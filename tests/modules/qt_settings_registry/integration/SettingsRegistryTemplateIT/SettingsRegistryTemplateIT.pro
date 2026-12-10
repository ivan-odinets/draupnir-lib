TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

include(../../../../pri/mocks/SettingsBackendMockTemplate.pri)
include(../../../../pri/helpers/Probes.pri)
include(../../../../pri/helpers/TypeHelpers.pri)
include(../../../../pri/traits/SettingsTraits.pri)

include(../../../../../modules/QtSettingsRegistry.pri)

SOURCES += \
    SettingsRegistryTemplateIT.cpp

