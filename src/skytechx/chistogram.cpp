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

#include "chistogram.h"

#include <QPainter>
#include <QDebug>

CHistogram::CHistogram(QWidget *parent) : QWidget(parent)
{
}


void CHistogram::setData(int *histogram)
{
    memcpy(m_histogram, histogram, sizeof(m_histogram));

    m_min = 0xffffffff;
    m_max = 0;
    for (int i = 0; i < 255; i++) {
        if (histogram[i] > m_max) m_max = histogram[i];
        if (histogram[i] < m_min) m_min = histogram[i];
    }
    update();
}

void CHistogram::paintEvent(QPaintEvent *)
{
    QPainter p(this);  

    double deltay = (m_max - m_min) / (double)height();
    double deltax = width() / 256.;
    double dy = height() / 8.;
    double dx = width() / 8.;

    p.fillRect(rect(), Qt::black);

    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(Qt::darkGray, 1, Qt::DotLine));
    for (int i = 0; i < 8; i++) {
        p.drawLine(0, i * dy, width(), i * dy);
        p.drawLine(i * dx, 0, i * dx, height());
    }
    p.setRenderHint(QPainter::Antialiasing, false);

    double x = 0;
    for (int i = 0; i < 256; i++) {
        int h = (m_histogram[i] / deltay);
        p.fillRect(QRectF(x, height(), deltax, -h), Qt::white);
        x += deltax;
    }  
}

