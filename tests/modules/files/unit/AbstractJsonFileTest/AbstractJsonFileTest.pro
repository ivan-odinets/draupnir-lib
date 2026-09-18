TEST_NAME = $$basename(PWD)

include(../../../../pri/TestConfig.pri)

include(../../../../pri/files/DummyFiles.pri)
include(../../../../pri/helpers/FileTestHelpers.pri)

include(../../../../../modules/DraupnirFiles.pri)

SOURCES += \
    AbstractJsonFileTest.cpp
