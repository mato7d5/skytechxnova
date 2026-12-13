/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Original author (SkytechX):
  Copyright (C) 2016 Pavel Mráz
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

#include "crts.h"
#include "planetreport.h"
#include "skutils.h"
#include "castro.h"
#include "constellation.h"
#include "mapobj.h"

PlanetReport::PlanetReport(const mapView_t *view)
{
    m_view = *view;
}

QString PlanetReport::generate()
{
    QString str;
    const QString newLine = "<br/>";

    str += QString(tr("Planet report on %1")).arg(getStrDate(m_view.jd, m_view.geo.tz));
    str += newLine;

    CAstro ast;

    for (int i = 0; i < PT_PLANET_COUNT; i++)
    {
        orbit_t o;

        ast.setParam(&m_view);
        ast.calcPlanet(i, &o);
        rts_t rts;
        CRts  cRTS;

        cRTS.calcOrbitRTS(&rts, i, MO_PLANET, &m_view);

        str += QString(tr("%1 is in constellation %2")).arg(ast.getName(i)).arg(constGetName(constWhatConstel(o.lRD.Ra, o.lRD.Dec, m_view.jd), 1));
        str += newLine;
        str += QString(tr("Magnitude is %1")).arg(getStrMag(o.mag));
        str += newLine;
        str += QString(tr("Apparent diameter is %1")).arg(getStrNumber("", o.sx, 1, "\""));
        str += newLine;
        str += getStrTime(rts.transit, m_view.geo.tz);
    }

    return str;
}
