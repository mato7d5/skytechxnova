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

#ifndef CSHAPE_H
#define CSHAPE_H

#include "QtCore"
#include "QtGui"

#include "skcore.h"
#include "transform.h"

#pragma pack(4)

typedef struct
{
    char     id[4];     // SHP1
    int      count;
    radec_t  boundingBox[4];
} shp_header_t;

typedef struct
{
    int        typeId;
    char       name[32];
    int        numPts;
    int        numFaces;
    radec_t   *points;
    int       *faces;
    SKPOINT   *pt3d;
    radec_t    boundingBox[4];
} shp_shape_t;

#pragma pack()

class CShape
{
public:
    CShape();
    ~CShape();
    bool load(QString name);
    void createTriangle(radec_t *rd1, radec_t *rd2, radec_t *rd3);
    int render(QPainter *p, QImage *img, mapView_t *view, QColor *colList, QRect &rc, bool isMilkyWay = false);

protected:
    bool          bReady;
    int           count;
    shp_shape_t  *shape;
    shp_header_t  header;
};

#endif // CSHAPE_H
