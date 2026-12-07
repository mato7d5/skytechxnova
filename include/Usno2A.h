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

// Usno2A.h: interface for the CUsno2A class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _USNO2A_H_
#define _USNO2A_H_

// ftp://ftp.nofs.navy.mil/usnoa/

#include "skcore.h"

#define MAX_USNO_A2_ZONES      24
#define USNO_STAR_REC_SIZE     (3 * sizeof(qint32))

typedef struct
{
    quint32 id;
    radec_t rd;
    float   rMag;
    float   bMag;
} usnoStar_t;

typedef struct
{
    bool    bUsed;
    int     region;
    int     zone;
    int     starCount;
    qint32 *pData;
    quint32 timer;
} usnoZone_t;

class CUsno2A
{
public:
    usnoZone_t zone[MAX_USNO_A2_ZONES];

    CUsno2A();
    virtual ~CUsno2A();
protected:
    QString usnoDir;

public:
    bool searchStar(int zone, int number, usnoStar_t *star);
    usnoZone_t *loadGSCRegion(int region);
    usnoZone_t *getStar(usnoStar_t *s, int reg, int index);
    bool readZoneFile(usnoZone_t * pZone, double raMin, double raMax, double decMin, double decMax, const QString &szCat, const QString &acc, int reg);
    void getUSNOStar(usnoStar_t *star, qint32 *ptr);
    void setUsnoDir(QString dir);
};

extern CUsno2A    usno;

#endif
