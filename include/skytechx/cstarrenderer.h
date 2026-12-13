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

#ifndef CSTARRENDERER_H
#define CSTARRENDERER_H

#include <QtCore>
#include <QtGui>

#include "skcore.h"
#include "csetting.h"

class CStarRenderer
{
public:
    CStarRenderer();
    ~CStarRenderer();
    bool open(QString filename);
    int  renderStar(SKPOINT *pt, int spt, float mag, QPainter *p);
    int  getStarSize(float mag);
    void setMaxMag(float mMag);
    QPixmap getExampleStar(void);
    void setConfig(setting_t *set); // call before open

    static uchar getSPIndex(float bvIndex);

protected:
    QPixmap  *m_halo;
    QList <QPixmap> pStars[8];
    QList <QPixmap> pStarsOrig[8];
    float    maxMag;
    int      numStars;
    int      starSize;
    double   m_starSizeFactor;
    int      m_saturation;
    bool     m_useSpectralTp;
    bool     m_showHalo;
    float    m_haloFactor;
};

extern CStarRenderer   cStarRenderer;

#endif // CSTARRENDERER_H
