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

#include "cstarexample.h"
#include "skcore.h"
#include "setting.h"

#include <QPainter>

CStarExample::CStarExample(QWidget *parent) : QFrame(parent)
{
}

void CStarExample::setStars(const QString &name, setting_t *set)
{
    m_sr.open(name);
    m_sr.setConfig(set);
    repaint();
}

void CStarExample::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    SKPOINT pt;
    float   mag = 1;

    m_sr.setMaxMag(6);

    int off = width() / 7.;

    pt.sx = off / 2;
    pt.sy = height() / 2;

    p.fillRect(rect(), Qt::black);

    for (int i = 0; i < 7; i++)
    {
        m_sr.renderStar(&pt, i + 1, mag, &p);
        pt.sx += off;
    }
}

