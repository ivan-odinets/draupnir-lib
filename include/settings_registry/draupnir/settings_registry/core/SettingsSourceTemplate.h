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

#ifndef SETTINGSSOURCETEMPLATE_H
#define SETTINGSSOURCETEMPLATE_H

#include "draupnir/settings_registry/concepts/SettingsBundleConcept.h"
#include "draupnir/settings_registry/core/SettingStorageTemplate.h"
#include "draupnir/settings_registry/serialization/SettingTraitSerializerTemplate.h"
#include "draupnir/settings_registry/utils/SettingTraitPrinter.h"
#include "draupnir/utils/type_presence.h"
#include "draupnir/utils/type_qualifiers_helpers.h"
#include "draupnir/utils/type_presence.h"

#if defined(DRAUPNIR_SETTINGS_REGISTRY_APPSETTINGS_BACKEND)
    #include "draupnir/settings_registry/core/AppSettings.h"
#elif defined(DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND)
    #include "draupnir/settings_registry/core/AbstractSettingsBackend.h"
#endif // DRAUPNIR_SETTINGS_REGISTRY_APPSETTINGS_BACKEND || DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

namespace Draupnir::Settings
{

template<SettingTraitConcept... Traits>
class SettingsBundleTemplate;

/*! @class SettingsSourceTemplate draupnir/settings_registry/core/SettingsSourceTemplate.h
 *  @brief CRTP base providing common typed access to a set of settings.
 *  @tparam Implementation CRTP implementation type providing access to the SettingStorageTemplate associated with each trait.
 *  @tparam Traits Setting traits exposed by this source.
 *
 *  @details SettingsSourceTemplate implements operations shared by settings-owning and non-owning settings containers, including
 *           typed value access, persistence, change subscriptions, printing, and creation of views based on the @ref
 *           Draupnir::Settings::SettingsBundleTemplate.
 *
 *           The implementation must provide getSettingStorageImpl<Trait>() for every Trait in Traits....
 *
 *           SettingsSourceTemplate does not own the setting storages exposed by the implementation. Storage ownership and
 *           representation are defined by the derived implementation.
 *
 *           The backend pointer stored by SettingsSourceTemplate is also non-owning. The backend must remain valid for all operations
 *           requiring persistence. */

template<class Implementation, Draupnir::Settings::SettingTraitConcept... Traits>
class SettingsSourceTemplate
{
public:
#if defined(DRAUPNIR_SETTINGS_REGISTRY_QSETTINGS_BACKEND)
    using Backend = QSettings;
#elif defined(DRAUPNIR_SETTINGS_REGISTRY_APPSETTINGS_BACKEND)
    using Backend = AppSettings;
#elif defined(DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND)
    using Backend = AbstractSettingsBackend;
#else
    #error("Settings backend not specified. Either DRAUPNIR_SETTINGS_REGISTRY_QSETTINGS_BACKEND or DRAUPNIR_SETTINGS_REGISTRY_APPSETTINGS_BACKEND or "\
           "DRAUPNIR_SETTINGS_USE_CUSTOM macro must be defined.")
#endif // DRAUPNIR_SETTINGS_REGISTRY_QSETTINGS_BACKEND ||
       // DRAUPNIR_SETTINGS_REGISTRY_APPSETTINGS_BACKEND ||
       // DRAUPNIR_SETTINGS_REGISTRY_CUSTOM_BACKEND

    /*! @brief Returns amount of individual traits within this source. */
    [[nodiscard]] static constexpr std::size_t traitCount() { return sizeof...(Traits); }

    /*! @brief Checks at compile time whether this settings source contains the given trait.
     *  @tparam Trait A trait to check.
     *  @return true If Trait is in Traits... and false Otherwise */
    template<SettingTraitConcept Trait>
    [[nodiscard]] static constexpr bool contains() { return draupnir::utils::is_one_of_v<Trait, Traits...>; }

    /*! @brief Returns whether this settings source contains no setting traits. */
    [[nodiscard]] static constexpr bool isEmpty() { return sizeof...(Traits) == 0; }

    /*! @brief Compile-time check: can this bundle be fully populated from the given SettingsSource?
     *  @tparam SettingsSource A source type to check against.
     *  @return true if all Traits... in this bundle are present in the source type, false otherwise.
     * @todo Important: As other `loadSettings`-related methods this needs to be standartized. */
    template<class SettingsSource>
    [[nodiscard]] static constexpr bool canBeFullyPopulatedFrom() {
        return (SettingsSource::template contains<Traits>() && ...);
    }

    /*! @brief Checks whether this settings source is fully usable.
     *  @return true if a backend is bound and storage is available for every trait; false otherwise. */
    [[nodiscard]] bool isValid() const {
        return (p_backend != nullptr) && ((getSettingStorage<Traits>() != nullptr) && ...);
    }

    /*! @brief Checks whether the bundle has been bound to backend.
     *  @return true if backend pointer is not nullptr, false otherwise. */
    [[nodiscard]] bool hasBackend() const { return p_backend != nullptr; }

    /*! @brief Returns the non-owning backend associated with this settings source.
     *  @return Pointer to the configured backend, or nullptr if no backend is bound.
     * @note Constness of the returned backend is propagated from the source object.
     * @warning The SettingsSourceTemplate does not own the backend. Its lifetime must cover all operations performed through
     *          this source. */
    template<class Self>
    [[nodiscard]] draupnir::utils::copy_const_from_t<Self, Backend>* backend(this Self&& self) { return self.p_backend; }

    /*! @brief Prints all settings in the bundle to an arbitrary output stream-like object.
     *  @tparam Output Stream-like type that supports `operator<<` for the emitted pieces.
     *  @param output  Output sink (e.g. `QDebug` from `qDebug()/qInfo()`).
     * @note The output object must support chaining via `operator<<`.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    void printTo(class Output&& output) const {
        Q_ASSERT_X(isValid(), Q_FUNC_INFO, "Settings source is not valid.");

        (SettingTraitPrinter<Traits>::template print<Output>(std::forward<Output>(output), get<Traits>()), ... );
    }

    /*! @brief Creates a non-owning bundle view over a subset of this source's settings.
     *  @tparam Bundle Target SettingsBundleTemplate-compatible type.
     *  @return Bundle referring to the selected setting storages and sharing this source's backend.
     * @note Bundle must be fully populatable from this settings source. This is checked at compile time.
     * @note The returned bundle does not own either the backend or the setting storages. Their lifetimes must exceed the lifetime
     *       of all operations performed through the returned bundle.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<SettingsBundleConcept Bundle>
    [[nodiscard]] Bundle getSettingsBundle() {
        static_assert(Bundle::template canBeFullyPopulatedFrom<SettingsSourceTemplate<Implementation, Traits...>>(),
            "Requested Bundle cannot be fully populated from this settings source.");
        Q_ASSERT_X(isValid(), Q_FUNC_INFO, "Settings source is not valid.");

        Bundle result{p_backend};
        ([&] { if constexpr (Bundle::template contains<Traits>()) result.registerSetting(getSettingStorage<Traits>()); }(), ... );
        return result;
    }

    /*! @brief Shortcut to get a SettingsBundle for a specific subset of traits. Equivalent to
     *         getSettingsBundle<SettingsBundle<SubsetOfTraits...>>().
     *  @tparam SubsetOfTraits One or more traits that exist within this bundle.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<SettingTraitConcept... SubsetOfTraits>
    [[nodiscard]] SettingsBundleTemplate<SubsetOfTraits...> getSettingsBundleForTraits() {
        return getSettingsBundle<SettingsBundleTemplate<SubsetOfTraits...>>();
    };

    /*! @brief Returns the current value associated with a specific setting trait.
     *  @tparam Trait Trait whose value should be retrieved. Must belong to this bundle.
     *  @return In single-thread mode, returns a const reference to the value stored by the corresponding @ref Draupnir::Settings::SettingStorageTemplate.
     *          In multithread mode, returns a copy of the value.
     * @note The return type follows the access semantics of @ref Draupnir::Settings::SettingStorageTemplate<Trait>::get().
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<SettingTraitConcept Trait>
    [[nodiscard]] auto get() const -> decltype(std::declval<SettingStorageTemplate<Trait>*>()->get()) {
        static_assert(contains<Trait>(), "Specified Trait is not a member of Traits... pack.");
        Q_ASSERT_X(isValid(), Q_FUNC_INFO, "Settings source is not valid.");

        return getSettingStorage<Trait>()->get();
    }

    /*! @brief Updates and persists the value associated with a setting trait.
     *  @tparam Trait Must be one of the traits in the bundle.
     *  @param value New value to store.
     * @note The in-memory update and backend write are separate operations and do not provide transactional atomicity. The
     *       corresponding SettingStorageTemplate is updated first, after which the serialized value is written to the configured
     *       backend.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<SettingTraitConcept Trait>
    void set(const typename Trait::Value& value) {
        static_assert(contains<Trait>(), "Specified Trait is not a member of Traits... pack.");
        Q_ASSERT_X(isValid(), Q_FUNC_INFO, "Settings source is not valid.");

        getSettingStorage<Trait>()->set(value);
        SettingTraitSerializerTemplate<Backend, Trait>::set(p_backend, value);
    }

    /*! @brief Registers a callback invoked when the specified setting changes.
     *  @tparam Trait Setting trait to observe. Must belong to this bundle.
     *  @tparam F Callable type invocable with the current Trait::Value.
     *  @param callable Callable to invoke after the setting value changes.
     *  @return Qt connection representing the registered subscription.
     *  @details The callback is connected without a QObject context and therefore executes in the thread that emits the underlying
     *           valueChanged signal. The callable is stored by value in the connection.
     * @warning Objects captured by the callable are not lifetime-managed by Qt. The caller must ensure that such objects remain valid
     *          for as long as the connection may be invoked, or explicitly disconnect it.
     * @todo Question: Maybe add some optional lifetime context?
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<SettingTraitConcept Trait, class F>
        requires std::invocable<F&, decltype(std::declval<const SettingStorageTemplate<Trait>&>().get())>
    QMetaObject::Connection onChanged(F&& callable) {
        static_assert(contains<Trait>(), "Specified Trait is not a member of Traits... pack.");
        Q_ASSERT_X(isValid(), Q_FUNC_INFO, "Settings source is not valid.");

        auto* storage = this->template getSettingStorage<Trait>();
        return QObject::connect(
            storage,
            &SettingStorageTemplateBase::valueChanged,
            [storage, callable = std::forward<F>(callable)]() { callable(storage->get()); }
        );
    }

    /*! @brief Connects setting changes to a QObject member function.
     *  @tparam Trait Setting trait to observe. Must belong to this bundle.
     *  @tparam Target QObject-derived receiver type.
     *  @tparam Arg Receiver argument type compatible with Trait::Value.
     *  @param receiver QObject receiving change notifications.
     *  @param method Member function invoked with the current setting value.
     *  @return Qt connection representing the registered subscription.
     *  @details The receiver is used as the QObject connection context. Qt therefore disconnects the connection automatically
     *           when the receiver is destroyed and applies the usual AutoConnection thread semantics.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    template<SettingTraitConcept Trait, class Target, class Method>
    QMetaObject::Connection onChanged(Target* receiver, Method method) requires(
            std::derived_from<Target, QObject> &&
            std::invocable<Method, Target*, typename Trait::Value>
    ) {
        static_assert(contains<Trait>(), "Specified Trait is not a member of Traits... pack.");
        Q_ASSERT_X(isValid(), Q_FUNC_INFO, "Settings source is not valid.");
        Q_ASSERT_X(receiver, Q_FUNC_INFO, "Receiver must not be nullptr.");

        auto* storage = this->template getSettingStorage<Trait>();
        return QObject::connect(
            storage,
            &SettingStorageTemplateBase::valueChanged,
            receiver,
            [storage, receiver, method]() { (receiver->*method)(storage->get()); }
        );
    }

protected:
    explicit SettingsSourceTemplate(Backend* backend = nullptr) :
        p_backend{backend}
    {}

    template<Draupnir::Settings::SettingTraitConcept Trait, class Self>
    draupnir::utils::copy_const_from_t<Self, SettingStorageTemplate<Trait>>* getSettingStorage(this Self&& self) {
        return static_cast<draupnir::utils::copy_const_from_t<Self, Implementation>*>(&self)->template getSettingStorageImpl<Trait>();
    }

private:
    Backend* p_backend = nullptr;
};

} // namespace Draupnir::Settings

#endif // SETTINGSSOURCETEMPLATE_H
