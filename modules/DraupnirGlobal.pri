!contains(DEFINES, DRAUPNIR_GLOBAL_INCLUDED) {
    DEFINES += DRAUPNIR_GLOBAL_INCLUDED

    HEADERS += \
        $$PWD/../include/global/draupnir/DraupnirGlobal.h

    INCLUDEPATH += $$PWD/../include/global
}


