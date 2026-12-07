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

#ifndef HEALPIX_H
#define HEALPIX_H

#include "skcore.h"
#include "hips.h"

class HEALPix
{
public:
    HEALPix();

    void setParam(hipsParams_t *param);
    void getCornerPoints(int level, int pix, SKPOINT *points);
    void neighbours(int nside, qint32 ipix, int *result);
    int  getPix(int level, double ra, double dec);
    void getPixChilds(int pix, int *childs);

private:
    void nest2xyf(int nside, int pix, int *ix, int *iy, int *face_num);
    SKVECTOR toVec3(double fx, double fy, int face);
    void boundaries(qint32 nside, qint32 pix, int step, SKVECTOR *out);
    int ang2pix_nest_z_phi(qint32 nside_, double z, double phi);

    hipsParams_t *m_param;
};

#endif // HEALPIX_H
