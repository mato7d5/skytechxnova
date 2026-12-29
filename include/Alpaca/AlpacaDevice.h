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

#ifndef __ALPACA_DEVICE_H__
#define __ALPACA_DEVICE_H__

#include <QString>
#include <QSharedPointer>
#include <QUrl>

#include <cstdint>

class AlpacaServer;
class AlpacaController;
class QHostAddress;

enum class AlpacaDeviceType {
    Telescope,
    Other
};

class AlpacaDevice final  {
public:
    AlpacaDevice(QSharedPointer<AlpacaServer> server, 
        const QString &device_name, 
        const QString &device_unique_id, 
        std::int32_t device_number);
        
    ~AlpacaDevice() noexcept = default;

    AlpacaDevice(const AlpacaDevice&) = default;
    AlpacaDevice(AlpacaDevice&&) noexcept = default;
    AlpacaDevice& operator=(const AlpacaDevice&) = default;
    AlpacaDevice& operator=(AlpacaDevice&&) noexcept = default;

    QString DeviceName() const { return device_name_; }
    QString DeviceUniqueId() const { return device_unique_id_; }
    std::int32_t DeviceNumber() const { return device_number_; }
    AlpacaDeviceType DeviceType() const { return device_type_; }

    QString GetDeviceAsString() const;
    std::int32_t GetDevicePort() const;

    QSharedPointer<AlpacaController> Controller() const noexcept { return controller_; }

protected:
    QSharedPointer<AlpacaServer> server_ {nullptr};
    QSharedPointer<AlpacaController> controller_ {nullptr};
    QString device_name_;
    QString device_unique_id_;
    std::int32_t device_number_;
    AlpacaDeviceType device_type_;

private:
    static QUrl GetDeviceUrl(const QHostAddress& address, std::int32_t port, const QString& device_type, std::int32_t device_number);
};

#endif // __ALPACA_DEVICE_H__
