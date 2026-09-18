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

#ifndef FILETESTHELPERS_H
#define FILETESTHELPERS_H

#include <expected>

#include <QDebug>
#include <QTemporaryDir>


/*! @class FileTestHelper draupnir-test/helpers/FileTestHelper.h
 *  @ingroup Tests
 *  @brief Static helper class for testing file-related classes and methods. */

class FileTestHelper
{
public:
    static constexpr auto allReadWrite =
        QFileDevice::ReadUser  | QFileDevice::WriteUser |
        QFileDevice::ReadGroup | QFileDevice::WriteGroup |
        QFileDevice::ReadOther | QFileDevice::WriteOther;

    static std::expected<std::reference_wrapper<QTemporaryDir>, QString> tempDir() {
        static QTemporaryDir dir;
        return dir.isValid() ?
            std::expected<std::reference_wrapper<QTemporaryDir>, QString>(dir) :
            std::unexpected<QString>(QString(""));
    }

    static std::expected<QString, QString> getTempFilePath(const QString& fileName) {
        return (tempDir()) ?
            std::expected<QString, QString>(tempDir().value().get().filePath(fileName)) :
            std::unexpected<QString>(tempDir().error());
    }

    static std::expected<QString, QString> createTempFile(const QString& name, const QByteArray& data = QByteArray{}, QFileDevice::Permissions permissions = allReadWrite) {
        auto maybePath = getTempFilePath(name);
        if (!maybePath.has_value())
            return std::unexpected<QString>(maybePath.error());

        const QString path = maybePath.value();
        QFile file{path};
        if (!file.open(QIODevice::WriteOnly)) {
            return std::unexpected<QString>(QString("Error opening file: %1 for writing. Error: %2")
                .arg(path).arg(file.errorString()));
        }

        if (!data.isEmpty()) {
            const qint64 bytesWritten = file.write(data);
            if (bytesWritten != data.size()) {
                return std::unexpected<QString>(QString("Amount of bytes written: %1. But it should be: ")
                    .arg(bytesWritten).arg(data.size()));
            }
        }

        if (!file.setPermissions(permissions)) {
        return std::unexpected<QString>(QString("Error setting permissions for: %1. Reason: %2")
            .arg(path).arg(file.errorString()));
        };
        return (QFile::exists(path)) ?
            std::expected<QString, QString>(path) :
            std::unexpected<QString>(QString("File %1 is not existing, although it should exist").arg(path));

    };

    static std::expected<QString, QString> createTempDirectory(const QString& directoryName, QFileDevice::Permissions permissions = allReadWrite) {
        const QString resultingPath = tempDir().value().get().filePath(directoryName);
        if (!QDir{}.mkpath(resultingPath))
            return std::unexpected<QString>(QString("Can not create directory: %1").arg(resultingPath));

        return (QFile::setPermissions(resultingPath, permissions)) ?
            std::expected<QString, QString>(resultingPath) :
            std::unexpected<QString>(QString("Can not set permissions for: %1").arg(resultingPath));
    }

    static std::expected<QByteArray, QString> tempFileData(const QString& filePath) {
        QFile file{filePath};
        if (!file.open(QIODevice::ReadOnly))
            return std::unexpected<QString>(QString("Error opening file: %1 for reading. Error: %2")
                .arg(filePath).arg(file.errorString()));
        return std::expected<QByteArray, QString>(file.readAll());
    };
};

#endif // FILETESTHELPERS_H
