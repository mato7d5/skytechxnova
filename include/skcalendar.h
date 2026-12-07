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

#ifndef SKCALENDAR_H
#define SKCALENDAR_H

#include <QCalendarWidget>

class SkCalendar : public QCalendarWidget
{
public:
    SkCalendar(QWidget *parent = 0) : QCalendarWidget(parent) {}
    void setSelectedTime(const QTime &time) { m_time = time; updateCells();  }

private:
    QTime m_time;

protected:
    void paintCell(QPainter *painter, const QRect &rect, const QDate &date) const
    {
        if (date == QCalendarWidget::selectedDate())
        {
            const int height = 4;

            painter->fillRect(rect, Qt::blue);
            painter->save();
            painter->setPen(Qt::white);
            painter->drawText(rect, Qt::AlignCenter, QString::number(date.day()));

            int mins = m_time.hour() * 60 + m_time.minute();

            QRect rcBar(rect.left() + 1, rect.bottom() - height, rect.width() - 2, height);
            painter->fillRect(rcBar, Qt::yellow);

            int w = mins * (rcBar.width() / 1440.0);
            QRect rcProgress(rcBar.left(), rcBar.top(), w, rcBar.height());
            painter->fillRect(rcProgress, Qt::red);

            painter->restore();
        }
        else
        {
            QCalendarWidget::paintCell(painter, rect, date);
        }
    }
};

#endif // SKCALENDAR_H

