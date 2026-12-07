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

#ifndef CSEARCH_H
#define CSEARCH_H

#include "skcore.h"
#include "cmapview.h"
#include "castro.h"
#include "transform.h"
#include "cdso.h"
#include "constellation.h"
#include "tycho.h"
#include "mapobj.h"

#define SS_ALL          "'**'"
#define SS_PLANET       "'PL'"
#define SS_STAR         "'ST'"
#define SS_STAR_NAME    "'SN'"
#define SS_POS          "'PS'"
#define SS_CONSTEL      "'CN'"
#define SS_DSO          "'DO'"
#define SS_ART_SAT      "'AS'"
#define SS_ASTER        "'AT'"
#define SS_COMET        "'CO'"
#define SS_LUNAR_FEAT   "'LF'"
#define SS_SHOWER       "'MS'"
#define SS_VOT          "'VO'"

#define SS_CHECK_OR(a, str)     (!str.compare(a) || !str.compare(SS_ALL))

class CSearch
{
public:
    CSearch();
    static bool search(mapView_t *mapView, QString str, double &ra, double &dec, double &fov, mapObj_t &obj);
};

#endif // CSEARCH_H
