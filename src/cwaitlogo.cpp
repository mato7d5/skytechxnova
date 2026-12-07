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

#include "cwaitlogo.h"

CWaitLogo::CWaitLogo(QWidget *parent, QColor c1, int width) :
    QWidget(parent)
{
    move(0, 0);
    resize(parent->size());

    m_angle = 0;
    m_c1 = c1;
    m_width = width;

    QTimer *t = new QTimer(this);
    connect(t, SIGNAL(timeout()), this, SLOT(updateTime()));
    t->start(50);
}

void CWaitLogo::paintEvent(QPaintEvent *)
{
    QPainter p(this);

    p.setRenderHint(QPainter::Antialiasing, true);

    int       r = (width() / 2) - 2;
    int      cx = width() / 2;
    int      cy = height() / 2;

    p.setPen(QPen(m_c1, m_width));

    p.drawEllipse(QPoint(cx, cy), 2, 2);
    p.drawEllipse(QPoint(cx, cy), r, r);

    p.save();
    p.translate(cx, cy);
    for (int i = 0; i < 360; i += 30)
    {
        p.drawLine(0, -(r * 0.85), 0, -(r * 0.90));
        p.rotate(30);
    }
    p.restore();

    p.save();
    p.translate(cx, cy);
    p.rotate(m_angle);
    p.drawLine(0, r * 0.2, 0, -(r * 0.8));
    p.restore();
}


void CWaitLogo::updateTime()
{
    m_angle += 10;
    m_angle %= 360;
    update();
}
