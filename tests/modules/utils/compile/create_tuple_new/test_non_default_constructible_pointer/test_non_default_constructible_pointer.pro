QT = core

CONFIG += c++23 cmdline
QMAKE_CXXFLAGS += -std=c++23

include(../../../../../../modules/Utils.pri)

SOURCES += \
        main.cpp
