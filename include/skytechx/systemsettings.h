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

#ifndef SYSTEMSETTINGS_H
#define SYSTEMSETTINGS_H

#include <QSettings>

class SystemSettings
{
public:
    SystemSettings(const QString fileName);
    void readAll();

private:
    QString m_fileName;

public:
    QString m_weatherAppId;
    double  m_sun_radius;
    double  m_moon_radius;
    double  m_mercury_radius;
    double  m_venus_radius;
    double  m_mars_radius;
    double  m_jupiter_radius;
    double  m_saturn_radius;
    double  m_uranus_radius;
    double  m_neptune_radius;
};

extern SystemSettings *g_systemSettings;

#endif // SYSTEMSETTINGS_H
