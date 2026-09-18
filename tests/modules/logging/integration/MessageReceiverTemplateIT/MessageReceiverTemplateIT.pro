TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_LOGGING_SYSTEM_SINGLETHREAD

include(../../../../../modules/Logging.pri)

SOURCES += \
    MessageReceiverTemplateIT.cpp

