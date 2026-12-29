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

#ifndef __ALPACA_SERVER_H__
#define __ALPACA_SERVER_H__

#include "Alpaca/AlpacaDevice.h"

#include <QHostAddress>
#include <QHashFunctions>
#include <QSharedPointer>

class AlpacaServer final {
public:
    AlpacaServer(const QHostAddress &address, int port);
    ~AlpacaServer() noexcept = default;

    AlpacaServer(const AlpacaServer&) = default;
    AlpacaServer(AlpacaServer&&) noexcept = default;
    AlpacaServer& operator=(const AlpacaServer&) = default;
    AlpacaServer& operator=(AlpacaServer&&) noexcept = default;

    const QHostAddress& Address() const noexcept { return address_; }
    int Port() const noexcept { return port_; }
    int ClientId() const noexcept { return client_id_; }

    void AddDevice(QSharedPointer<AlpacaDevice> device);

    QList<QSharedPointer<AlpacaDevice>> GetDevices(AlpacaDeviceType type) const;

    friend bool operator==(const AlpacaServer &lhs, const AlpacaServer &rhs) noexcept {
        return lhs.address_ == rhs.address_ && lhs.port_ == rhs.port_;
    }

    friend bool operator!=(const AlpacaServer &lhs, const AlpacaServer &rhs) noexcept {
        return !(lhs == rhs);
    }

    friend uint qHash(const AlpacaServer &key, uint seed = 0) noexcept {\
        return qHashMulti(seed, key.address_, key.port_);
    }

private:
    QHostAddress address_;
    QList<QSharedPointer<AlpacaDevice>> devices_;
    int port_;
    const int client_id_;
};

#endif // __ALPACA_SERVER_H__
