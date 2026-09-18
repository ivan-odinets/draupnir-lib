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

#ifndef VIEWMANAGERTEMPLATE_H
#define VIEWMANAGERTEMPLATE_H

#include <QApplication>
#include <QSystemTrayIcon>

#include "draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h"
#include "draupnir/settings_registry/concepts/SettingsSourceConcepts.h"
#include "draupnir/settings_registry/utils/SettingsTraitsConcatenator.h"
#include "draupnir/ui_bricks/concepts/ComponentConcepts.h"
#include "draupnir/ui_bricks/traits/settings/view_manager/StartWithTrayOnlySettingTrait.h"
#include "draupnir/ui_bricks/utils/WindowUtils.h"
#include "draupnir/utils/type_list.h"
#include "draupnir/utils/type_extractors.h"

namespace Draupnir::Ui
{

/*! @class ViewManagerTemplate draupnir/ui_bricks/core/ViewManagerTemplate.h
 *  @ingroup UiBricks
 *  @brief Manages the primary application window and system tray icon.
 *  @tparam Args Unordered compile-time configuration arguments describing UI elements managed by the ViewManager.
 *
 *  @details `ViewManagerTemplate` provides centralized ownership and coordination of the application's primary UI elements.
 *           The supplied `Args...` are parsed at compile time according to their supported UI concepts rather than by their
 *           position in the parameter pack.
 *
 *           The current implementation requires exactly:
 *           - one type satisfying @ref MainWindowConcept;
 *           - one type satisfying @ref TrayIconConcept.
 *
 *           The main window and tray icon may either be created automatically via `createUi()` or registered externally.
 *           Registered objects are owned by the ViewManager and deleted during its destruction.
 *
 *           The ViewManager also manages UI-related settings, including the main-window startup visibility, and coordinates
 *           interactions between the main window and tray icon.
 *
 * @note The variadic and order-independent `Args...` interface is intentionally more general than required by the current
 *       two-element implementation. It is reserved as an extension point for supporting additional UI element roles and
 *       configuration traits in the future, such as splash screens or multi-window configurations, without changing the
 *       public template interface. */

template<class... Args>
class ViewManagerTemplate
{
    // Lets check if we have at least something in Args...
    static_assert(sizeof...(Args) > 0);

    // By now - we require MainWindow AND TrayIcon. See the note within the docs
    static_assert(sizeof...(Args) == 2);

    // Extract MainWindow, which must be provided
    using MainWindow = draupnir::utils::get_first_if_or_void_t<
        Draupnir::Ui::Components::MainWindowConceptAdapter, Args...
    >;
    static_assert(Draupnir::Ui::Components::MainWindowConcept<MainWindow>);

    // Extract possible TrayIcon, which is mandatory for now but may become optional in future
    using MaybeTrayIcon = draupnir::utils::get_first_if_or_void_t<
        Draupnir::Ui::Components::SystemTrayIconConceptAdapter, Args...
    >;
    // By now - we require TrayIcon to be present.
    static_assert(Draupnir::Ui::Components::SystemTrayIconConcept<MaybeTrayIcon>);

    // For now we store pointers to Ui elements in the tuple. This may change in the future, as well. But for now - lets use
    // std::tuple.
    using ElementsTuple = draupnir::utils::type_list<
        MainWindow, MaybeTrayIcon
    >
    ::template remove_if_t<std::is_void>
    ::template transform_t<std::add_pointer_t>
    ::template convert_to_t<std::tuple>;

    // Lets form internal SettingsBundle, which will be used by this ViewManager
    using _InternalSettingsBundle = draupnir::utils::type_list<>
        ::append_if_t<!std::is_void_v<MaybeTrayIcon>, Draupnir::Ui::Settings::ViewManager::StartWithTrayOnlySettingTrait>
    ::template convert_to_t<Draupnir::Settings::SettingsBundleTemplate>;

    // And finally, when everything is parsed - lets define some convenience variables
    static inline constexpr bool _hasTrayIcon = !std::is_void_v<MaybeTrayIcon>;

public:
    // No copying / moving of ViewManagerTemplate
    Q_DISABLE_COPY_MOVE(ViewManagerTemplate)

    /*! @brief Aggregated settings bundle required by the ViewManager and its managed UI elements.
     *  @details Combines settings used internally by `ViewManagerTemplate` with settings exposed by the managed main window.
     *           The resulting bundle represents the complete set of settings required by the current ViewManager configuration. */
    using SettingsBundle = typename Draupnir::Settings::SettingsTraitsConcatenator<
        _InternalSettingsBundle,
        MainWindow,
        MaybeTrayIcon
    >::toSettingsBundle;

    /*! @brief Constructs an empty ViewManagerTemplate with null-initialized elements. */
    ViewManagerTemplate() :
        m_elementsTuple{}
    {}

    /*! @brief Destructor. Cleans up created UI elements (if any). */
    ~ViewManagerTemplate() {
        std::apply([](auto elements...){
            delete elements;
        }, m_elementsTuple);
    }

    /*! @brief Loads settings required by the ViewManager and managed UI elements.
     *  @tparam SettingsSource Settings source type used to populate the required settings bundles. The source must be
     *          capable of fully populating @ref SettingsBundle.
     *  @param settings Pointer to the settings source instance.
     *  @details Loads settings used internally by `ViewManagerTemplate` and forwards the same settings source to managed
     *           UI elements that satisfy @ref Draupnir::Settings::CanLoadSettingsFrom.
     *
     *           Internal settings are loaded at most once. The method must be called before UI functionality that depends
     *           on persisted settings, such as `showUi()`.
     *  @pre `settings` must not be `nullptr`.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<Draupnir::Settings::SettingsSourceConcept SettingsSource>
    void loadSettings(SettingsSource* settings) requires(!SettingsBundle::isEmpty()) {
        static_assert(SettingsBundle::template canBeFullyPopulatedFrom<SettingsSource>(),
            "Provided SettingsSource can not populate the SettingsBundle required by this ViewManager.");

        Q_ASSERT(settings);

        if constexpr (!_InternalSettingsBundle::isEmpty()) {
            Q_ASSERT(!m_settings.isValid());
            m_settings = settings->template getSettingsBundle<_InternalSettingsBundle>();
        }

        // And lets load all of the internal settings...
        std::apply(
            [settings](auto*... elements) { (
                [&]<class Element>(Element* element) {
                    Q_ASSERT(element);
                    if constexpr (Draupnir::Settings::Availability::HasLoadableSettings<Element>)
                        element->template loadSettings<SettingsSource>(settings);
                }(elements), ...);
            },
            m_elementsTuple
        );
    }

    /*! @brief Sets whether the main window should start hidden and updates the corresponding persistent setting.
     *  @param state If `true`, the main window will remain hidden when the UI is initially shown.
     * @note Must be called after `loadSettings()`.
     * @todo Feature: Allow choosing behaviour for handling invalid usage: Q_ASSERT / UB / fallback, for example via
     *       `DRAUPNIR_ENABLE_SAFE_RELEASE`. */
    void setStartHidden(bool state) requires(_hasTrayIcon) {
        Q_ASSERT_X(m_settings.isValid(), Q_FUNC_INFO, "This method must be called after ViewManagerTemplate::loadSettings method.");
        if (startHidden() == state)
            return;

        m_settings.template set<Draupnir::Ui::Settings::ViewManager::StartWithTrayOnlySettingTrait>(state);
    }

    /*! @brief Checks whether the main window should remain hidden when the UI is initially shown.
     *  @return `true` if the main window should start hidden; otherwise `false`.
     * @note Must be called after `loadSettings()`.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    bool startHidden() const requires(_hasTrayIcon) {
        Q_ASSERT_X(m_settings.isValid(), Q_FUNC_INFO, "This method must be called after ViewManagerTemplate::loadSettings().");
        return m_settings.template get<Draupnir::Ui::Settings::ViewManager::StartWithTrayOnlySettingTrait>();
    }

    /*! @brief Creates and registers the UI elements managed by this ViewManager.
     *  @details Creates default-constructed instances of the configured main window and tray icon and stores ownership
     *           of both objects within the ViewManager. If the main window satisfies @ref CanSetTrayIcon for the configured
     *           tray icon type, the created tray icon is also passed to the main window via `setTrayIcon()`.
     *
     *           This method must be called at most once and is mutually exclusive with manual UI element registration via
     *           `registerMainWindow()` and `registerTrayIcon()`.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    void createUi() {
        Q_ASSERT_X(!mainWindow(), Q_FUNC_INFO,
                   "ViewManagerTemplate::createUi() and registerMainWindow() are mutually exclusive and may only be used once.");
        Q_ASSERT_X(!trayIcon(),
                   Q_FUNC_INFO, "ViewManagerTemplate::createUi() and registerTrayIcon() are mutually exclusive and may only be used once.");

        std::get<MainWindow*>(m_elementsTuple) = new MainWindow{};
        std::get<MaybeTrayIcon*>(m_elementsTuple) = new MaybeTrayIcon;

        if constexpr (Draupnir::Ui::Components::HasSetTrayIconMethod<MainWindow, MaybeTrayIcon>)
            std::get<MainWindow*>(m_elementsTuple)->setTrayIcon(std::get<MaybeTrayIcon*>(m_elementsTuple));
    }

    /*! @brief Registers an externally created main window instance.
     *  @param newWindow Pointer to the main window instance to register.
     *  @details The registered window becomes owned by `ViewManagerTemplate` and will be deleted in its destructor.
     *           The window must not already have a parent.
     * @note Must be called exactly once, and only if `createUi()` was not used.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    void registerMainWindow(MainWindow* newWindow) {
        Q_ASSERT(newWindow);
        Q_ASSERT(!mainWindow());
        Q_ASSERT(newWindow->parent() == nullptr);

        std::get<MainWindow*>(m_elementsTuple) = newWindow;
    }

    /*! @brief Registers an externally created tray icon instance.
     *  @param newTrayIcon Pointer to the tray icon instance to register.
     *  @details The registered tray icon becomes owned by `ViewManagerTemplate` and will be deleted in its destructor. The tray
     *           icon must not already have a parent.
     * @note Must be called exactly once, and only if `createUi()` was not used.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    void registerTrayIcon(MaybeTrayIcon* newTrayIcon) requires(_hasTrayIcon) {
        Q_ASSERT(newTrayIcon);
        Q_ASSERT(!trayIcon());
        Q_ASSERT(newTrayIcon->parent() == nullptr);

        std::get<MaybeTrayIcon*>(m_elementsTuple) = newTrayIcon;
    }

    /*! @brief Shows the managed UI according to the currently loaded settings.
     *  @details Connects tray icon activation handling, shows the tray icon, and shows the main window unless
     *           @ref startHidden returns `true`.
     * @pre `mainWindow()` and `trayIcon()` must return valid registered UI elements.
     * @pre `loadSettings()` must have been called before this method.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro.
     * @todo Feature: Add detection of double calling of this method. */
    void showUi() requires(_hasTrayIcon) {
        Q_ASSERT(mainWindow());
        Q_ASSERT(trayIcon());
        Q_ASSERT(m_settings.isValid());

        QObject::connect(trayIcon(), &QSystemTrayIcon::activated,
            [this](QSystemTrayIcon::ActivationReason reason) { this->_onTrayIconActivated(reason); }
        );

        // If the tray icon is still visible, after main window closed - application is still running
        // Hide the tray - kill the app
        QObject::connect(qApp, &QApplication::lastWindowClosed, trayIcon(),
            [this]() { trayIcon()->hide(); }
        );


        trayIcon()->show();

        if (!startHidden()) {
            mainWindow()->show();
        }
    }

    /*! @brief Returns the managed UI element of the specified type.
     *  @tparam Element Type of the UI element to retrieve.
     *  @tparam Self Deduced object type used to propagate constness to the returned pointer.
     *  @return Pointer to the requested UI element, or `nullptr` if the element has not been registered or created.
     * @note `Element` must correspond to one of the UI element types stored by this ViewManager configuration. */
    template<class Element, class Self>
    draupnir::utils::copy_const_from_t<Self, Element>* getElement(this Self&& self) {
        return std::get<Element*>(self.m_elementsTuple);
    }

    /*! @brief Returns the managed main window instance.
     *  @tparam Self Deduced object type used to propagate constness to the returned pointer.
     *  @return Pointer to the configured main window, or `nullptr` if it has not been registered or created. */
    template<class Self>
    draupnir::utils::copy_const_from_t<Self, MainWindow>* mainWindow(this Self&& self) {
        return std::get<MainWindow*>(self.m_elementsTuple);
    }

    /*! @brief Returns the managed tray icon instance.
     *  @tparam Self Deduced object type used to propagate constness to the returned pointer.
     *  @return Pointer to the configured tray icon, or `nullptr` if it has not been registered or created. */
    template<class Self> requires(_hasTrayIcon)
    draupnir::utils::copy_const_from_t<Self, MaybeTrayIcon>* trayIcon(this Self&& self) {
        return std::get<MaybeTrayIcon*>(self.m_elementsTuple);
    }

private:
    [[no_unique_address]] _InternalSettingsBundle m_settings;
    ElementsTuple m_elementsTuple;

    void _onTrayIconActivated(QSystemTrayIcon::ActivationReason reason) requires(_hasTrayIcon) {
        switch (reason) {
        case QSystemTrayIcon::Trigger:
        case QSystemTrayIcon::DoubleClick:
        case QSystemTrayIcon::MiddleClick:
            break;
        default:
            return;
        }

        auto* window = this->mainWindow();
        Q_ASSERT(window);
        auto state = WindowUtils::windowDisplayState(window);

        switch (state) {
        case WindowUtils::Minimized:
        case WindowUtils::Hidden:
            WindowUtils::restore(window);
            break;
        case WindowUtils::VisibleInactive:
            WindowUtils::activate(window);
            break;
        case WindowUtils::VisibleActive:
            window->showMinimized();
            break;
        }
    }
};

} // namespace Draupnir::Ui

#endif // VIEWMANAGERTEMPLATE_H
