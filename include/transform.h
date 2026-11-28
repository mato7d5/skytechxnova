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

#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "skcore.h"
#include "cmapview.h"
#include "castro.h"


void trfCreateMatrixView(CAstro *ast, mapView_t *mapView, double w, double h);
void rtfCreateOrthoView(double w, double h, double nearPlane, double farPlane, double scale, const QVector3D &translate, double yaw, double pitch, bool lookAt = false);

void trfRaDecToPointNoCorrect(const radec_t *rd, SKPOINT *p);
void trfRaDecToPointNoCorrect(radec_t *rd, SKPOINT *p, SKMATRIX *mat);

void trfRaDecToPointCorrectFromTo(const radec_t *rd, SKPOINT *p, double jdFrom, double jdTo);

bool trfProjectLine(SKPOINT *p1, SKPOINT *p2);
bool trfProjectLine(SKPOINT *p1, SKPOINT *p2, SKPOINT &out1, SKPOINT &out2);
void trfProjectLineNoCheck(SKPOINT *p1, SKPOINT *p2);
bool trfProjectPoint(SKPOINT *p);
void trfProjectPointNoCheck(SKPOINT *p);
void trfProjectPointNoCheckDbl(SKPOINT *p, double &x, double &y);
bool trfProjectLine(SKPOINT *p1, SKPOINT *p2, QPointF *out);

void trfGetScreenSize(int &width, int &height);
bool trfPointOnScr(int x, int y, double rad = 0);
bool trfCheckRDPolygonVis(radec_t *rd, int count);

void trfGetCenter(double &sx, double &sy);

SKPLANE *trfGetFrustum(void);
SKMATRIX *trfGetTranfMatrix(void);

void trfRestore(void);
void trfSave(void);

int trfGetArcSecToPix(float size);
double trfGetAngleToNPole(double ra, double dec, double epoch = JD2000);
double trfGetAngleToEast(double ra, double dec, double epoch = JD2000);
double trfGetAngleDegFlipped(double ang);
void trfRotate2dPt(float *tx,float *ty,float cx,float cy,float s,float c);
double trfGetPosAngle(double R1,double D1,double R2,double D2);

void trfSetTransform(SKMATRIX *trans, SKMATRIX *proj, SKMATRIX *view, SKMATRIX *fvp);

void trfConvScrPtToXY(double sx, double sy, double &x, double &y);

#endif // TRANSFORM_H
