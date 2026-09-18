TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND
DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD
DEFINES += DRAUPNIR_LOGGING_SINGLETHREAD

include(../../../../../modules/Logging.pri)
include(../../../../pri/helpers/Probes.pri)

SOURCES += \
    MessageCategoriesSelectorMenuTemplateTest.cpp

