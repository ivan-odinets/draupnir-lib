TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

include(../../../../../modules/Loptr.pri)

SOURCES +=  \
    BarrelTest.cpp

