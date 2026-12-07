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

#ifndef CSATELLITEEVENT_H
#define CSATELLITEEVENT_H

#include "cmapview.h"

#include <QDialog>
#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QWheelEvent>

class CSatelliteChartWidget : public QWidget
{
    Q_OBJECT
public:
    CSatelliteChartWidget(QWidget *parent, QLabel *label);
    void setData(const mapView_t *view, int planet);

protected:
    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *e);
    void wheelEvent(QWheelEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *);

    void calculate(int height);

private:

    typedef struct
    {
        double jd;
        double x;
        double z;
    } chart_t;

    bool clipLine(int x1, int y1, int x2, int y2, int left, int right, QLine &line, bool &hidden)
    {
        if (x1 > x2)
        {
            qSwap(x1, x2);
            qSwap(y1, y2);
        }

        if (x2 < left || x1 > right)
        {
            hidden = false;
            return false;
        }

        if (x1 <= left && x2 >= left)
        {
            line = QLine(x1, y1, left - 1, y1);
            hidden = false;
            return true;
        }

        if (x1 <= right && x2 >= right)
        {
            line = QLine(right + 1, y2, x2, y2);
            hidden = false;
            return true;
        }

        if (x1 >= left && x2 <= right)
        {
            hidden = true;
            return true;
        }

        hidden = false;
        return false;
    }

    bool      m_drag;
    QPoint    m_lastPoint;

    double    m_yScale;
    double    m_jd;
    double    m_xScale;
    double    m_step;
    int       m_satCount;
    int       m_planet;
    mapView_t m_view;
    QList <chart_t> m_data[10];
    QLabel   *m_label;
};


namespace Ui {
class CSatelliteEvent;
}

class CSatelliteEvent : public QDialog
{
    Q_OBJECT

public:
    explicit CSatelliteEvent(QWidget *parent, const mapView_t *view);
    ~CSatelliteEvent();

private slots:
    void on_comboBox_currentIndexChanged(int index);

    void on_pushButton_3_clicked();

    void on_checkBox_toggled(bool checked);

private:
    Ui::CSatelliteEvent *ui;
    mapView_t m_view;
    CSatelliteChartWidget *m_chart;
};

#endif // CSATELLITEEVENT_H
