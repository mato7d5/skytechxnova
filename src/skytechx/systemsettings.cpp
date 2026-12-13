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

#include "systemsettings.h"

SystemSettings *g_systemSettings;

SystemSettings::SystemSettings(const QString fileName)
{
    m_fileName = fileName;
}

void SystemSettings::readAll()
{
    QSettings set(m_fileName, QSettings::IniFormat);

    m_weatherAppId = set.value("weather_api/appid").toString();

    m_sun_radius = set.value("sol_sys/sun_radius").toDouble();
    m_moon_radius = set.value("sol_sys/moon_radius").toDouble();
    m_mercury_radius = set.value("sol_sys/mercury_radius").toDouble();
    m_venus_radius = set.value("sol_sys/venus_radius").toDouble();
    m_mars_radius = set.value("sol_sys/mars_radius").toDouble();
    m_jupiter_radius = set.value("sol_sys/jupiter_radius").toDouble();
    m_saturn_radius = set.value("sol_sys/saturn_radius").toDouble();
    m_uranus_radius = set.value("sol_sys/uranus_radius").toDouble();
    m_neptune_radius = set.value("sol_sys/neptune_radius").toDouble();
}

