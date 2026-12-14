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

#include "AlpacaTelescope.h"

#include <stdexcept>

void AlpacaTelescope::init()
{
    throw std::runtime_error("Not implemented yet");
}

void AlpacaTelescope::stop(void)
{
    throw std::runtime_error("Not implemented yet");
}

void AlpacaTelescope::setRefresh(int ms)
{
    throw std::runtime_error("Not implemented yet");
}

QString AlpacaTelescope::getName(void)
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::setup(QWidget *parent, bool parkAtExit)
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::connectDev(QWidget *parent)
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::disconnectDev(QWidget *parent, bool park)
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::slewTo(double ra, double dec)
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::syncTo(double ra, double dec)
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::isRADecValid()
{
    throw std::runtime_error("Not implemented yet");
}

int AlpacaTelescope::getAttributes()
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::isSlewing()
{
    throw std::runtime_error("Not implemented yet");
}

int AlpacaTelescope::equatorialCoordinateType()
{
    throw std::runtime_error("Not implemented yet");
}

QString AlpacaTelescope::getTelescope()
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::setDriverProperty(const QString &name, QVariant value)
{
    throw std::runtime_error("Not implemented yet");
}
bool AlpacaTelescope::getDriverProperty(const QString &name, QVariant &value)
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::getAxisRates(QVector<double> &raRate, QVector<double> &decRate)
{
    throw std::runtime_error("Not implemented yet");
}
bool AlpacaTelescope::moveAxis(int axis, double rate)
{
    throw std::runtime_error("Not implemented yet");
}

bool AlpacaTelescope::setObserverLocation(double lon, double lat, double elev)
{
    throw std::runtime_error("Not implemented yet");
}
bool AlpacaTelescope::getObserverLocation(double &lon, double &lat, double &elev)
{
    throw std::runtime_error("Not implemented yet");
}
