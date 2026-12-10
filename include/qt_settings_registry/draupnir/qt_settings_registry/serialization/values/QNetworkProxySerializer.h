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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QNETWORKPROXYSERIALIZER_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QNETWORKPROXYSERIALIZER_H

#include <expected>

#include <QNetworkProxy>
#include <QUrl>

#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"
#include "draupnir/qt_settings_registry/utils/ValueTokenMappingTemplate.h"

namespace Draupnir::Settings
{

/*! @class ValueSerializerTemplate<QNetworkProxy> draupnir/qt_settings_registry/serialization/values/QNetworkProxySerializer.h
 *  @ingroup QtSettingsRegistry
 *  @brief Serializes `QNetworkProxy` values using their string representations.
 *
 *  @details The following proxy types and corresponding string representations are supported:
 *
 *           | Proxy type                      | String representation    |
 *           |---------------------------------|--------------------------|
 *           | QNetworkProxy::NoProxy          | Empty string             |
 *           | QNetworkProxy::DefaultProxy     | default                  |
 *           | QNetworkProxy::Socks5Proxy      | socks5://host:port       |
 *           | QNetworkProxy::HttpProxy        | http://host:port         |
 *           | QNetworkProxy::HttpCachingProxy | http-caching://host:port |
 *           | QNetworkProxy::FtpCachingProxy  | ftp-caching://host:port  |
 *
 *           URL-based representations may additionally contain authentication credentials: `http://user:password@host:port`
 *
 *           `QUrl` is used for parsing, formatting and percent-encoding of URL components. Hostnames, IPv4 and IPv6 addresses
 *           are supported according to the rules implemented by `QUrl`.
 *
 *           URL-based representations require a non-empty hostname and an explicit port in the range [1, 65535]. URL paths,
 *           queries and fragments are not supported.
 *
 *           Deserialization errors are returned through `std::expected<QNetworkProxy, QString>`. Diagnostic messages generated
 *           by this serializer do not include the provided input value.
 *
 * @note Custom proxy capabilities are not preserved during serialization. Deserialized proxy objects use the default
 *       capabilities associated with their respective proxy types.
 * @note For `QNetworkProxy::NoProxy` and `QNetworkProxy::DefaultProxy`, only the proxy type is preserved. All other properties
 *       of these proxy objects are ignored.
 * @note The textual representation of hostnames and IP addresses may be normalized during serialization and deserialization.
 * @warning Authentication credentials are serialized without encryption. Percent-encoding does not provide confidentiality.
 *          Serialized proxy configurations containing authentication credentials must be treated as sensitive data. */


template<>
class ValueSerializerTemplate<QNetworkProxy>
{
private:
    /*! @brief Mapping between supported URL-based proxy types and their corresponding protocol tokens.
     *  @details Provides bidirectional conversion between `QNetworkProxy::ProxyType` values and their corresponding URL scheme
     *           tokens.
     *
     *           `QNetworkProxy::NoProxy` and `QNetworkProxy::DefaultProxy` are not included in this mapping, as they have dedicated
     *           string representations. */
    using ProxyTypeSerializer = ValueTokenMappingTemplate<
        ValueTokenEntryTemplate<QNetworkProxy::Socks5Proxy,      "socks5">,
        ValueTokenEntryTemplate<QNetworkProxy::HttpProxy,        "http">,
        ValueTokenEntryTemplate<QNetworkProxy::HttpCachingProxy, "http-caching">,
        ValueTokenEntryTemplate<QNetworkProxy::FtpCachingProxy,  "ftp-caching">
    >;

    /*! @brief Returns a comma-separated list of supported proxy protocol tokens.
     *  @return Constant reference to the string containing supported protocol tokens.
     *  @details The returned string is generated from @ref ProxyTypeSerializer and is intended for use in diagnostic messages. */
    [[nodiscard]] static const QString& supportedProxyProtocols() {
        static const QString supportedProxyProtocols(ProxyTypeSerializer::supportedTokenStrings().join(','));
        return supportedProxyProtocols;
    }

public:
    /*! @brief Returns the string representation of `QNetworkProxy::DefaultProxy`.
     *  @return Constant reference to the string containing the default proxy token.
     *  @details The returned token is used during serialization and deserialization of proxy objects of type `QNetworkProxy::DefaultProxy`. */
    [[nodiscard]] static const QString& defaultProxyString() {
        static const QString defaultProxyString("default");
        return defaultProxyString;
    }

    /*! @brief Returns a human-readable description of supported proxy string representations.
     *  @return Constant reference to the string describing the expected input format.
     *  @details The description includes the empty string representation, the default proxy token and the URL-based representation
     *           with optional authentication credentials.
     *
     *           The default proxy token and supported protocol tokens are obtained from @ref defaultProxyString() and @ref ProxyTypeSerializer
     *           respectively.
     *
     *           The returned string is intended for use in diagnostic messages, user interface hints and other descriptions of the expected
     *           input format. */
    [[nodiscard]] static const QString& expectedRepresentation() {
        static const QString expected = QString("an empty string, '%1' or '<%2>://[<user>[:<password>]@]<host>:<port>'")
            .arg(defaultProxyString(), ProxyTypeSerializer::supportedTokenStrings().join('|'));
        return expected;
    }

    /*! @brief Checks whether the provided string represents a supported proxy configuration.
     *  @param input String to validate.
     *  @return True if the string can be successfully deserialized; false otherwise.
     *  @details Validation is performed using @ref fromString(), ensuring consistency between validation and deserialization rules.
     *
     *           An empty string and the default proxy token are considered valid representations.
     *
     * @note This method validates only the string representation of a proxy configuration. It does not verify proxy server availability,
     *       hostname resolution or authentication credentials. */
    [[nodiscard]] static bool isValidProxyString(const QString& input) {
        return fromString(input).has_value();
    }

    /*! @brief Deserializes a `QNetworkProxy` from a string stored in `QVariant`.
     *  @param value Variant expected to contain a `QString` representing a proxy configuration.
     *  @return `std::expected` containing the deserialized `QNetworkProxy` on success, or a diagnostic error when the variant does not
     *          contain a `QString` or its contents are not a valid proxy representation.
     *  @details Only variants containing a `QString` are accepted. Conversion from other `QVariant` value types is not performed.
     *
     *           The contained string is deserialized using @ref fromString(). */
    [[nodiscard]] static std::expected<QNetworkProxy, QString> fromVariant(const QVariant& value) {
        if (value.userType() == qMetaTypeId<QNetworkProxy>())
            return value.value<QNetworkProxy>();
        if (value.userType() != QMetaType::QString)
            return std::unexpected<QString>(QObject::tr("Expected a QString value"));
        return fromString(value.toString());
    }

    /*! @brief Deserializes a `QNetworkProxy` from its string representation.
     *  @param inputString String containing the proxy configuration.
     *  @return `std::expected` containing the deserialized `QNetworkProxy` on success, or a diagnostic error when the provided string
     *           is not a valid proxy representation.
     *  @details An empty string is deserialized as `QNetworkProxy::NoProxy`, while the token returned by @ref defaultProxyString() is
     *           deserialized as `QNetworkProxy::DefaultProxy`.
     *
     *           Other representations are parsed as URLs using `QUrl::StrictMode`.
     *
     *           Deserialization fails when:
     *           - the provided string is not a valid URL;
     *           - the hostname is missing;
     *           - the URL contains a non-empty path, a query or a fragment;
     *           - the port is missing or is outside the range [1, 65535];
     *           - the URL scheme does not correspond to a supported proxy type.
     *
     *           Authentication credentials, if present, are extracted using `QUrl::FullyDecoded`.
     *
     *           The resulting proxy object uses the default capabilities associated with its proxy type.
     *
     * @note Diagnostic messages generated by this method do not include the provided input string
     *       to avoid exposing authentication credentials. */
    [[nodiscard]] static std::expected<QNetworkProxy, QString> fromString(const QString& inputString) {
        if (inputString.isEmpty())
            return QNetworkProxy(QNetworkProxy::NoProxy);
        if (inputString == defaultProxyString())
            return QNetworkProxy(QNetworkProxy::DefaultProxy);

        const QUrl url(inputString, QUrl::StrictMode);
        if (!url.isValid())
            return std::unexpected<QString>(QObject::tr("Malformed URL"));
        if (url.host().isEmpty())
            return std::unexpected<QString>(QObject::tr("Missing hostname"));
        if (!url.path().isEmpty() || url.hasQuery() || url.hasFragment())
            return std::unexpected<QString>(QObject::tr("Unexpected URL components"));

        const int port = url.port();
        if (port <= 0 || port > 65535)
            return std::unexpected<QString>(QObject::tr("Missing or invalid port"));

        const auto maybeType = ProxyTypeSerializer::fromToken(url.scheme());
        if (!maybeType)
            return std::unexpected<QString>(QObject::tr("Unsupported proxy protocol. Supported protocols: %1").arg(supportedProxyProtocols()));

        return QNetworkProxy(maybeType.value(), url.host(), static_cast<quint16>(port),
            url.userName(QUrl::FullyDecoded),
            url.password(QUrl::FullyDecoded)
        );
    }

    /*! @brief Serializes a `QNetworkProxy` into its string representation.
     *  @param proxy Proxy object to serialize.
     *  @return String representation of the provided proxy configuration.
     *  @details `QNetworkProxy::NoProxy` is serialized as an empty string, while `QNetworkProxy::DefaultProxy` is serialized using the
     *           token returned by @ref defaultProxyString().
     *
     *           Other supported proxy types are serialized as URLs containing the corresponding protocol token, hostname, port and optional
     *           authentication credentials.
     *
     *           `QUrl` is used to construct the URL and perform percent-encoding of its components. The resulting URL is returned in its
     *           fully encoded representation.
     *
     *           Custom proxy capabilities are not serialized. For proxy objects of type `QNetworkProxy::NoProxy` or `QNetworkProxy::DefaultProxy`,
     *           all properties other than the proxy type are ignored.
     *
     * @pre The provided proxy must have a supported proxy type.
     * @pre For URL-based proxy types, the provided proxy properties must allow construction of a valid `QUrl` with a non-empty hostname and
     *      a non-zero port.
     * @note Preconditions are checked using `Q_ASSERT`. When assertions are disabled, the caller is responsible for ensuring that all preconditions
     *       are satisfied. No error-handling guarantees are provided for invalid arguments.
     * @warning Authentication credentials are included in the returned string without encryption. The returned string must be treated as sensitive
     *          data whenever authentication credentials are present.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    [[nodiscard]] static QString stringFromProxy(const QNetworkProxy& proxy) {
        if (proxy.type() == QNetworkProxy::NoProxy)
            return QString{};
        if (proxy.type() == QNetworkProxy::DefaultProxy)
            return defaultProxyString();

        const auto maybeType = ProxyTypeSerializer::toToken(proxy.type());
        Q_ASSERT(maybeType);

        QUrl url;
        url.setScheme(maybeType.value());
        url.setHost(proxy.hostName(), QUrl::DecodedMode);
        url.setPort(proxy.port());
        if (!proxy.user().isEmpty() || !proxy.password().isEmpty()) {
            url.setUserName(proxy.user(), QUrl::DecodedMode);
            url.setPassword(proxy.password(), QUrl::DecodedMode);
        }

        Q_ASSERT(url.isValid());
        Q_ASSERT(!url.host().isEmpty());
        Q_ASSERT(url.port() > 0);

        return QString::fromLatin1(url.toEncoded(QUrl::FullyEncoded));
    }

    /*! @brief Serializes a `QNetworkProxy` into a string stored in `QVariant`.
     *  @param proxy Proxy object to serialize.
     *  @return Variant containing a `QString` representing the provided proxy configuration.
     *  @details Serialization is performed using @ref stringFromProxy(). The resulting variant contains a `QString` regardless of
     *           the provided proxy type.
     * @pre All preconditions of @ref stringFromProxy() must be satisfied.
     * @note All serialization limitations of @ref stringFromProxy() apply to this method.
     * @warning Authentication credentials, if present, are included in the serialized value without encryption. */
    [[nodiscard]] static QVariant toVariant(const QNetworkProxy& proxy) {
        return QVariant(stringFromProxy(proxy));
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QNETWORKPROXYSERIALIZER_H
