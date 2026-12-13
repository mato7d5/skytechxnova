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

#ifndef CGSCREG_H
#define CGSCREG_H

#include "skcore.h"
#include <QtCore>

#define NUM_GSC_REGS      9537

#pragma pack(4)

typedef struct
{  
    SKVECTOR p[4];

    double RaMin, DecMin;
    double RaMax, DecMax;
} gscRegion_t;

#pragma pack()

typedef struct regNode_s
{
    struct regNode_s *child[8];
    BBox              bbox;
    QList <int>       tRegList;
} regNode_t;


class CGSCReg
{
public:
    CGSCReg();
    void loadRegions(void);
    void getVisibleRegions(QList <int> *list, SKPLANE *frustum);
    bool isRegionVisible(int reg, SKPLANE *frustum);
    gscRegion_t *getRegion(int reg);
    void resetRegion();
    void setRegion(int region);
    void addPoint(const radec_t &rd);
    void createRegion(int region);
    void createOcTree(void);

    BBox        gscRegionBBox[NUM_GSC_REGS];
    gscRegion_t gscRegionSector[NUM_GSC_REGS];
    uchar       rendered[NUM_GSC_REGS];

protected:    
    void createOcTreeRec(regNode_t *node, int depth);
    regNode_t *createNode(const SKVECTOR *pos, const SKVECTOR &size);
    void getVisibleRec(regNode_t *node);

    regNode_t  *m_head;    

    SKPLANE     *m_frustum;
    QList <int> *m_visList;

    double m_raMin;
    double m_raMax;
    double m_decMin;
    double m_decMax;
};

extern CGSCReg cGSCReg;

#endif // CGSCREG_H
