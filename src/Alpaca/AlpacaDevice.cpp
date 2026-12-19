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

#include "Alpaca/AlpacaDevice.h"
#include "Alpaca/AlpacaServer.h"

AlpacaDevice::AlpacaDevice(const QSharedPointer<AlpacaServer> server, const QString &device_name, const QString &device_unique_id, int device_number)
    : server_(server),
      device_name_(device_name),
      device_unique_id_(device_unique_id),
      device_number_(device_number)
{
    if (device_name_.contains("Telescope", Qt::CaseInsensitive))
        device_type_ = AlpacaDeviceType::Telescope;
    else
        device_type_ = AlpacaDeviceType::Other;
}
