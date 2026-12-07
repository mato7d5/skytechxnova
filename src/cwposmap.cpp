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

#include "cwposmap.h"
#include "ui_cwposmap.h"
#include "skcore.h"
#include "cskpainter.h"

CWPosMap::CWPosMap(QWidget *parent, double lon, double lat, QList<QPointF> &list) :
    QDialog(parent),
    ui(new Ui::CWPosMap)
{
    ui->setupUi(this);

    m_pix = new QPixmap("./data/maps/earthmap4k.jpg");
    m_lon = CM_UNDEF;
    m_oldLon = lon;
    m_oldLat = lat;
    m_list = list;

    ui->widget->setOldLonLat(m_oldLon, m_oldLat);
    ui->widget->setPixmap(m_pix);
    ui->widget->setList(list);

    connect(ui->widget, SIGNAL(sigLonLatChange(double,double)), this, SLOT(slotLonLatChanged(double,double)));
    connect(ui->widget, SIGNAL(sigSiteChange(double,double)), this, SLOT(slotSiteChanged(double,double)));
}

CWPosMap::~CWPosMap()
{
    delete ui;
}

void CWPosMap::changeEvent(QEvent *e)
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


//////////////////////////////////////
void CWPosMap::on_pushButton_clicked()
//////////////////////////////////////
{
    done(DL_CANCEL);
}

////////////////////////////////////////
void CWPosMap::on_pushButton_2_clicked()
////////////////////////////////////////
{
    if (m_lon == CM_UNDEF)
    {
        msgBoxError(this, tr("No location selected!"));
        return;
    }

    done(DL_OK);
}

void CWPosMap::slotLonLatChanged(double lon, double lat)
{
    ui->label->setText(getStrLon(D2R(lon)) + "   " + getStrLat(D2R(lat)));
}

void CWPosMap::slotSiteChanged(double lon, double lat)
{
    m_lon = lon;
    m_lat = lat;
}

void CWPosMap::on_pushButton_3_clicked()
{
    ui->widget->resetView();
}
