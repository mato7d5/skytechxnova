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

#include "cfontcolorbutton.h"

CFontColorButton::CFontColorButton(QWidget *parent) :
    QPushButton  (parent)
{
    setText("");
}


void CFontColorButton::setFontColor(const QFont font, const QColor color)
{
    m_font = font;
    m_color = color;

    setFont(m_font);
    QFont f = m_font;

    f.setPixelSize(12);
    setFont(f);
}

void CFontColorButton::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    QPixmap  pix(24, 24);

    pix.fill(m_color);

    QPainter pt;

    pt.begin(&pix);
    pt.setPen(Qt::black);
    pt.setBrush(Qt::NoBrush);
    pt.drawRect(0, 0, pix.width() - 1, pix.height() - 1);
    pt.end();

    QPushButton::paintEvent(e);

    setText("ABC abc");
    setIcon(QIcon(pix));
}
