!contains(DEFINES, DRAUPNIR_FILES_ENABLED) {
    DEFINES += DRAUPNIR_FILES_ENABLED

    include(DraupnirGlobal.pri)
    include(Utils.pri)

    INCLUDEPATH += $$PWD/../include/files

    HEADERS += \
        $$PWD/../include/files/draupnir/files/ScopedFileTemplate.h \
        $$PWD/../include/files/draupnir/files/concepts/FileConcept.h \
        $$PWD/../include/files/draupnir/files/file_types/AbstractFile.h \
        $$PWD/../include/files/draupnir/files/file_types/AbstractJsonFile.h \
        $$PWD/../include/files/draupnir/files/file_types/AbstractTextFile.h \
        $$PWD/../include/files/draupnir/files/managers/AbstractFileManager.h \
        $$PWD/../include/files/draupnir/files/managers/SingleFileManagerTemplate.h \
        $$PWD/../include/files/draupnir/files/concepts/FileManagerConcepts.h

    SOURCES += \
        $$PWD/../src/files/file_types/AbstractFile.cpp
}

HEADERS += \
    $$PWD/../include/files/draupnir/DFiles.h
