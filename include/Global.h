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

#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#include "Alpaca/AlpacaDevice.h"

#include <QSharedPointer>

class AlpacaDevice;

#define TP_OBS_LOC_MODE_NONE           0
#define TP_OBS_LOC_MODE_TO             1
#define TP_OBS_LOC_MODE_FROM           2

struct ApplicationTelescope {
    QSharedPointer<AlpacaDevice> device_ = nullptr;
    int tele_observer_location_mode_ = TP_OBS_LOC_MODE_NONE;
};

ApplicationTelescope* GetApplicationTelescope();

#endif // __GLOBAL_H__
