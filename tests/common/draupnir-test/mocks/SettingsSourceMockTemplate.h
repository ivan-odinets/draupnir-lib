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

#ifndef SETTINGSSOURCEMOCKTEMPLATE_H
#define SETTINGSSOURCEMOCKTEMPLATE_H

#include "draupnir/settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/settings_registry/concepts/SettingsBundleConcept.h"
#include "draupnir/settings_registry/core/SettingsSourceTemplate.h"
#include "draupnir/settings_registry/core/SettingStorageTemplate.h"
#include "draupnir/settings_registry/serialization/SettingTraitSerializerTemplate.h"
#include "draupnir/utils/type_presence.h"

#include "draupnir-test/mocks/SettingsBackendMockTemplate.h"

namespace Draupnir::Settings
{

/*! @class SettingsSourceMockTemplate draupnir/tests/mocks/SettingsSourceMockTemplate.h
 *  @ingroup TestHelpers
 *  @brief Class to mock @ref Draupnir::Settings::SettingsRegistryTemplate and @ref Draupnir::Settings::SettingsBundleTemplate
 *         instantiations. */

template<Draupnir::Settings::SettingTraitConcept... Traits>
class SettingsSourceMockTemplate :
    public Draupnir::Settings::SettingsSourceTemplate<
        SettingsSourceMockTemplate<Traits...>,
        Traits...
    >
{
    using _Base = Draupnir::Settings::SettingsSourceTemplate<
        SettingsSourceMockTemplate<Traits...>,
        Traits...
    >;

    using MockBackend = SettingsBackendMockTemplate<Traits...>;

    using AbstractSettingsTuple = std::tuple<Draupnir::Settings::SettingStorageTemplate<Traits>...>;

public:
    SettingsSourceMockTemplate() :
        _Base{new MockBackend}
    {}

    ~SettingsSourceMockTemplate() {
        delete this->backend();
    }

    /*! @brief Resets state of the @ref SettingsSourceMockTemplate to the default state. This includes resetting internally
     *         stored instances of the @ref Draupnir::Settings::SettingStorageTemplate instantiations with the default values
     *         of the corresponding `Traits...` traits and writing the same values in the internal backend. */
    void reset() {
        ((_resetImpl<Traits>()), ...);
    }

protected:
    template<class, Draupnir::Settings::SettingTraitConcept...>
    friend class SettingsSourceTemplate;

    template<SettingTraitConcept Trait, class Self>
    draupnir::utils::copy_const_from_t<Self, SettingStorageTemplate<Trait>>* getSettingStorageImpl(this Self&& self) {
        return &std::get<SettingStorageTemplate<Trait>>(self.m_settings);
    }

private:
    std::tuple<SettingStorageTemplate<Traits>...> m_settings;

    template<Draupnir::Settings::SettingTraitConcept Trait>
    void _resetImpl() {
        std::get<SettingStorageTemplate<Trait>>(m_settings).set(Trait::defaultValue());
        Draupnir::Settings::SettingTraitSerializerTemplate<
            typename _Base::Backend, Trait
        >::set(this->backend(), Trait::defaultValue());
    }
};

} // namespace Draupnir::Settings

#endif // SETTINGSSOURCEMOCKTEMPLATE_H
