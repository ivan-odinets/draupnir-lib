/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef DUMMYFILEMANAGERBASE_H
#define DUMMYFILEMANAGERBASE_H

#include <QFileInfo>
#include <QString>
#include <QStringList>

/*! @class DummyFileManagerBase draupnir-test/mocks/DummyFileManagerBase.h
 *  @ingroup TestHelpers
 *  @brief This is a base class for FileManager mocks.
 * @todo Feature: Make some kind of macro to simplify definition of such test methods. */

class DummyFileManagerBase
{
public:
    void reset() {
        hasUnsavedData_value = false;
        hasNothingOpened_value = true;
        closeCurrentFile_callCount = 0;
        currentFileHasName_value = false;
        saveCurrentFile_callCount = 0;
        saveCurrentFileAs_callCount = 0;
        saveCurrentFileAs_callArguments.clear();
        newFile_callCount = 0;
    }

    void openFile(const QFileInfo& fileInfo) {
        m_openFileCalledArgumentsList.append(fileInfo);
        m_openFileCallCount++;
    };

    int openFileCallCount() { return m_openFileCallCount; }
    QFileInfoList openFileCalledArguments() { return m_openFileCalledArgumentsList; }

    void resetOpenFileCounts() {
        m_openFileCallCount = 0;
        m_openFileCalledArgumentsList.clear();
    }

private:
    int m_openFileCallCount = 0;
    QFileInfoList m_openFileCalledArgumentsList;

public:

    bool hasUnsavedData_value;
    bool hasUnsavedData() const { return hasUnsavedData_value; }

    bool hasNothingOpened_value;
    bool hasNothingOpened() const { return hasNothingOpened_value; }

    int closeCurrentFile_callCount = 0;
    void closeCurrentFile() { closeCurrentFile_callCount++;  }

    bool currentFileHasName_value;
    bool currentFileHasName() const { return currentFileHasName_value; }

    int saveCurrentFile_callCount = 0;
    void saveCurrentFile() { saveCurrentFile_callCount++; }

    QStringList saveCurrentFileAs_callArguments;
    int saveCurrentFileAs_callCount = 0;
    void saveCurrentFileAs(const QString& filePath) {
        saveCurrentFileAs_callArguments.append(filePath);
        saveCurrentFileAs_callCount++;
    }

    int newFile_callCount = 0;
    void newFile() { newFile_callCount++; }
};

#endif // DUMMYFILEMANAGERBASE_H
