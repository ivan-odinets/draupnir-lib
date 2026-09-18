#ifndef WINDOWUTILS_H
#define WINDOWUTILS_H

#include <QWidget>

namespace Draupnir::Ui
{

/*! @class WindowUtils draupnir/ui_bricks/utils/WindowUtils.h
 *  @ingroup UiBricks
 *  @brief Utility class providing common operations and state classification for top-level widgets.
 *
 *  @details `WindowUtils` provides helpers for determining the display state of a `QWidget`-derived top-level window, activating it,
 *           and restoring it from a minimized or hidden state. */

class WindowUtils
{
public:
    /*! @enum WindowDisplayState
     *  @brief Logical display states used to classify a top-level widget.
     *  @details The state is derived from `isVisible()`, `isMinimized()`, and `isActiveWindow()`. `VisibleInactive` does not distinguish
     *           between a fully visible window and one obscured by other windows. */
    enum WindowDisplayState : uint8_t {
        Hidden,           /*!< Window is not visible. */
        Minimized,        /*!< Window is visible according to Qt but currently minimized. */
        VisibleInactive,  /*!< Window is visible and not minimized, but is not the active window. */
        VisibleActive     /*!< Window is visible, not minimized, and active. */
    };

    /*! @brief Determines the logical display state of a top-level widget.
     *  @tparam Widget `QWidget`-derived window type.
     *  @param window Pointer to the window to inspect.
     *  @return Current logical display state of the window.
     * @pre `window` must not be `nullptr`. */
    template<class Widget>
    [[nodiscard]] static WindowDisplayState windowDisplayState(Widget* window) {
        static_assert(std::is_base_of_v<QWidget, Widget>);
        Q_ASSERT(window);
        if (!window->isVisible())      return WindowDisplayState::Hidden;
        if (window->isMinimized())     return WindowDisplayState::Minimized;
        if (!window->isActiveWindow()) return WindowDisplayState::VisibleInactive;

        return WindowDisplayState::VisibleActive;
    }

    /*! @brief Brings a visible window to the foreground and requests activation.
     *  @tparam Widget `QWidget`-derived window type.
     *  @param window Pointer to the window to activate. */
    template<class Widget>
    static void activate(Widget* window) {
        window->raise();
        window->activateWindow();
    }

    /*! @brief Restores a window to its normal state and requests foreground activation.
     *  @tparam Widget `QWidget`-derived window type.
     *  @param window Pointer to the window to restore.
     *  @details Calls `showNormal()` before raising and activating the window.
     * @todo Optional: Split this method into two methods. */
    template<class Widget>
    static void restore(Widget* window) {
        if (!window->isVisible())
            window->show();

        if (window->isMinimized())
            window->setWindowState(window->windowState() & ~Qt::WindowMinimized);

        window->raise();
        window->activateWindow();
    }
};

} // namespace Draupnir::Ui

#endif // WINDOWUTILS_H
