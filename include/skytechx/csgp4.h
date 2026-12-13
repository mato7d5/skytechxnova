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

#ifndef CSGP4_H
#define CSGP4_H

#include "CoordTopocentric.h"
#include "CoordGeodetic.h"
#include "Observer.h"
#include "SGP4.h"

#include "cmapview.h"

#include <QList>
#include <QString>

typedef struct
{
    bool     used;
    SGP4    *sgp4;
    QString  name;
    QString  id;
    double   period;
    double   inclination;
    double   perigee;
    double   epoch;
    QString  data[3];
} tleItem_t;

typedef struct
{
    QString name;

    double  longitude;
    double  latitude;
    double  altitude;

    double azimuth;
    double elevation;
    double range;

} satellite_t;

class CSGP4
{
public:
    CSGP4();
    bool loadTLEData(const QString &fileName);
    bool solve(int index, const mapView_t *view, satellite_t *out);
    void setObserver(mapView_t *view);
    tleItem_t *tleItem(int index);
    QString getName(int index);
    QString getID(int index);
    int count();
    void removeAll();

private:
    QList <tleItem_t> m_data;
    Observer m_obs;
};

extern CSGP4 sgp4;

#endif // CSGP4_H
