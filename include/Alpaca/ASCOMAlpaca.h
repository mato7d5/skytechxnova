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

#ifndef __ASCOM_ALPACA_H__
#define __ASCOM_ALPACA_H__

#include <QObject>
#include <QUdpSocket>
#include <QHostAddress>
#include <QTimer>
#include <QList>
#include <QSet>
#include <QNetworkAccessManager>

#include "Alpaca/AlpacaServer.h"

class ASCOMAlpaca : public QObject {
    Q_OBJECT

public:
    explicit ASCOMAlpaca(QObject *parent = nullptr);

    void StartDiscovery(int timeout_ms = 5000);

signals:
    void ErrorOccurred(const QString &error);
    void TimedFinished(int server_count);
    void LoadDevicesOnServer(AlpacaServer* server);
    void AlpacaServerLoaded(const AlpacaServer* server);
   // void OnFinished(int server_count);
    //void OnFinishedServersLoaded();

private slots:
    void OnTimeout();
    void OnReadyRead();
    void OnLoadDevicesOnServer(AlpacaServer* server);

private:
    static const int discovery_port_ = 32227;

    QNetworkAccessManager network_manager_;
    QList<std::shared_ptr<AlpacaServer>> servers_;
    QSet<QHostAddress> targets_;
    QUdpSocket udp_socket_;
    QTimer timer_;
};

#endif // __ASCOM_ALPACA_H__
