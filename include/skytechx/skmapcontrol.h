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

#ifndef SKMAPCONTROL_H
#define SKMAPCONTROL_H

#include <QWidget>
#include <QPainter>
#include <QVector2D>
#include <QTimer>
#include <QTime>
#include <QElapsedTimer>

class SkMapControl : public QWidget
{
    Q_OBJECT
public:
    explicit SkMapControl(QWidget *parent = 0);

protected:
    void paintEvent(QPaintEvent *);

    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseDoubleClickEvent(QMouseEvent *e);

private:
    QRect getZoomRect();
    QRect getRotateRect();
    QRect getMoveRect();

    QRect getMoveControl();
    QRect getRotateControl();
    QRect getZoomControl();

    int       m_axis;
    bool      m_firstMove;
    double    m_zoom;
    double    m_rotate;
    QVector2D m_move;

    QPoint m_lastPos;
    bool   m_drag;
    int    m_ctrl;

    QTimer *m_timer;
    QElapsedTimer m_time;

    double m_minOpacity;
    double m_opacity;

signals:
    void sigChange(const QVector2D &move, double rotate, double zoom);

public slots:
    void timeUpdate();
};

#endif // SKMAPCONTROL_H
