TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)
include(../../../../pri/files/DummyFile.pri)
include(../../../../pri/helpers/FileTestHelpers.pri)

include(../../../../../modules/DraupnirFiles.pri)

SOURCES += \
    ScopedFileTemplateTest.cpp
