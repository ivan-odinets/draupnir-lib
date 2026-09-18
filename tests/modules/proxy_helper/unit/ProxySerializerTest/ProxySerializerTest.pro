TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += network

include(../../../../../modules/ProxyHelper.pri)

SOURCES +=  \
    ProxySerializerTest.cpp
