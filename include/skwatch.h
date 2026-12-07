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

#ifndef SKWATCH_H
#define SKWATCH_H

#include <QWidget>
#include <QPixmap>
#include <QTime>
#include <QPushButton>

#define SKW_BLACK           0
#define SKW_WHITE           1
#define SKW_DIGITAL         2
#define SKW_STOPWATCH       3

class SkStopWatchCtrl;

class SkWatch : public QWidget
{
    Q_OBJECT
public:
    explicit SkWatch(QWidget *parent = 0);
    void render();
    void setTime(const QTime time);
    void setCtrl(SkStopWatchCtrl *ctrl);

public slots:
    void setStyle(int style);
    void updateStopWatch(const QTime &time);

protected:
    void paintEvent(QPaintEvent *e);
    void resizeEvent(QResizeEvent *e);
    int heightForWidth(int w) const;
    QSize sizeHint() const;

private:
    int      m_style;
    QPixmap *m_background;
    QTime    m_time;
    QTime    m_stopWatch;

    SkStopWatchCtrl *m_ctrl;

signals:

public slots:
};


#endif // SKWATCH_H
