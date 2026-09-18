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

#ifndef UITESTHELPER_H
#define UITESTHELPER_H

#include <expected>

#include <QAbstractButton>
#include <QApplication>
#include <QDebug>
#include <QInputDialog>
#include <QMessageBox>
#include <QTimer>
#include <QtTest>

/*! @class UiTestHelper draupnir-test/helpers/ui/UiTestHelper.h
 *  @ingroup TestHelpers
 *  @brief Provides helpers for finding and waiting for Qt widgets in UI tests. */

class UiTestHelper
{
public:
    /*! @brief Returns the active modal widget if it matches `Widget`. */
    template<class Widget>
    static Widget* findActiveModalWidget() {
        QWidget* activeModalWidget = QApplication::activeModalWidget();
        if (!activeModalWidget) {
            qDebug() << "QApplication::activeModalWidget() == nullptr";
            return nullptr;
        }

        Widget* maybeOurWidget = qobject_cast<Widget*>(activeModalWidget);
        if (!maybeOurWidget) {
            qDebug() << "QApplication::activeModalWidget()->metaObject()->className() = "
                     << activeModalWidget->metaObject()->className();
        }
        return maybeOurWidget;
    }

    /*! @brief Waits until an active modal widget of type `Widget` appears. */
    template<class Widget>
    static Widget* waitForActiveModalWidget(int timeout = 200) {
        Widget* result = nullptr;

        QTest::qWaitFor([&]() {
            result = findActiveModalWidget<Widget>();
            return result != nullptr;
        }, timeout);

        return result;
    };

    /*! @brief Returns all top-level widgets matching `Widget`. */
    template<class Widget>
    static QList<Widget*> findTopLevelWidgets() {
        const auto rawWidgetList = QApplication::topLevelWidgets();
        QList<Widget*> result;
        for (QWidget* rawWidget : rawWidgetList) {
            Widget* convertedWidegt = qobject_cast<Widget*>(rawWidget);
            if (convertedWidegt)
                result.append(convertedWidegt);
        }
        return result;
    }

    /*! @brief Returns the first visible top-level widget matching `Widget`. */
    template<class Widget>
    static Widget* findFirstTopLevelWidget() {
        for (QWidget* widget : QApplication::topLevelWidgets()) {
            Widget* converted = qobject_cast<Widget*>(widget);
            if (converted && converted->isVisible())
                return converted;
        }

        return nullptr;
    }

    /*! @brief Waits until a visible top-level widget of type `Widget` appears. */
    template<class Widget>
    static Widget* waitForFirstTopLevelWidget(int timeout = 200) {
        Widget* result = nullptr;
        const bool _ = QTest::qWaitFor([&]() {
            result = findFirstTopLevelWidget<Widget>();
            return result != nullptr;
        }, timeout);
        return result;
    }

    /*! @brief Returns the first visible widget matching `Widget`. */
    template<class Widget>
    static Widget* findFirstWidget() {
        for (QWidget* widget : QApplication::allWidgets()) {
            Widget* converted = qobject_cast<Widget*>(widget);
            if (converted && converted->isVisible())
                return converted;
        }

        return nullptr;
    }


    /*! @brief Returns all visible widgets matching @p Widget. */
    template<class Widget>
    static QList<Widget*> findAllWidgets() {
        QList<Widget*> result;
        for (QWidget* widget : QApplication::allWidgets()) {
            Widget* converted = qobject_cast<Widget*>(widget);
            if (converted && converted->isVisible())
                result.append(converted);
        }
        return result;
    }

    // template<class Widget, class Task>
    // static void scheduleForAllWidgets(Task&& task, int delay = 200) {
    //     QTimer::singleShot(delay, [task = std::forward<Task>(task)](){
    //         auto widgetList = QApplication::allWidgets();
    //         if (widgetList.isEmpty()) {
    //             qDebug() << "QApplication::topLevelWidgets() == QWidgetList{}";
    //             QVERIFY(!widgetList.isEmpty());
    //         }
    //         int count = 0;
    //         for (QWidget* widget : widgetList) {
    //             Widget* converted = qobject_cast<Widget*>(widget);
    //             if (converted) {
    //                 task(converted);
    //                 count++;
    //             }
    //         }
    //         QVERIFY(count != 0);
    //     });
    // }
};

#endif // UITESTHELPER_H
