/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Original author (SkytechX):
  Copyright (C) 2013-2018 Pavel Mráz
  <http://www.skytechx.eu>, <https://github.com/PavelMr/skytechx>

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

#ifndef CTELEPLUG_H
#define CTELEPLUG_H

#include <QtCore>
#include <QString>
#include <QList>
#include <QUdpSocket>
#include <QMutex>
#include <QTimer>
#include "cteleplugininterface.h"

class QNetworkDatagram;
/*
struct AlpacaServer {
    QString alpaca_server_;
    int alpaca_port_ {0};
};

class CTelescopePlugin final {
public:
    CTelescopePlugin();
    ~CTelescopePlugin() noexcept = default;

    int FindAlapacaTelescopes();

public slots:
    void readPendingDatagramsAny();
    void readPendingDatagramsLocalhost();
    void onTimeout();

private:
    void processDiscoveryDatagram(const QNetworkDatagram &datagram);

    QMutex mutex_;
    QList<AlpacaServer> alpaca_telescopes_;
    std::unique_ptr<QUdpSocket> udp_socket_;
    std::unique_ptr<QUdpSocket> udp_socket_localhost_;
    QTimer timer_;
};
*/
/*
QString tpGetDriverName(QString libName);
bool tpLoadDriver(QWidget *parent, QString libName);
void tpUnloadDriver(QWidget *parent);

double tpGetTelePluginSpeed(const QString &value, QVector <double> list);
double tpGetTelePluginRatePercent(double percent, QVector <double> list);
double tpGetTelePluginRateValue(double value, QVector <double> list);

*/

extern CTelePluginInterface *g_pTelePlugin;
extern QPluginLoader        *tpLoader;

#endif // CTELEPLUG_H
