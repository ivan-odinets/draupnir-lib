!contains(DEFINES, DRAUPNIR_SETTINGS_REGISTRY_ENABLED) {
    DEFINES += DRAUPNIR_SETTINGS_REGISTRY_ENABLED

    # -----------------------------------------------------------------------------------------------------------------
    # Configuring Backend to be used within SettingsRegistry module
    # -----------------------------------------------------------------------------------------------------------------

    # This define enable using QSettings as a source of settings for the SettingsRegistry module
    # DEFINES += DRAUPNIR_SETTINGS_REGISTRY_QSETTINGS_BACKEND

    # This define enable using AppSettings as a source of settings for the SettingsRegistry module
    # DEFINES += DRAUPNIR_SETTINGS_REGISTRY_APPSETTINGS_BACKEND

    # This define enable using custom settings backends as a source of settings for the SettingsRegistry module
    # DEFINES += DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

    # DEFINES += DRAUPNIR_SETTINGS_REGISTRY_SINGLETHREAD

    # -----------------------------------------------------------------------------------------------------------------
    # Dependencies
    # -----------------------------------------------------------------------------------------------------------------

    include(DraupnirGlobal.pri)
    include(Utils.pri)

    # -----------------------------------------------------------------------------------------------------------------
    # includepath
    # -----------------------------------------------------------------------------------------------------------------

    INCLUDEPATH += $$PWD/../include/settings_registry

    # -----------------------------------------------------------------------------------------------------------------
    # *.h and *.cpp files
    # -----------------------------------------------------------------------------------------------------------------

    contains(DEFINES, DRAUPNIR_SETTINGS_REGISTRY_APPSETTINGS_BACKEND) {
        HEADERS += \
            $$PWD/../include/settings_registry/draupnir/settings_registry/core/AppSettings.h

        SOURCES += \
            $$PWD/../src/settings_registry/draupnir/core/AppSettings.cpp
    }

    HEADERS += \
        $$PWD/../include/settings_registry/draupnir/DSettingsRegistry.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/concepts/SettingsBackendConcepts.h \
        \
        $$PWD/../include/settings_registry/draupnir/settings_registry/concepts/SettingsBundleConcept.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/concepts/SettingsSerializationConcepts.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/concepts/SettingsSourceConcepts.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/concepts/SettingTraitConcept.h \
        \
        $$PWD/../include/settings_registry/draupnir/settings_registry/core/AbstractSettingsBackend.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/core/SettingsBundleTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/core/SettingsRegistryTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/core/SettingsSourceTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/core/SettingStorageTemplate.h \
        \
        $$PWD/../include/settings_registry/draupnir/settings_registry/serialization/SettingTraitSerializerTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/serialization/ValueSerializerTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/serialization/values/EnumFlagsSerializerTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/serialization/values/SimpleSerializerTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/serialization/values/QSizeSerializer.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/serialization/values/flags/FlagConfigSerializerTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/serialization/values/flags/FlagsMaskConfigSerializerTemplate.h \
        \
        $$PWD/../include/settings_registry/draupnir/settings_registry/traits/settings/templates/SettingTraitTemplate.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/traits/settings/templates/SizeSettingTraitTemplate.h \
        \
        $$PWD/../include/settings_registry/draupnir/settings_registry/utils/ConditionalSettingsBundleBase.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/utils/SettingsTraitsConcatenator.h \
        $$PWD/../include/settings_registry/draupnir/settings_registry/utils/SettingTraitPrinter.h

    SOURCES += \
        $$PWD/../src/settings_registry/draupnir/core/AbstractSettingsBackend.cpp

    DISTFILES += \
        $$PWD/../docs/pages/SettingsRegistry.dox
}
