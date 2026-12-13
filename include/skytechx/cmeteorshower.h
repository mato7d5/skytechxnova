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

#ifndef CMETEORSHOWER_H
#define CMETEORSHOWER_H

#include "skcore.h"
#include "cskpainter.h"
#include "cmapview.h"

#include <QList>

class CMeteorShowerItem
{
public:
    QString name;
    QString source;
    radec_t rd;
    double  jdBegin;
    double  jdMax;
    double  jdEnd;
    QString rate;
    double  speed;
    double  epoch;
};

class CMeteorShower
{
public:  
    CMeteorShower();
    void render(CSkPainter *p, mapView_t*view);
    void load(int year);  
    QStringList getNameList();
    const CMeteorShowerItem *search(const QString &text) const;


private:
    QList <CMeteorShowerItem> m_list;
    int m_year;
};

extern CMeteorShower g_meteorShower;

#endif // CMETEORSHOWER_H

