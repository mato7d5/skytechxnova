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

#include "cdsocomnamesearch.h"
#include "ui_cdsocomnamesearch.h"
#include "cdso.h"
#include "castro.h"

CDSOComNameSearch::CDSOComNameSearch(QWidget *parent, mapView_t *view) :
    QDialog(parent),
    ui(new Ui::CDSOComNameSearch)
{
    ui->setupUi(this);

    for (int i = 0; i < cDSO.tDsoCommonNames.count(); i++)
    {
        dso_t *dso;
        int index;

        if (cDSO.findDSO(cDSO.tDsoCommonNames[i].catName, &dso, index) != -1)
        {
            double ra = dso->rd.Ra;
            double dec = dso->rd.Dec;
            precess(&ra, &dec, JD2000, view->jd);

            double alt, azm;

            CAstro astro;

            astro.setParam(view);
            astro.convRD2AARef(ra, dec, &azm, &alt);

            ui->widget->addRow(cDSO.tDsoCommonNames[i].commonName + QString(" (") + cDSO.tDsoCommonNames[i].catName + ")", i, alt > 0);
        }
    }
    connect(ui->widget, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(on_pushButton_clicked()));
    ui->widget->sort();
}

CDSOComNameSearch::~CDSOComNameSearch()
{
    delete ui;
}


void CDSOComNameSearch::changeEvent(QEvent *e)
{
    QDialog::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

// ok
void CDSOComNameSearch::on_pushButton_clicked()
{
    int index = ui->widget->getSelectionIndex();

    if (index == -1)
    {
        return;
    }

    int id = ui->widget->getCustomData(index).toInt();
    dso_t *dso;
    int tmp;
    if (cDSO.findDSO(cDSO.tDsoCommonNames[id].catName, &dso, tmp) != -1)
    {
        m_ra = dso->rd.Ra;
        m_dec = dso->rd.Dec;
        m_fov = getOptObjFov(dso->sx / 3600., dso->sy / 3600.);

        m_mapObj.type = MO_DSO;
        m_mapObj.par1 = (qint64)dso;
        m_mapObj.par2 = 0;

        done(1);
        return;
    }

    msgBoxError(this, tr("Object not found!"));
    done(0);
}

// cancel
void CDSOComNameSearch::on_pushButton_2_clicked()
{
    done(0);
}

