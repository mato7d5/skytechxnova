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

#ifndef JD_H
#define JD_H

#include <QtCore>

#define B1950     2433282.4235

#define JD2000    2451545.0    // 1.1.2000 12:00 UT
#define JD1900    2415020.0

#define MJD0      2415020.0    // 1.1 1900  0:00 UT
#define JD2MJD(j) ((j) - MJD0)

#define MIN_JD    1721423.5    // 1.1.1
#define MAX_JD    2816787.5    // 1.1.3000

#define HR2DF(x)        ((x) / 24.0)                      // hours to days
#define JD1SEC          (1.0 / 24.0 / 3600.0)             // 1 sec in jd

double jdGetCurrentJD(void);
double jdGetJDFrom_DateTime(QDateTime *t);
void   jdConvertJDTo_DateTime(double JD, QDateTime *t);
double jdGetYearFromJD(double jd);
double jdGetJDFromYear(int year);
double jdGetJDFrom_DateTime(int year, int month, int day);

#endif
