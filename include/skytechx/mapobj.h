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

#ifndef MAPOBJ_H
#define MAPOBJ_H

#include "cmapview.h"
#include "tycho.h"
#include "cgscreg.h"
#include "Gsc.h"
#include "jd.h"
#include "constellation.h"
#include "cdso.h"
#include "cppmxl.h"

#define MO_EMPTY        -1
#define MO_ASTER         1
#define MO_SATELLITE     2
#define MO_PLN_SAT       3
#define MO_PLANET        4
#define MO_TYCSTAR       5
#define MO_GSCSTAR       6
#define MO_USNO2         7
#define MO_USNOB1        8
#define MO_URAT1         9
#define MO_UCAC4        10
#define MO_UCAC5        11
#define MO_PPMXLSTAR    12
#define MO_NOMAD        13
#define MO_COMET        14
#define MO_VOCATALOG    15
#define MO_DSO          16
#define MO_CONSTELL     17
#define MO_EARTH_SHD    18
#define MO_SHOWER       19
#define MO_INSERT       20
#define MO_TELESCOPE    21

#define MO_CIRCLE        0
#define MO_RECT          1

typedef struct
{
    int     x;
    int     y;
    int     type;
    int     selType;
    int     size;
    qint64  par1;
    qint64  par2;
    float   mag;
    radec_t rd;
} mapObj_t;

void mapObjReset(void);
void addMapObj(const radec_t &rd, int x, int y, int type, int selType, int size, qint64 par1, qint64 par2, double mag = 255);
void mapObjContextMenu(CMapView *map);
bool mapObjSnapAll(int x, int y, radec_t *rd, int &type);
bool mapObjSnap(int x, int y, radec_t *rd);
bool mapObjSearch(int x, int y, mapObj_t *obj);
void recenterHoldObject(CMapView *p, bool bRepaint = true);
void releaseHoldObject(int type);
void holdObject(int type, int id, const QString &name);
QString checkObjOnMap(const QPoint &pos);

#endif // MAPOBJ_H
