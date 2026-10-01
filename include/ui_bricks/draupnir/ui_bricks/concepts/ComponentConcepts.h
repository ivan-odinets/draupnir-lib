#ifndef COMPONENTCONCEPTS_H
#define COMPONENTCONCEPTS_H

#include <concepts>

class QAction;
class QMainWindow;
class QMenu;
class QMenuBar;
class QSystemTrayIcon;
class QWidget;

#include "draupnir/utils/meta/macro/concept_adapter.h"

namespace Draupnir::Ui
{

/*! @namespace Components draupnir/ui_bricks/concepts/ComponentConcepts.h
 *  @ingroup UiBricks
 *  @brief Contains concepts and related entities describing UI components and their capabilities. */

namespace Components
{

/*! @concept MainWindowConcept draupnir/ui_bricks/concepts/ComponentConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a type is derived from `QMainWindow`.
 *  @tparam Candidate Type to check.
 *
 *  @details Satisfied when `Candidate` derives directly or indirectly from `QMainWindow`. */

template<class Candidate>
concept MainWindowConcept =
    std::is_base_of_v<QMainWindow, Candidate>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(MainWindowConcept, Adapter);

/*! @concept QMenuBarBased draupnir/ui_bricks/concepts/ComponentConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a type is derived from `QMenuBar`.
 *  @tparam Candidate Type to check.
 *
 *  @details Satisfied when `Candidate` derives directly or indirectly from `QMenuBar`. */

template<class Candidate>
concept MenuBarConcept =
    std::is_base_of_v<QMenuBar, Candidate>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(MenuBarConcept, Adapter);

template<class Candidate>
concept MenuConcept =
    std::is_base_of_v<QMenu, Candidate>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(MenuConcept, Adapter);

template<class Candidate>
concept ActionConcept =
    std::is_base_of_v<QAction, Candidate>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(ActionConcept, Adapter);

/*! @concept TrayIconConcept draupnir/ui_bricks/concepts/ComponentConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a type is derived from `QSystemTrayIcon`.
 *  @tparam Candidate Type to check.
 *
 *  @details Satisfied when `Candidate` derives directly or indirectly from `QSystemTrayIcon`. */

template<class Candidate>
concept SystemTrayIconConcept =
    std::is_base_of_v<QSystemTrayIcon, Candidate>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(SystemTrayIconConcept, Adapter);

/*! @concept QWidgetBased draupnir/ui_bricks/concepts/ComponentConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a type is derived from `QWidget`.
 *  @tparam Candidate Type to check.
 *
 *  @details Satisfied when `Candidate` derives directly or indirectly from `QWidget`. */

template<class Candidate>
concept WidgetConcept =
    std::is_base_of_v<QWidget,Candidate>;

DRAUPNIR_DEFINE_CONCEPT_ADAPTER(WidgetConcept, Adapter);

/*! @concept ShowableConcept draupnir/ui_bricks/concepts/ComponentConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether an object provides a `show()` method returning `void`.
 *  @tparam Candidate Type to check. */

template<class Candidate>
concept ShowableConcept =
    requires(Candidate candidate) {
        { candidate.show() } -> std::same_as<void>;
    };

/*! @concept HasSetTrayIconMethod draupnir/ui_bricks/concepts/ComponentConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether an object can accept a tray icon through `setTrayIcon()`.
 *  @tparam Candidate Type whose tray icon setter is checked.
 *  @tparam TrayIcon Tray icon type passed to the setter.
 *
 *  @details Satisfied when `Candidate` provides a templated `setTrayIcon()` method accepting a pointer to `TrayIcon` and returning
 *           `void`. */

template<class Candidate, class TrayIcon>
concept HasSetTrayIconMethod =
    SystemTrayIconConcept<TrayIcon> &&
    requires(Candidate& obj, TrayIcon* trayIcon) {
        { obj.template setTrayIcon<TrayIcon*>(trayIcon) } -> std::same_as<void>;
    };

} // namespace Draupnir::Ui::Components

template<class Candidate>
concept UiElementConcept =
    Components::ActionConcept<Candidate> &&
    Components::MenuConcept<Candidate> &&
    Components::MenuBarConcept<Candidate> &&
    Components::WidgetConcept<Candidate>;

} // namespace Draupnir::Ui

#endif // COMPONENTCONCEPTS_H
