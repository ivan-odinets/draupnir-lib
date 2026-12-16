!contains(DEFINES, DRAUPNIR_UTILS_ENABLED) {
    DEFINES += DRAUPNIR_UTILS_ENABLED

    include(DraupnirGlobal.pri)

    INCLUDEPATH += $$PWD/../include/utils

    HEADERS += \
        $$PWD/../include/utils/draupnir/DUtils.h \
        \
        $$PWD/../include/utils/draupnir/utils/adapters/string_source.h \
        \
        $$PWD/../include/utils/draupnir/utils/concepts/constructibility_concepts.h \
        $$PWD/../include/utils/draupnir/utils/concepts/enum_concept.h \
        $$PWD/../include/utils/draupnir/utils/concepts/enum_or_integer_concept.h \
        $$PWD/../include/utils/draupnir/utils/concepts/enum_or_integer_like_concept.h \
        $$PWD/../include/utils/draupnir/utils/concepts/integer_concept.h \
        $$PWD/../include/utils/draupnir/utils/concepts/integer_like_concept.h \
        $$PWD/../include/utils/draupnir/utils/concepts/operator_concepts.h \
        $$PWD/../include/utils/draupnir/utils/concepts/std_array_of_concept.h \
        $$PWD/../include/utils/draupnir/utils/concepts/template_concepts.h \
        \
        $$PWD/../include/utils/draupnir/utils/construction/create_tuple_new.h \
        $$PWD/../include/utils/draupnir/utils/construction/create_zero_value.h \
        \
        $$PWD/../include/utils/draupnir/utils/diagnostics/type_name.h \
        \
        $$PWD/../include/utils/draupnir/utils/enum/advance_enum.h \
        \
        $$PWD/../include/utils/draupnir/utils/flags/flags.h \
        \
        $$PWD/../include/utils/draupnir/utils/mappings/value_token_mapping_template.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/type_list.h \
        $$PWD/../include/utils/draupnir/utils/meta/type_qualifiers_helpers.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/conditional/type_if.h \
        $$PWD/../include/utils/draupnir/utils/meta/conditional/type_or_void.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/are_all_same.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/is_any_satisfying.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/is_one_of.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/is_collection_pointees_default_constructible.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/is_first_type_arg_pointee_default_constructible.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/is_tuple_like_pointees_default_constructible.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/pair/is_pair.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/pair/is_pair_of_pointer.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/tuple/is_tuple.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_any.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_only.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_tp_instantiation.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/tuple/is_tuple_pointer_only.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/collections/tuple/is_type_in_tuple.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_a1tp_instantiation.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_a1tp_instantiation_present.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_a2_instantiation.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_ap_instantiation.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_t1a1_base_of.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_t1ap_base_of.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_t1a1_instantiation.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_t1ap_instantiation.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_tp_base_of.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_tp_instantiation.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_tp_instantiation_present.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/templates/is_std_array_of.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/type/is_c_array_of.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/type/is_enum_or_integer.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/type/is_integer.h \
        $$PWD/../include/utils/draupnir/utils/meta/detectors/type/not_pointer.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/index_of.h \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/get_first.h \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/get_first_if.h \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/get_first_if_or_void.h \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/get_type_by_index.h \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/get_type_by_index_or_void.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/templates/get_base_tp_instantiation_or_void.h \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/templates/get_first_a1tp_instantiation.h \
        $$PWD/../include/utils/draupnir/utils/meta/extractors/templates/get_first_tp_instantiation.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/macro/compile_time_class.h \
        $$PWD/../include/utils/draupnir/utils/meta/macro/concept_adapter.h \
        $$PWD/../include/utils/draupnir/utils/meta/macro/expression_detection_macros.h \
        $$PWD/../include/utils/draupnir/utils/meta/macro/sfinae_detector_macro.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/predicates/is_a1tp_instantiated_as.h \
        $$PWD/../include/utils/draupnir/utils/meta/predicates/is_a2_instantiated_as.h \
        $$PWD/../include/utils/draupnir/utils/meta/predicates/is_ap_instantiated_as.h \
        $$PWD/../include/utils/draupnir/utils/meta/predicates/is_tp_instantiated_as.h \
        $$PWD/../include/utils/draupnir/utils/meta/predicates/the_same_as.h \
        \
        $$PWD/../include/utils/draupnir/utils/meta/transformations/filter_if.h \
        $$PWD/../include/utils/draupnir/utils/meta/transformations/remove_duplicates.h \
        $$PWD/../include/utils/draupnir/utils/meta/transformations/tuple_like_merge.h \
        $$PWD/../include/utils/draupnir/utils/meta/transformations/variadic_template_from_array.h \
        \
        $$PWD/../include/utils/draupnir/utils/raii/tuple_pointer_guard.h \
        \
        $$PWD/../include/utils/draupnir/utils/type_wrappers/integer_wrapper.h \
        $$PWD/../include/utils/draupnir/utils/type_wrappers/fixed_string.h

    DISTFILES += \
        $$PWD/../docs/pages/Utils.dox
}

HEADERS += \



