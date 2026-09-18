TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets concurrent

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

include(../../../../pri/helpers/ConcurrencyTestHelpers.pri)
include(../../../../pri/mocks/MessageReceiverMock.pri)

include(../../../../../modules/Logging.pri)

SOURCES +=  \
    LoggerMultithreadTest.cpp

