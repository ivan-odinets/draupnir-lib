TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

include(../../../../pri/mocks/SettingsSourceMockTemplate.pri)
include(../../../../pri/helpers/TypeHelpers.pri)
include(../../../../pri/helpers/Probes.pri)
include(../../../../pri/helpers/ConcurrencyTestHelpers.pri)
include(../../../../pri/traits/SettingsTraits.pri)

include(../../../../../modules/SettingsRegistry.pri)

SOURCES += \
    SettingsBundleTemplateMultithreadTest.cpp

message(DEFINES = $$DEFINES)
