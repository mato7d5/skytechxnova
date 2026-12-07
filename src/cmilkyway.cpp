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

#include "cmilkyway.h"
#include "setting.h"

CMilkyWay cMilkyWay;

extern QColor currentSkyColor;

CMilkyWay::CMilkyWay()
{
}

//////////////////////////
void CMilkyWay::load(void)
//////////////////////////
{
    shape.load("./data/milkyway/milkyway.dat");
}


///////////////////////////////////////////////////////////////////////////
void CMilkyWay::render(mapView_t *view, CSkPainter *pPainter, QImage *pImg)
///////////////////////////////////////////////////////////////////////////
{
    QRect rc;
    QColor col;
    QColor cols[3];

    if (!g_skSet.map.milkyWay.bShow)
    {
        return;
    }

    if (g_skSet.map.milkyWay.sameAsBkColor)
    {
        col = currentSkyColor;
    }
    else
    {
        col = g_skSet.map.milkyWay.color;
    }

    cols[0] = QColor(CLAMP(col.red() + g_skSet.map.milkyWay.light, 0, 255),
                     CLAMP(col.green() + g_skSet.map.milkyWay.light, 0, 255),
                     CLAMP(col.blue() + g_skSet.map.milkyWay.light, 0, 255));

    cols[1] = QColor(CLAMP(col.red() + g_skSet.map.milkyWay.dark, 0, 255),
                     CLAMP(col.green() + g_skSet.map.milkyWay.dark, 0, 255),
                     CLAMP(col.blue() + g_skSet.map.milkyWay.dark, 0, 255));

    cols[2] = QColor(CLAMP(col.red() + g_skSet.map.milkyWay.darkest, 0, 255),
                     CLAMP(col.green() + g_skSet.map.milkyWay.darkest , 0, 255),
                     CLAMP(col.blue() + g_skSet.map.milkyWay.darkest, 0, 255));

    shape.render(pPainter, pImg, view, cols, rc, true);
}


