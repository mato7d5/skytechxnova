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

#ifndef CPLANETALTITUDE_H
#define CPLANETALTITUDE_H

#include "castro.h"
#include "cmapview.h"

#include <QDialog>
#include <QPainter>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>


namespace Ui {
class CPlanetAltitude;
}

class CPlanetAltitude : public QDialog
{
    Q_OBJECT

public:
    explicit CPlanetAltitude(QWidget *parent, mapView_t *view);
    ~CPlanetAltitude();

protected:
    void calculate(double jd);

private slots:
    void cbChanged();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

private:
    Ui::CPlanetAltitude *ui;

    typedef struct
    {
        double date;
        double alt;
    } data_t;

    QChartView *m_chartView;
    mapView_t m_view;
    double m_step;
    double m_jd;
    QList <data_t> m_list[PT_PLANET_COUNT];
    void makeChart();
};

#endif // CPLANETALTITUDE_H
