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

#ifndef CONSTELLATION_H
#define CONSTELLATION_H

#include "skcore.h"
#include "transform.h"

#include <QtCore>
#include <QtGui>

#include "cskpainter.h"

typedef struct
{  
    radec_t pt;      // NOTE: now is not used
    qint32 cmd;     // 0-data, 1-main line to, 2-sec. line to
    short region;  // tyc region star
    int   index;   // index to tyc star
} constelLine_t;

QStringList constGetNameList();
void constLoad(void);
void getConstPosition(int index, double &ra, double &dec);
void constLinesLoad(QString name);
void constRenderConstelationLines(QPainter *p, const mapView_t *view);
void constRenderConstellationBnd(QPainter *p, mapView_t *view);
void constRenderConstellationNames(CSkPainter *p, mapView_t *view);
void constRenderConstelationLines2Edit(QPainter *p, mapView_t *view);
int constWhatConstel(double Ra, double Dec, double epoch);
bool constFind(QString name, double &ra, double &dec, double &fov, double jd);
QList <constelLine_t> *constGetLinesList(void);

void loadConstelNonLatinNames(const QString &name);
QString constGetName(int index, int type, bool addNonLatin = false);

extern QList <constelLine_t> tConstLines;

#endif // CONSTELLATION_H
