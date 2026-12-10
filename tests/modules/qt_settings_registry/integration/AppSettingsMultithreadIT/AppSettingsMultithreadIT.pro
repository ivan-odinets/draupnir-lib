TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

include(../../../../pri/helpers/QDebugHelpers.pri)
include(../../../../pri/helpers/ConcurrencyTestHelpers.pri)
include(../../../../pri/traits/SettingsTraits.pri)

include(../../../../../modules/QtSettingsRegistry.pri)

SOURCES += \
    AppSettingsMultithreadIT.cpp
