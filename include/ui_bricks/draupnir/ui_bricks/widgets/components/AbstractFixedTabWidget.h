/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef ABSTRACTFIXEDTABWIDGET_H
#define ABSTRACTFIXEDTABWIDGET_H

#include <QTabWidget>

#include <QEvent>

#include "draupnir/utils/meta/type_qualifiers_helpers.h"

namespace Draupnir::Ui
{

/*! @class AbstractFixedTabWidget draupnir/ui_bricks/widgets/components/AbstractFixedTabWidget.h
 *  @ingroup UiBricks
 *  @brief Abstract base class for a widget composed of fixed amount of tabs. Handles tab title retranslation. */

class AbstractFixedTabWidget : public QTabWidget
{
    Q_OBJECT
public:
    /*! @brief Constructs the CentralTabbedWidget and initialzies the base class (`QTabWidget`).
     *  @param parent Optional parent widget. */
    explicit AbstractFixedTabWidget(QWidget* parent = nullptr) :
        QTabWidget{parent}
    {}

    /*! @brief Destructor. Trivial. */
    ~AbstractFixedTabWidget() override = default;

    /*! @brief Returns widget pointer of tab with specified index.
     *  @param index index of widget within tabs
     *  @tparam Widget type of the widget (must match one of TabTrait::widget).
     *  @return Widget pointer.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<class Widget, class Self>
    draupnir::utils::copy_const_from_t<Self,Widget>* widget(this Self&& self, int index) {
        Q_ASSERT_X(index < self.count(), Q_FUNC_INFO , "Provided index should be lower than amount of tabs.");
        using result_t = draupnir::utils::copy_const_from_t<Self,Widget>*;
        Q_ASSERT_X(qobject_cast<result_t>(self.widget(index)), Q_FUNC_INFO, "Widget at provided index does not match the specified type");
        return static_cast<result_t>(self.widget(index));
    }

protected:
    /*! @brief Handles Qt change event of type QEvent::Language change and calls CentralTabbedWidget::_retranslateTabs, which is
     *         implemented within CentralTabbedWidgetTemplate. */
    void changeEvent(QEvent* event) final {
        if (event->type() == QEvent::LanguageChange)
            _retranslateUi();

        QTabWidget::changeEvent(event);
    }

private:
    virtual void _retranslateUi() = 0;
};

} // namespace Draupnir::Ui

#endif // ABSTRACTFIXEDTABWIDGET_H
