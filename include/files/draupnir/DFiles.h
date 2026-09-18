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

#ifndef DFILES_H
#define DFILES_H

/*! @file draupnir/DFiles.h
 *  @ingroup Files
 *  @brief Umbrella-header for the @ref Files module. */

// Global
#include "draupnir/DraupnirGlobal.h" // IWYU pragma: keep

#include "draupnir/files/ScopedFileTemplate.h" // IWYU pragma: keep

// Files
#include "draupnir/files/file_types/AbstractJsonFile.h" // IWYU pragma: keep
#include "draupnir/files/file_types/AbstractTextFile.h" // IWYU pragma: keep

// File Managers
#include "draupnir/files/managers/SingleFileManagerTemplate.h" // IWYU pragma: keep

#endif // DFILES_H
