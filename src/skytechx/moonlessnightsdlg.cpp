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

#include "moonlessnightsdlg.h"
#include "ui_moonlessnightsdlg.h"
#include "skutils.h"

MoonlessNightsDlg::MoonlessNightsDlg(QWidget *parent, mapView_t *view) :
    QDialog(parent),
    ui(new Ui::MoonlessNightsDlg)
{
    ui->setupUi(this);
    m_view = *view;  
    m_startJD = m_jd = getStartOfDay(view->jd, view->geo.tz);
    fillList();

    connect(ui->widget, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(on_pushButton_2_clicked()));
}

MoonlessNightsDlg::~MoonlessNightsDlg()
{
    delete ui;
}

void MoonlessNightsDlg::fillList()
{
    CAstro ast;
    double jd = m_startJD;

    ui->widget->removeAll();

    for (int i = 0; i < 90; i++)
    {
        orbit_t moon;

        m_view.jd = jd + i;
        ast.setParam(&m_view);
        ast.calcPlanet(PT_MOON, &moon);

        if ((moon.phase * 100.) < ui->spinBox->value())
        {
            ui->widget->addRow(getStrDate(m_view.jd, m_view.geo.tz) + " " + getTimeZone(m_view.geo.tz), m_view.jd);
        }
    }
}

void MoonlessNightsDlg::on_pushButton_3_clicked()
{
    fillList();
}

void MoonlessNightsDlg::on_pushButton_clicked()
{
    done(DL_CANCEL);
}

void MoonlessNightsDlg::on_pushButton_2_clicked()
{
    int index = ui->widget->getSelectionIndex();
    if (index == -1)
    {
        return;
    }
    m_jd = ui->widget->getCustomData(index).toDouble();
    done(DL_OK);
}

void MoonlessNightsDlg::on_pushButton_4_clicked()
{
    QDateTime dt;

    jdConvertJDTo_DateTime(m_startJD, &dt);
    dt = dt.addMonths(-1);
    m_startJD = jdGetJDFrom_DateTime(&dt);

    fillList();
}

void MoonlessNightsDlg::on_pushButton_5_clicked()
{
    QDateTime dt;

    jdConvertJDTo_DateTime(m_startJD, &dt);
    dt = dt.addMonths(1);
    m_startJD = jdGetJDFrom_DateTime(&dt);

    fillList();
}
