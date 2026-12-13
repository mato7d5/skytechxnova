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

#include "cchartedit.h"

#define CE_MARGIN      24

CChartEdit::CChartEdit(QWidget *parent) :
    QWidget(parent)
{
}

///////////////////////////////////////////////////////
void CChartEdit::setValues(magRange_t *data, int count)
///////////////////////////////////////////////////////
{
    for (int i = 0; i < count; i++)
    {
        magRange_t r;

        r.fromFov = data[i].fromFov;
        r.mag = data[i].mag;

        tData.append(r);
    }
}

//////////////////////////////////////////
void CChartEdit::paintEvent(QPaintEvent *)
//////////////////////////////////////////
{
    QPainter p(this);

    p.setPen(Qt::black);
    p.setBrush(Qt::darkGray);
    p.drawRect(0, 0, width() - 1, height() - 1);

    QRect rc(CE_MARGIN, CE_MARGIN, width() - CE_MARGIN * 2, height() - CE_MARGIN * 2);

    p.setBrush(Qt::NoBrush);
    p.drawRect(rc);
    rc.adjust(1, 1, 0, 0);

    float deltaX = rc.width() / 90.f;
    float x;

    p.setBrush(Qt::white);
    for (int i = 0; i < tData.count(); i++)
    {
        x = rc.left() + R2D(tData[i].fromFov) * deltaX;

        p.setPen(QPen(Qt::black, 1, Qt::DotLine));
        p.drawLine(x, rc.top(), x, rc.bottom());

        p.setPen(Qt::lightGray);
        p.drawEllipse(QPoint(x, tData[i].mag * 12), 3, 3);
    }
}
