/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2026 Ivan Odinets <i_odinets@protonmail.com>
 *
 * This file is part of draupnir-lib
 *
 * draupnir-lib is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 3 of the License, or (at your option) any later version.
 *
 * draupnir-lib is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with draupnir-lib; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 *
 */

#ifndef DRAUPNIR_UTILS_META_MACRO_CONCEPT_ADAPTER_H
#define DRAUPNIR_UTILS_META_MACRO_CONCEPT_ADAPTER_H

/*! @def DRAUPNIR_DEFINE_CONCEPT_ADAPTER
 *  @headerfile draupnir/utils/meta/macro/adapter_macro.h
 *  @ingroup Utils
 *  @brief Generates a unary type-trait adapter for a unary concept.
 *  @param Concept Unary concept accepting a single type parameter.
 *  @param NameSuffix Suffix appended to the concept name to form the generated adapter type name.
 *
 *  @details The generated class template derives from `std::bool_constant<Concept<Candidate>>`, exposing the result of the supplied
 *           concept through the conventional type-trait interface.
 *
 *           This macro is intended for adapting concepts to utilities that expect a unary class template with a static `value` member.
 *
 *           @par Example:
 *           @code
 *           template<class Candidate>
 *           concept SomeConcept = ...;
 *
 *           DRAUPNIR_DEFINE_CONCEPT_ADAPTER(SomeConcept, Adapter);
 *
 *           // Generates an equivalent of:
 *           template<class Candidate>
 *           struct SomeConceptAdapter : std::bool_constant<SomeConcept<Candidate>> {};
 *           @endcode */

#define DRAUPNIR_DEFINE_CONCEPT_ADAPTER(Concept, NameSuffix) \
    template<class Candidate>                                \
    struct Concept##NameSuffix : std::bool_constant<         \
        Concept<Candidate>                                   \
    > {};

#endif // DRAUPNIR_UTILS_META_MACRO_CONCEPT_ADAPTER_H
