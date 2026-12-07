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

#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "cmapview.h"
#include "cskpainter.h"

typedef struct
{
    double  azm;
    QString name;
} bkNames_t;

class CBackground
{
public:
    explicit CBackground();
    ~CBackground();

    bool loadBackground(QString name);
    bool makeHorizon(QList <QPointF> *list, double *alt);
    void resetBackground(void);
    void renderHorizonBk(mapView_t *mapView, CSkPainter *pPainter, QImage *pImg);

public:
    QString            textureName;
    bool               isTexture;
    bool               isValid;
    double             altHorizon[360];
    QMap <int, double> altMap;
    QList <bkNames_t>  bkNames;

    QImage  *bkTexture;

private:
    int split(radec_t *triangle, double top, double bottom, radec_t *out);
    int splitY(int countIn, radec_t *in, double y, double side, radec_t *out);
    void intersect(double y, radec_t &v1, radec_t &v2, radec_t *out);
    void renderTexture(mapView_t *mapView, CSkPainter *p, QImage *pImg);
};

extern CBackground background;

#endif // BACKGROUND_H
