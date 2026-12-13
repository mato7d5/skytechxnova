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

#include "smartlabeling.h"
#include "cskpainter.h"
#include "setting.h"
#include <algorithm>

SmartLabeling g_labeling;

SmartLabeling::SmartLabeling()
{
}

void SmartLabeling::clear()
{
    m_list.clear();
}

void SmartLabeling::addLabel(const QPoint &point, int distance, const QString &text, int fontId, int defaultAlign, int allowedAlign, double opacity)
{
    SmartLabel label;

    label.m_point = point;
    label.m_distance = distance;
    label.m_text = text;
    label.m_fontId = fontId;
    label.m_defaultAlign = defaultAlign;
    label.m_allowedAlign = allowedAlign;
    label.m_opacity = opacity;

    m_list.append(label);
}

QRect SmartLabeling::renderLabel(CSkPainter *painter, const QPoint &point, float offset, const QString &text, int fontId, int align, bool render, double opacity)
{
    QFont fnt;

    if (fontId == -1)
    {
        fnt = painter->font();
    }
    else
    {
        fnt = setFonts[fontId];
    }

    QFontMetrics fm(fnt);
    QRect trc = fm.boundingRect(text);
    int x = point.x();
    int y = point.y();

    trc.moveLeft(x);
    trc.moveBottom(y); 

    switch (align)
    {
    case RT_CENTER:
    {
        trc.moveCenter(QPoint(x, y));
        break;
    }
    case RT_TOP:
    {
        trc.moveLeft(x - trc.width() / 2);
        trc.moveBottom(y - offset);
        break;
    }
    case RT_TOP_RIGHT:
    {
        int offset2 = 0.5 * sqrt(POW2(offset) + POW2(offset));
        trc.moveLeft(x + offset2);
        trc.moveBottom(y - offset2);
        break;
    }
    case RT_TOP_LEFT:
    {
        int offset2 = 0.5 * sqrt(POW2(offset) + POW2(offset));
        trc.moveRight(x - offset2);
        trc.moveBottom(y - offset2);
        break;
    }
    case RT_BOTTOM_RIGHT:
    {
        int offset2 = 0.5 * sqrt(POW2(offset) + POW2(offset));
        trc.moveLeft(x + offset2);
        trc.moveTop(y + offset2);
        break;
    }
    case RT_BOTTOM_LEFT:
    {
        int offset2 = 0.5 * sqrt(POW2(offset) + POW2(offset));
        trc.moveRight(x - offset2);
        trc.moveTop(y + offset2);
        break;
    }
    case RT_BOTTOM:
    {
        trc.moveLeft(x - trc.width() / 2);
        trc.moveTop(y + offset);
        break;
    }
    case RT_RIGHT:
    {
        trc.moveLeft(x + offset);
        trc.moveTop(y - trc.height() / 2);
        break;
    }
    case RT_LEFT:
    {
        trc.moveRight(x - offset);
        trc.moveTop(y - trc.height() / 2);
        break;
    }
    }
    trc.adjust(-1, -1 ,1 ,1);

    if (render)
    {
        /*
        double x = trc.center().x() - painter->device()->width() / 2;
        double y = trc.center().y() - painter->device()->height() / 2;
        double op = 1 - (sqrt(POW2(x) + POW2(y)) / painter->device()->width() * 2);

        painter->setOpacity(op);
        */

        if (fontId != -1)
        {
            setSetFont(fontId, painter);
            setSetFontColor(fontId, painter);
        }
        painter->setOpacity(opacity);
        painter->drawText(trc, Qt::AlignCenter, text);    
        painter->setOpacity(1);
    }
    //painter->drawRect(trc);

    return trc;
}

int SmartLabeling::getAlign(int align)
{
    switch (align)
    {
    case SL_AL_CENTER:
        return RT_CENTER;

    case SL_AL_BOTTOM_RIGHT:
        return RT_BOTTOM_RIGHT;

    case SL_AL_TOP_RIGHT:
        return RT_TOP_RIGHT;

    case SL_AL_BOTTOM_LEFT:
        return RT_BOTTOM_LEFT;

    case SL_AL_TOP_LEFT:
        return RT_TOP_LEFT;

    case SL_AL_BOTTOM:
        return RT_BOTTOM;

    default:
        qDebug() << "SmartLabeling::getAlign() invalid align!!!";
    }

    return RT_CENTER;
}

void SmartLabeling::render(CSkPainter *painter)
{
    if (!g_skSet.map.smartLabels)
    {
        foreach (const SmartLabel &label, m_list)
        {
            setSetFont(label.m_fontId, painter);
            setSetFontColor(label.m_fontId, painter);

            renderLabel(painter, label.m_point, label.m_distance, label.m_text, label.m_fontId, label.m_defaultAlign, true, label.m_opacity);
        }
    }
    else
    {
        std::sort(m_list.begin(), m_list.end(), sortFnc);
        QList <QRect> doneList;

        foreach (const SmartLabel &label, m_list)
        {
            if (label.m_allowedAlign != SL_AL_FIXED)
            {
                break;
            }
            doneList << renderLabel(painter, label.m_point, label.m_distance, label.m_text, label.m_fontId, getAlign(label.m_defaultAlign), true, label.m_opacity);
        }

        foreach (const SmartLabel &label, m_list)
        {
            if (label.m_allowedAlign == SL_AL_FIXED)
            {
                continue;
            }

            bool done = false;

            for (int a = SL_AL_BOTTOM_LEFT - 1; a <= SL_AL_TOP_RIGHT; a++)
            {
                int align;

                if (done)
                {
                    break;
                }

                if (a == 1)
                    align = getAlign(label.m_defaultAlign);
                else
                    align = getAlign(a);

                for (int d = 0; d < label.m_distance; d += 2)
                {
                    QRect rc = renderLabel(painter, label.m_point, label.m_distance + d, label.m_text, label.m_fontId, align, false, label.m_opacity);

                    int hits = 0;
                    foreach (const QRect &rect, doneList)
                    {
                        if (rect.intersects(rc))
                        {
                            hits++;
                        }
                    }

                    if (hits == 0)
                    {
                        doneList << renderLabel(painter, label.m_point, label.m_distance + d, label.m_text, label.m_fontId, align, true, label.m_opacity);
                        done = true;
                        break;
                    }
                }
            }

            if (!done)
            {
                doneList << renderLabel(painter, label.m_point, label.m_distance, label.m_text, label.m_fontId, getAlign(label.m_defaultAlign), true, label.m_opacity);
            }
        }
    }
}

