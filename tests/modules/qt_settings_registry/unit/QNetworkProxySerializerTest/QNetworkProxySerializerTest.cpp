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

#include "draupnir/qt_settings_registry/serialization/values/QNetworkProxySerializer.h"

#include <QtTest>

#include "draupnir-test/helpers/QDebugHelpers.h"

using namespace Draupnir::Settings;

using Result = std::expected<QNetworkProxy, QString>;
Q_DECLARE_METATYPE(Result);

/*! @class QNetworkProxySerializerTest tests/proxy_helper/QNetworkProxySerializerTest/QNetworkProxySerializerTest.cpp
 *  @ingroup QtSettingsRegistryTests */

class QNetworkProxySerializerTest final : public QObject
{
    Q_OBJECT

private slots:
    void test_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<Result>("result");

        // Successfull
        QTest::addRow("http://localhost:65535")
            << QVariant("http://localhost:65535")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 65535));
        QTest::addRow("http://localhost:60000")
            << QVariant("http://localhost:60000")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 60000));
        QTest::addRow("http://localhost:30000")
            << QVariant("http://localhost:30000")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 30000));
        QTest::addRow("http://localhost:20000")
            << QVariant("http://localhost:20000")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 20000));
        QTest::addRow("http://localhost:10000")
            << QVariant("http://localhost:10000")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 10000));
        QTest::addRow("http://localhost:1000")
            << QVariant("http://localhost:1000")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 1000)),
        QTest::addRow("http://localhost:100")
            << QVariant("http://localhost:100")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 100));
        QTest::addRow("http://localhost:10")
            << QVariant("http://localhost:10")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 10));
        QTest::addRow("http://1.1.1.1:80")
            << QVariant("http://1.1.1.1:80")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "1.1.1.1", 80));
        QTest::addRow("http://o:80")
            << QVariant("http://o:80")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "o", 80));

        // Socks5 proxy
        QTest::addRow("socks5://localhost:9050")
            << QVariant("socks5://localhost:9050")
            << Result(QNetworkProxy(QNetworkProxy::Socks5Proxy, "localhost", 9050));
        QTest::addRow("socks5://127.0.0.1:9050")
            << QVariant("socks5://127.0.0.1:9050")
            << Result(QNetworkProxy(QNetworkProxy::Socks5Proxy, "127.0.0.1", 9050));

        // Other
        QTest::addRow("empty_string")
            << QVariant("")
            << Result(QNetworkProxy(QNetworkProxy::NoProxy));
        QTest::addRow("default")
            << QVariant("default")
            << Result(QNetworkProxy(QNetworkProxy::DefaultProxy));

        // QNetworkProxy
        QTest::addRow("QNetworkProxy(QNetworkProxy::HttpCachingProxy, \"localhost\", 8118)")
            << QVariant::fromValue(QNetworkProxy(QNetworkProxy::HttpCachingProxy, "localhost", 8118))
            << Result(QNetworkProxy(QNetworkProxy::HttpCachingProxy, "localhost", 8118));

        // Unsopported schemas
        QTest::addRow("https://localhost:10000")
            << QVariant("https://localhost:10000")
            << Result(std::unexpected<QString>("Unsupported proxy protocol. Supported protocols: socks5,http,http-caching,ftp-caching"));
        QTest::addRow("blah://localhost:10000")
            << QVariant("blah://localhost:10000")
            << Result(std::unexpected<QString>("Unsupported proxy protocol. Supported protocols: socks5,http,http-caching,ftp-caching"));

        // Mistypes & wrong ports
        QTest::addRow("http://localhost:65536")
            << QVariant("http://localhost:65536")
            << Result(std::unexpected<QString>("Malformed URL"));
        QTest::addRow("http:/localhost:1000000")
            << QVariant("http:/localhost:1000000")
            << Result(std::unexpected<QString>("Missing hostname"));
        QTest::addRow("http:/localhost:1000000")
            << QVariant("http:/localhost:1000000")
            << Result(std::unexpected<QString>("Missing hostname"));
        QTest::addRow("http://localhost:0")
            << QVariant("http://localhost:0")
            << Result(std::unexpected<QString>("Missing or invalid port"));
        QTest::addRow("http://localhost:-100")
            << QVariant("http://localhost:-100")
            << Result(std::unexpected<QString>("Malformed URL"));
        QTest::addRow("http:/localhost:10000")
            << QVariant("http:/localhost:10000")
            << Result(std::unexpected<QString>("Missing hostname"));
        QTest::addRow("http://10000")
            << QVariant("http://10000")
            << Result(std::unexpected<QString>("Missing or invalid port"));
        QTest::addRow("http//localhost:10000")
            << QVariant("http//localhost:10000")
            << Result(std::unexpected<QString>("Missing hostname"));
        QTest::addRow("http//localhost:")
            << QVariant("http//localhost:")
            << Result(std::unexpected<QString>("Missing hostname"));
        QTest::addRow("http://:111")
            << QVariant("http://:111")
            << Result(std::unexpected<QString>("Missing hostname"));
        QTest::addRow("http://::111")
            << QVariant("http://::111")
            << Result(std::unexpected<QString>("Malformed URL"));

        // Random data
        QTest::addRow("some random string")
            << QVariant("some random string")
            << Result(std::unexpected<QString>("Malformed URL"));

        // Caching proxies must retain their specific proxy type.
        QTest::addRow("http-caching://localhost:3128")
            << QVariant("http-caching://localhost:3128")
            << Result(QNetworkProxy(QNetworkProxy::HttpCachingProxy, "localhost", 3128));
        QTest::addRow("ftp-caching://localhost:2121")
            << QVariant("ftp-caching://localhost:2121")
            << Result(QNetworkProxy(QNetworkProxy::FtpCachingProxy, "localhost", 2121));

        // IPv6 brackets belong to the URL. QNetworkProxy stores the hostname without them.
        QTest::addRow("socks5://[::1]:1080")
            << QVariant("socks5://[::1]:1080")
            << Result(QNetworkProxy(QNetworkProxy::Socks5Proxy, "::1", 1080));

        // Credentials are decoded exactly once.
        QTest::addRow("http://alice@localhost:8080")
            << QVariant("http://alice@localhost:8080")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 8080, "alice"));
        QTest::addRow("http://:secret@localhost:8080")
            << QVariant("http://:secret@localhost:8080")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 8080, "", "secret"));
        QTest::newRow("http://a%40b:p%2F%25@localhost:8080")
            << QVariant("http://a%40b:p%2F%25@localhost:8080")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 8080, "a@b", "p/%"));
        QTest::newRow("http://alice:%2540@localhost:8080")
            << QVariant("http://alice:%2540@localhost:8080")
            << Result(QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 8080, "alice", "%40"));

        // Only a QString may carry a serialized proxy.
        const Result wrongType{std::unexpected<QString>("Expected a QString value")};
        QTest::addRow("invalid_variant")
            << QVariant{}
            << wrongType;
        QTest::addRow("byte_array_with_valid_url")
            << QVariant(QByteArray("http://localhost:8080"))
            << wrongType;

        // Even an empty query or fragment is an explicitly present URL component.
        const Result unexpectedComponents{std::unexpected<QString>("Unexpected URL components")};
        QTest::addRow("http://localhost:8080/")
            << QVariant("http://localhost:8080/")
            << unexpectedComponents;
        QTest::addRow("http://localhost:8080?")
            << QVariant("http://localhost:8080?")
            << unexpectedComponents;
        QTest::addRow("http://localhost:8080#")
            << QVariant("http://localhost:8080#")
            << unexpectedComponents;
    }

    void test_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(Result, result);

        const auto actual = ValueSerializerTemplate<QNetworkProxy>::fromVariant(qvariant);
        if (actual != result) {
            qWarning()
                << "actual = " << actual << "; result = "<<result;
        }
        QCOMPARE(actual, result);
    }

    void test_to_variant_data() {
        QTest::addColumn<QNetworkProxy>("proxy");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("1s")
            << QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 65535)
            << QVariant("http://localhost:65535");
        QTest::addRow("2s")
            << QNetworkProxy(QNetworkProxy::FtpCachingProxy, "localhost", 65535)
            << QVariant("ftp-caching://localhost:65535");
        QTest::addRow("3s")
            << QNetworkProxy(QNetworkProxy::DefaultProxy)
            << QVariant("default");
        QTest::addRow("4s")
            << QNetworkProxy(QNetworkProxy::NoProxy)
            << QVariant("");

        QTest::addRow("http_caching")
            << QNetworkProxy(QNetworkProxy::HttpCachingProxy, "localhost", 3128)
            << QVariant("http-caching://localhost:3128");
        QTest::addRow("socks5_ipv6")
            << QNetworkProxy(QNetworkProxy::Socks5Proxy, "::1", 1080)
            << QVariant("socks5://[::1]:1080");

        QTest::addRow("username_only")
            << QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 8080, "alice")
            << QVariant("http://alice@localhost:8080");
        QTest::addRow("password_only")
            << QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 8080, "", "secret")
            << QVariant("http://:secret@localhost:8080");
        QTest::addRow("escaped_credentials")
            << QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 8080, "a@b", "p/%")
            << QVariant("http://a%40b:p%2F%25@localhost:8080");
        QTest::addRow("literal_percent_escape_in_password")
            << QNetworkProxy(QNetworkProxy::HttpProxy, "localhost", 8080, "alice", "%40")
            << QVariant("http://alice:%2540@localhost:8080");
    }

    void test_to_variant() {
        QFETCH(QNetworkProxy, proxy);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<QNetworkProxy>::toVariant(proxy);
        QCOMPARE(actual, result);
    }
};

QTEST_APPLESS_MAIN(QNetworkProxySerializerTest)

#include "QNetworkProxySerializerTest.moc"
