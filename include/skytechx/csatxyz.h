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

#ifndef CSATXYZ_H
#define CSATXYZ_H

#include "castro.h"

#define MAX_XYZ_SATS  10

typedef struct
{
    QString  name;
    double   x, y, z;      // planetary eq. rect xyz
    double   ex, ey, ez;   // earth->planet facing xyz
    radec_t  lRD;          // local RA/Dec
    radec_t  gRD;          // geocentric RA/Dec
    radec_t  sRD;          // shadow RA/Dec
    double   R;            // geocentric distance

    double   distance;     // ang. distance from planet center
    double   mag;
    double   diameter; // in km
    double   size;     // in arcsec

    bool     inFront;
    bool     isHidden;
    bool     isTransit;
    bool     isInLight;
    bool     isThrowShadow;
} planetSatellite_t;


typedef struct
{
    QList <planetSatellite_t> sats;
} planetSatellites_t;


class CPlanetSatellite
{
public:
    void solve(double jd, int id, planetSatellites_t *sats, orbit_t *pln, orbit_t *sun, bool all = true);

private:
    void computeArguments(double t, double &l1, double &l2, double &l3, double &l4, double &om1, double &om2, double &om3, double &om4, double &psi, double &Gp, double &G);

    void solveJupiterSat(double jd, planetSatellites_t *sats, orbit_t *pln);
    void solveMarsSat(double jd, planetSatellites_t *sats, orbit_t *pln);
    void solveUranusSat(double jd, planetSatellites_t *sats, orbit_t *pln);
    void solveNeptuneSat(double jd, planetSatellites_t *sats, orbit_t *pln);
    void solveSaturnSat(double jd, planetSatellites_t *sats, orbit_t *pln);
};


#endif // CSATXYZ_H
