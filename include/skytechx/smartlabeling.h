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

#ifndef SMARTLABELING_H
#define SMARTLABELING_H

#include <QPoint>
#include <QList>
#include <QRect>

class CSkPainter;

#define RT_CENTER         0
#define RT_TOP            1
#define RT_TOP_RIGHT      2
#define RT_RIGHT          3
#define RT_BOTTOM_RIGHT   4
#define RT_BOTTOM         5
#define RT_BOTTOM_LEFT    6
#define RT_LEFT           7
#define RT_TOP_LEFT       8

#define SL_AL_FIXED          0
#define SL_AL_CENTER         1
#define SL_AL_BOTTOM_LEFT    2
#define SL_AL_TOP_LEFT       3
#define SL_AL_BOTTOM_RIGHT   4
#define SL_AL_BOTTOM         5
#define SL_AL_TOP_RIGHT      6
#define SL_AL_ALL           10

class SmartLabel
{
public:
    QPoint  m_point;
    int     m_distance;
    int     m_defaultAlign;
    int     m_allowedAlign;
    QString m_text;
    int     m_fontId;

    QRect   m_rect;
    bool    m_done;
    double  m_opacity;
};

class SmartLabeling
{
public:
    SmartLabeling();
    void clear();
    void addLabel(const QPoint &point, int distance, const QString &text, int fontId, int defaultAlign, int allowedAlign, double opacity = 1.0);
    QRect renderLabel(CSkPainter *painter, const QPoint &point, float offset, const QString &text, int fontId, int align, bool render = true, double opacity = 1.0);
    void render(CSkPainter *painter);

private:
    QList <SmartLabel> m_list;
    QList <QRect>      doneList;

    static bool sortFnc(const SmartLabel &a, const SmartLabel &b)
    {
        return a.m_allowedAlign < b.m_allowedAlign;
    }
    int getAlign(int align);
};

extern SmartLabeling g_labeling;

#endif // SMARTLABELING_H
