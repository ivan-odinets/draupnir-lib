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

#ifndef FEATUREBASE_H
#define FEATUREBASE_H

class QCloseEvent;
class QEvent;

namespace Draupnir::Ui::Features
{

/*! @class FeatureBase draupnir/ui_bricks/features/FeatureBase.h
 *  @ingroup UiBricks
 *  @brief Base class defining the common processing protocol for UI features.
 *
 *  @details `FeatureBase` provides the result type used by feature hooks to control further hook processing. Feature implementations
 *           may return @ref Continue to allow subsequent features or default handling to proceed, or @ref Intercepted to indicate that
 *           the hook has been handled and further processing should stop. */

class FeatureBase
{
public:
    /*! @enum HookResult
     *  @brief Result returned by interceptable feature hooks. */
    enum HookResult : bool {
        Continue = false,   /*!< Continue processing subsequent features and, if none intercept, the default handler. */
        Intercepted = true  /*!< Stop further feature processing and skip the default handler. */
    };
};

} // namespace Draupnir::Ui::Features

#endif // FEATUREBASE_H
