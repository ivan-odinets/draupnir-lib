TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

include(../../../../pri/mocks/SettingsBackendMockTemplate.pri)
include(../../../../pri/helpers/ConcurrencyTestHelpers.pri)
include(../../../../pri/traits/SettingsTraits.pri)

include(../../../../../modules/QtSettingsRegistry.pri)

SOURCES += \
    AbstractSettingsBackendMultithreadTest.cpp
