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

#ifndef CRTS_H
#define CRTS_H

#include "skcore.h"
#include "cmapview.h"
#include "castro.h"

#define RTS_ERR      3 // RTS cannot be solved
#define RTS_CIRC     2 // circumpolar
#define RTS_NONV     1 // not visible
#define RTS_DONE     0 // ok

#define RTS_T_RISE      1
#define RTS_T_TRANSIT   2
#define RTS_T_SET       4

#define ALT_ERR        -1234
#define ALT_DIR_RISE       0
#define ALT_DIR_SET        1


typedef struct
{
    double rise;
    double transit;
    double set;
    double rAzm, sAzm, tAlt;
    int flag; // RTS_xxx
    int rts;  // RTS_T_xxx or
} rts_t;

typedef struct
{
    double beginAstroTw;
    double beginNauticalTw;
    double beginCivilTw;
    double endCivilTw;
    double endNauticalTw;
    double endAstroTw;
} daylight_t;

class CRts
{
public:
    CRts();

    void setLowPrec(void);
    void calcFixed(rts_t *rts, double ra, double dec, const mapView_t *view);
    void calcOrbitRTS(rts_t *rts, qint64 ptr, int type, const mapView_t *view);
    void calcTwilight(daylight_t *rts, mapView_t *view, double sunTransit);

    bool isNotRTS(double dec, rts_t *rts, const mapView_t *view);

protected:
    bool calcSunPosAtAlt(double start, double atAlt, double *jdTo, mapView_t *view, bool center, bool ascent);

    double getRTSRaDecFromPtr(radec_t *rd, qint64 ptr, int type, double jd);

    CAstro *ast;
    bool   m_bLow;
    double m_limit;
};

#endif // CRTS_H
