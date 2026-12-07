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

#include "cppmxl.h"
#include "skcore.h"
#include "cgscreg.h"
#include "setting.h"

//ftp://cdsarc.u-strasbg.fr/pub/cats/I/317/

#define MAX_PPMXL_CACHE  10

static ppmxlCache_t *pCache;

CPPMXL           cPPMXL;

////////////////
CPPMXL::CPPMXL()
////////////////
{
    pCache = new ppmxlCache_t[MAX_PPMXL_CACHE];

    for (int i = 0; i < MAX_PPMXL_CACHE; i++)
    {
        pCache[i].count = 0;
        pCache[i].regNo = -1;
        pCache[i].data = NULL;
    }
}

/////////////////
CPPMXL::~CPPMXL()
/////////////////
{
    delete[] pCache;
}


void CPPMXL::setDir(QString dir)
{
    m_ppmxlDir = dir;

    qDebug() << "Setting PPMXL to" << dir;

    for (int i = 0; i < MAX_PPMXL_CACHE; i++)
    {
        pCache[i].count = 0;
        pCache[i].regNo = -1;
        free(pCache[i].data);
        pCache[i].data = NULL;
    }
}

///////////////////////////////////////////
ppmxlCache_t *CPPMXL::getRegion(int gscReg)
///////////////////////////////////////////
{
    ppmxlCache_t *data;
    int           lastFree = -1;
    int           lastT = -1;
    ulong         t = 0xFFFFFFFF;

    if (m_ppmxlDir.isEmpty())
        return NULL;

    for (int i = 0; i < MAX_PPMXL_CACHE; i++)
    {
        if (pCache[i].regNo == gscReg)
        {
            pCache[i].timer = QDateTime::currentMSecsSinceEpoch() / 1000.0;
            return(&pCache[i]);
        }

        if (pCache[i].regNo == -1)
            lastFree = i;
        else
        if (pCache[i].timer < t)
        {
            t = pCache[i].timer;
            lastT = i;
        }
    }

    if (lastFree == -1)
    { //  empty some region
        if (lastT == -1)
        { // error
            qDebug("error lastT == -1");
            return(NULL);
        }
        pCache[lastT].regNo = -1;
        pCache[lastT].count = 0;
        free(pCache[lastT].data);
        pCache[lastT].data = NULL;

        lastFree = lastT;
    }

    data = &pCache[lastFree];

    double d1 = RAD2DEG(cGSCReg.gscRegionSector[gscReg].DecMin);
    double d2 = RAD2DEG(cGSCReg.gscRegionSector[gscReg].DecMax);

    int zNo = (90 + (d1 + d2) / 2) * 10;
    zNo = zNo - (zNo % 75);
    if (zNo > 1725)
        zNo = 1725;

    QString name = m_ppmxlDir + "/" + QString("zone%1/").arg(zNo, 4, 10, QChar('0')) + QString("ppmxl%1.dat").arg(gscReg, 4, 10, QChar('0'));

    SkFile f(name);

    if (f.open(SkFile::ReadOnly))
    {
        int size = f.size();
        data->regNo = gscReg;
        data->count = size / sizeof(ppmxl_t);
        data->data = (ppmxl_t *)malloc(size);
        data->timer = QDateTime::currentMSecsSinceEpoch() / 1000.0;
        f.read((char *)data->data, size);
    }
    else
    {
        return(NULL);
    }

    return(data);
}

