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

#include "csatellitesearch.h"
#include "ui_csatellitesearch.h"
#include "skcore.h"
#include "csgp4.h"
#include "castro.h"

CSatelliteSearch::CSatelliteSearch(mapView_t *view, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CSatelliteSearch)
{
    ui->setupUi(this);
    m_mapView = view;

    for (int i = 0; i < sgp4.count(); i++)
    {
        satellite_t s;

        if (sgp4.tleItem(i)->used && sgp4.solve(i, m_mapView, &s))
        {
            ui->listView->addRow(sgp4.getName(i), i, s.elevation > 0);
        }
    }

    ui->widget->setModel(ui->listView->getModel(), 0);
    connect(ui->widget, SIGNAL(sigSetSelection(QModelIndex&)), this, SLOT(slotSelChange(QModelIndex&)));
}

CSatelliteSearch::~CSatelliteSearch()
{
    delete ui;
}

void CSatelliteSearch::on_pushButton_2_clicked()
{
    done(DL_CANCEL);
}

void CSatelliteSearch::on_listView_doubleClicked(const QModelIndex &)
{
    on_pushButton_clicked();
}

void CSatelliteSearch::on_pushButton_clicked()
{
    int index = ui->listView->getCustomData(ui->listView->getSelectionIndex()).toInt();

    radec_t rd;
    satellite_t s;

    if (!sgp4.solve(index, m_mapView, &s))
    {
        msgBoxError(this, "Error - Cannot compute!!!");
        return;
    }

    cAstro.setParam(m_mapView);
    cAstro.convAA2RDRef(s.azimuth, s.elevation, &rd.Ra, &rd.Dec);  

    m_ra = rd.Ra;
    m_dec = rd.Dec;
    m_fov = getOptObjFov(0, 0, D2R(2.5));

    m_mapObj.type = MO_SATELLITE;
    m_mapObj.par1 = index;
    m_mapObj.par2 = 0;

    done(DL_OK);
}

void CSatelliteSearch::slotSelChange(QModelIndex &index)
{
    ui->listView->selectionModel()->select(index, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    ui->listView->scrollTo(index);
}
