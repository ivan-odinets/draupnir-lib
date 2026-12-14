!contains(DEFINES, DRAUPNIR_QT_SETTINGS_REGISTRY_ENABLED) {
    DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_ENABLED

    # -----------------------------------------------------------------------------------------------------------------
    # Configuring Backend to be used within SettingsRegistry module
    # -----------------------------------------------------------------------------------------------------------------

    # This define enable using custom settings backends as a source of settings for the SettingsRegistry module
    # DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND

    # DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_SINGLETHREAD

    # DEFINES += DRAUPNIR_QT_SETTINGS_REGISTRY_DISABLE_NOTIFICATIONS_ON_SETTING_UPDATES

    # -----------------------------------------------------------------------------------------------------------------
    # Dependencies
    # -----------------------------------------------------------------------------------------------------------------

    include(DraupnirGlobal.pri)
    include(Utils.pri)

    # -----------------------------------------------------------------------------------------------------------------
    # includepath
    # -----------------------------------------------------------------------------------------------------------------

    INCLUDEPATH += $$PWD/../include/qt_settings_registry

    # -----------------------------------------------------------------------------------------------------------------
    # *.h and *.cpp files
    # -----------------------------------------------------------------------------------------------------------------

    !contains(DEFINES, DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND) {
        HEADERS += \
            $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/core/AppSettings.h
    }

    contains(QT, network) {
        HEADERS += \
            $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/QNetworkProxySerializer.h
    }

    HEADERS += \
        $$PWD/../include/qt_settings_registry/draupnir/QtSettingsRegistry.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/concepts/SettingsBackendConcepts.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/concepts/SettingsBundleConcept.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/concepts/SettingsSerializationConcepts.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/concepts/SettingTraitConcept.h \
        \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/core/AbstractSettingsBackend.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/core/SettingsBundleTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/core/SettingsRegistryTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/core/SettingsSourceTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/core/SettingStorageTemplate.h \
        \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/SettingTraitSerializerTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/ValueSerializerBase.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h \
        \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/BoolSerializer.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/FlagsValueSerializerTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/FloatingPointSerializerTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/IntegerSerializerTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/PointSerializerTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/SizeSerializerTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/QColorSerializer.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/QStringListSerializer.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/serialization/values/QStringSerializer.h \
        \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/traits/settings/templates/SettingTraitTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/traits/settings/templates/SizeSettingTraitTemplate.h \
        \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/utils/ComponentSettingsBundleResolver.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/utils/FlagsConfigStringSerializerTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/utils/SettingsTraitsCollector.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/utils/ValueTokenMappingTemplate.h \
        $$PWD/../include/qt_settings_registry/draupnir/qt_settings_registry/utils/WithSettings.h

    DISTFILES += \
        $$PWD/../docs/pages/qt_settings_registry/QtSettingsRegistry.dox \
        $$PWD/../docs/pages/qt_settings_registry/partial_template_specializations/SettingTraitSerializerTemplateSpecialization.dox \
        $$PWD/../docs/pages/qt_settings_registry/partial_template_specializations/ValueSerializerTemplateSpecialization.dox
}
