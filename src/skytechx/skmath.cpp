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

#include <math.h>

#include "skmath.h"

//////////////////////////////////////
void rangeDbl(double *val, double rng)
//////////////////////////////////////
{
    *val -= floor(*val / rng) * rng;
}

////////////////////////////////////////////////////////
void xyz2sph(const QVector3D &vec, double &l, double &b)
////////////////////////////////////////////////////////
{
    double rho = POW2(vec.x()) + POW2(vec.y());

    if (rho > 0)
    {
        l = atan2(vec.y(), vec.x());
        rangeDbl(&l, R360);
        b = atan2(vec.z(), sqrt(rho));
    }
    else
    {
        l = 0.0;
        if (vec.z() == 0.0)
        {
            b = 0.0;
        }
        else
        {
            b = (vec.z() > 0.0) ? MPI/2. : -MPI/2.;
        }
    }
}
