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

#include "cframegradient.h"

CFrameGradient::CFrameGradient(QWidget *parent) :
    QFrame(parent)
{
}

//////////////////////////////////
void CFrameGradient::resetColors()
//////////////////////////////////
{
    m_list.clear();
}

//////////////////////////////////////////////////////
void CFrameGradient::setColorAt(float pos, QColor col)
//////////////////////////////////////////////////////
{
    grad_t grad;

    grad.pos = pos;
    grad.col = col;

    m_list.append(grad);
}

//////////////////////////////////////////////
void CFrameGradient::paintEvent(QPaintEvent *)
//////////////////////////////////////////////
{
    QPainter p(this);
    QLinearGradient grad(0, 0, width() - 1, height() - 1);

    if (m_list.count() == 0)
    {
        grad.setColorAt(0, Qt::black);
    }
    else
    {
        for (int i = 0; i < m_list.count(); i++)
            grad.setColorAt(m_list[i].pos, m_list[i].col);
    }

    p.fillRect(rect(), grad);
}
