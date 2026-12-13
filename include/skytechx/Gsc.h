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

// Gsc.h: interface for the CGsc class.
//
//////////////////////////////////////////////////////////////////////


#ifndef _GSC_H_
#define _GSC_H_

#include "skcore.h"
#include "cgscreg.h"

#define FN_GSCMAINFILE  "./data/stars/gsc/gsc12.dat"

typedef unsigned char BYTE;

typedef struct
{
    int len,vers,region,nobj;
    double amin,amax,dmin,dmax,magoff;
    double scale_ra,scale_dec,scale_pos,scale_mag;
    int npl;
    char *list;
} gscHeader_t;


typedef struct
{
    double Ra,Dec;
    short reg, id;
    float posErr;
    float pMag;
    float eMag;
    char magBand;   // 0 - 18
    char oClass;    // 0 - 3
    char plate[5];
    double epoch;
    char mult;  // TF
} gsc_t;


typedef struct
{
    gscHeader_t h;
    gsc_t *gsc;
    quint32  timer;
    short  loaded;
    short  region;
} gscRegion2_t;


class CGsc
{
public:
    CGsc();
    virtual ~CGsc();

    bool getStar(gsc_t *p, int reg, int i);
    void loadRegion(int r);
    bool searchStar(int region, int number, gsc_t **star, int &index);

    qint32       m_maxGSCNumRegions;
    bool         bIsGsc;
    gscRegion2_t gscRegion[NUM_GSC_REGS];

protected :
    void deleteRegion(int rn);
    void decode(BYTE *c, gscHeader_t *h, gsc_t *r);
    bool readRegion(int r, gscRegion2_t *rgn);
    qint32 m_curGSCNumRegions;
    qint32 gscTable[NUM_GSC_REGS];
    bool tableLoaded;

    int numLoaded;
    qint32 memoryUsage;
};

extern CGsc  cGSC;

#endif
