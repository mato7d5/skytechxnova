/***********************************************************************
This file is part of SkytechX Nova.

Author of SkytechX Nova:
  Copyright (C) 2026 Martin Mančuška <martin@martin-in.space>
  and SkytechX Nova contributors

SkytechX Nova is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SkytechX Nova is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with SkytechX Nova.  If not, see <https://www.gnu.org/licenses/>.

SPDX-License-Identifier: GPL-3.0-or-later
License text: COPYING (in the source tree),
              <https://www.gnu.org/licenses/gpl-3.0.html>
************************************************************************/

#include "Alpaca/ASCOMAlpaca.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkDatagram>
#include <QNetworkInterface>
#include <QUrl>
#include <QNetworkRequest>
#include <QNetworkReply>

ASCOMAlpaca::ASCOMAlpaca(QObject *parent) : QObject(parent) {
    timer_.setSingleShot(true);

    targets_.insert(QHostAddress::Broadcast);
    targets_.insert(QHostAddress::LocalHost);

    const auto interfaces = QNetworkInterface::allInterfaces();
    for (const auto& interface : interfaces) {
        const auto flags = interface.flags();

        if (!(flags & (QNetworkInterface::IsUp | QNetworkInterface::IsRunning)))
            continue;

        const auto addresses = interface.addressEntries();
        for (const auto& address : addresses) {
            if (address.ip().protocol() == QAbstractSocket::IPv4Protocol && !address.broadcast().isNull()) 
                targets_.insert(address.broadcast());
        }
    }

    connect(&udp_socket_, &QUdpSocket::readyRead, this, &ASCOMAlpaca::OnReadyRead);
    connect(this, &ASCOMAlpaca::LoadDevicesOnServer, this, &ASCOMAlpaca::OnLoadDevicesOnServer);
    connect(&timer_, &QTimer::timeout, this, &ASCOMAlpaca::OnTimeout);
}

void ASCOMAlpaca::StartDiscovery(int timeout_ms) {
    timer_.stop();
    udp_socket_.close();
    servers_.clear();

    if (!udp_socket_.bind(QHostAddress::AnyIPv4, 0)) {
        emit ErrorOccurred(udp_socket_.errorString());
        return;
    }

    const QByteArray message = QByteArrayLiteral("alpacadiscovery1");
    int sent = 0;

    for (const auto& target : targets_) {
        if (udp_socket_.writeDatagram(message, target, discovery_port_) >= 0)
            ++sent;
        else
            qWarning() << "Failed to send discovery message to" << target.toString() << ":" << udp_socket_.errorString();
    }

    if (sent == 0) {
        udp_socket_.close();
        emit ErrorOccurred("Failed to send discovery message to any target");
        return;
    }

    timer_.start(timeout_ms);
}

void ASCOMAlpaca::OnTimeout() {
    udp_socket_.close();
    emit TimedFinished(static_cast<int>(servers_.size()));
}

void ASCOMAlpaca::OnReadyRead() {
    QSet<AlpacaServer> added_servers;

    while (udp_socket_.hasPendingDatagrams()) {
        const QNetworkDatagram datagram = udp_socket_.receiveDatagram();
        if (!datagram.isValid())
            continue;
     
        QJsonParseError json_parse_error;
        const QJsonDocument doc = QJsonDocument::fromJson(datagram.data(), &json_parse_error);

        if (json_parse_error.error != QJsonParseError::NoError || !doc.isObject()) {
            qWarning() << "Failed to parse discovery response from" << datagram.senderAddress().toString() << ":" << json_parse_error.errorString();
            continue;
        }

        const int port = doc.object().value("AlpacaPort").toInt(-1);
        if (port <= 0 || port > 65535) 
            continue;

        const QHostAddress address = datagram.senderAddress();

        auto server = QSharedPointer<AlpacaServer>::create(address, port);
        if (!added_servers.contains(*server)) {
            added_servers.insert(*server);
            
            emit LoadDevicesOnServer(server);

            servers_.append(server);
        }
    }
}

void ASCOMAlpaca::OnLoadDevicesOnServer(QSharedPointer<AlpacaServer> server) {
    if (server == nullptr)
        return;

    QUrl url;
   
    url.setScheme("http");
    url.setHost(server->Address().toString());
    url.setPort(server->Port());
    url.setPath("/management/v1/configureddevices");

    QNetworkRequest request(url);
    request.setTransferTimeout(5000);

    QNetworkReply *reply = network_manager_.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, server] () {
        if (server == nullptr)
            return;

        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            emit ErrorOccurred(QString("Failed to load devices on server %1: %2").arg(server->Address().toString(), reply->errorString()));
            return;
        }

        QJsonParseError parse_error;
        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parse_error);
        
        if (parse_error.error != QJsonParseError::NoError || !doc.isObject()) {
            emit ErrorOccurred(QString("Failed to parse devices on server %1: %2").arg(server->Address().toString(), parse_error.errorString()));
            return;
        }

        const QJsonObject obj = doc.object();
        if (obj.value("ErrorNumber").toInt() != 0) {
            emit ErrorOccurred(QString("Server %1 returned error: %2").arg(server->Address().toString(), obj.value("ErrorMessage").toString()));
            return;
        }

        const QJsonArray devices = obj.value("Value").toArray();
        for (const QJsonValue& device : devices) {
            const QJsonObject d = device.toObject();
            const QString device_name = d.value("DeviceName").toString();
            const QString device_type = d.value("DeviceType").toString();
            const int device_number = d.value("DeviceNumber").toInt();
            const QString device_id = d.value("UniqueID").toString();

            server->AddDevice(QSharedPointer<AlpacaDevice>::create(server, device_name, device_id, device_number));            
        }

        emit AlpacaServerLoaded(server);
    });
}
