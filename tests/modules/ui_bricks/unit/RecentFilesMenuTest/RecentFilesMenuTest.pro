TEST_NAME = $$basename(PWD)
include(../../../../pri/TestConfig.pri)

QT += widgets

DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND

include(../../../../../modules/UiBricks.pri)
include(../../../../pri/helpers/Probes.pri)

SOURCES +=  \
    RecentFilesMenuTest.cpp

