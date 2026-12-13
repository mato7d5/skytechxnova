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

#include "cgeohash.h"

#include <QDebug>

static quint64 doubleToUInt64(double val)
{
    quint64 i64;

    memcpy(&i64, &val, sizeof(i64));

    return i64;
}

CGeoHash::CGeoHash()
{
}

quint64 CGeoHash::calculate(geoPos_t* geoPos)
{
    quint64 hash = 0;

    hash += qHash(doubleToUInt64(geoPos->alt));
    hash += qHash(doubleToUInt64(geoPos->lat));
    hash += qHash(doubleToUInt64(geoPos->lon));
    hash += qHash(doubleToUInt64(geoPos->press));
    hash += qHash((quint64)geoPos->useAtmRefraction);
    hash += qHash(doubleToUInt64(geoPos->sdlt));
    hash += qHash(doubleToUInt64(geoPos->temp));
    hash += qHash(doubleToUInt64(geoPos->tz));
    hash += qHash(doubleToUInt64(geoPos->tzo));

    qDebug() << hash << geoPos->name;

    return hash;
}
