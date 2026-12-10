TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_LOGGING_SINGLETHREAD
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD
DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND

include(../../../../../modules/Logging.pri)

SOURCES +=  \
    MessageListProxyModelTest.cpp

