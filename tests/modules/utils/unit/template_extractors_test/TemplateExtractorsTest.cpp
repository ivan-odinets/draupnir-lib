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

#include "draupnir/utils/meta/extractors/templates/get_base_tp_instantiation_or_void.h"

#include <QtTest>

#include "draupnir-test/helpers/TypeHelpers.h"

using namespace draupnir::utils;

/*! @class TemplateExtractorsTest tests/modules/utils/unit/template_extractors_test/TemplateExtractorsTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for the @ref draupnir::utils::get_base_tp_instantiation_or_void. */

using MyVector = std::vector<int>;
using MyTuple = std::tuple<int,double,QString>;
using MyPair = std::pair<std::tuple<int,double,float>,QString>;

class CustomVector : public MyVector {};
class CustomTuple : public MyTuple {};

class TemplateExtractorsTest final : public QObject
{
    Q_OBJECT
private slots:
    void test_get_base_template_instantiation_or_void() {
        { using actual_t = get_base_tp_instantiation_or_void<std::tuple, CustomTuple>::type;
          using expected_t = MyTuple;
          TYPE_COMPARE(actual_t, expected_t); }
        { using actual_t = get_base_tp_instantiation_or_void_t<std::tuple, CustomTuple>;
            using expected_t = MyTuple;
            TYPE_COMPARE(actual_t, expected_t); }

        { using actual_t = get_base_tp_instantiation_or_void<std::tuple, CustomVector>::type;
          using expected_t = void;
          TYPE_COMPARE(actual_t, expected_t); }
        { using actual_t = get_base_tp_instantiation_or_void_t<std::tuple, CustomVector>;
          using expected_t = void;
          TYPE_COMPARE(actual_t, expected_t); }

        { using actual_t = get_base_tp_instantiation_or_void<std::vector, CustomVector>::type;
          using expected_t = MyVector;
          TYPE_COMPARE(actual_t, expected_t); }
        { using actual_t = get_base_tp_instantiation_or_void_t<std::vector, CustomVector>;
          using expected_t = MyVector;
          TYPE_COMPARE(actual_t, expected_t); }

        { using actual_t = get_base_tp_instantiation_or_void<std::tuple, void>::type;
          using expected_t = void;
          TYPE_COMPARE(actual_t, expected_t); }
        { using actual_t = get_base_tp_instantiation_or_void_t<std::tuple, void>;
          using expected_t = void;
          TYPE_COMPARE(actual_t, expected_t); }
    }
};

QTEST_APPLESS_MAIN(TemplateExtractorsTest)

#include "TemplateExtractorsTest.moc"
