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

#include "cmultiprogress.h"
#include "QtGui"
#include <algorithm>
#include <functional>

CMultiProgress::CMultiProgress(QWidget *parent) :
    QWidget(parent)
{
}


void CMultiProgress::paintEvent(QPaintEvent *)
{
    QPainter p(this);  

    p.fillRect(rect(), QColor(255, 255, 255));

    QList <int> tList;
    QMap <qint64, int>::iterator i;
    for (i = tMap.begin(); i != tMap.end(); ++i)
    {
        tList.append(i.value());
    }

    std::sort(tList.begin(), tList.end(), std::greater<int>());

    float delta = width() / 100.0;

    for (int i = 0; i < tList.count(); i++)
    {
        QColor col;

        if ((i % 2) == 0)
            col = QColor(32, 32, 128);
        else
            col = QColor(64, 64, 200);

        p.fillRect(0, 0, tList[i] * delta, height(), col);
    }

    p.setBrush(Qt::NoBrush);
    p.setPen(QColor(32, 32, 32));
    p.drawRect(rect());
}



// value 0..100
void CMultiProgress::setProgressValue(qint64 id, int value)
{
    if (value <= 0)
    {
        tMap.remove(id);

        if (tMap.count() == 0)
            qDebug("MultiProgress is empty.");

        update();
        return;
    }

    if (tMap[id] == value)
        return;

    tMap[id] = value;

    update();
}
