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

#include "cdlgsrchstarname.h"
#include "ui_cdlgsrchstarname.h"
#include "cnamemagview.h"
#include "precess.h"
#include "jd.h"
#include "castro.h"

CDlgSrchStarName::CDlgSrchStarName(QWidget *parent, const mapView_t *view) :
    QDialog(parent),
    ui(new Ui::CDlgSrchStarName)
{
    ui->setupUi(this);

    for (int i = 0; i < cTYC.tNames.count(); i++)
    {
        int offs = cTYC.tNames[i]->supIndex;
        QString name = cTYC.getStarName(&cTYC.pSupplement[offs]);
        tychoStar_t *tycho = (tychoStar_t *)cTYC.tNames[i];

        double ra = tycho->rd.Ra;
        double dec = tycho->rd.Dec;
        precess(&ra, &dec, JD2000, view->jd);

        double alt, azm;

        CAstro astro;

        astro.setParam(view);
        astro.convRD2AARef(ra, dec, &azm, &alt);

        ui->treeView->addRow(name, cTYC.getVisMag(tycho), (qint64)cTYC.tNames[i], alt > 0);
    }

    ui->treeView->setHeaderSize(180, 60);
}

CDlgSrchStarName::~CDlgSrchStarName()
{
    delete ui;
}

void CDlgSrchStarName::changeEvent(QEvent *e)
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

//////////////////////////////////////////////
void CDlgSrchStarName::on_pushButton_clicked()
//////////////////////////////////////////////
{
    QVariant data = ui->treeView->getSelectedData();

    if (!data.isValid())
    {
        return;
    }

    m_tycho = (tychoStar_t *)data.toLongLong();

    int reg, index;
    if (cTYC.findStar(NULL, TS_TYC, 0, 0, 0, 0, m_tycho->tyc1, m_tycho->tyc2, m_tycho->tyc3, 0, reg, index))
    {
        m_mapObj.type = MO_TYCSTAR;
        m_mapObj.par1 = reg;
        m_mapObj.par2 = index;
    }
    else
    {
        m_mapObj.type = MO_EMPTY;
    }

    done(DL_OK);
}

////////////////////////////////////////////////
void CDlgSrchStarName::on_pushButton_2_clicked()
////////////////////////////////////////////////
{
    done(DL_CANCEL);
}

void CDlgSrchStarName::on_treeView_doubleClicked(const QModelIndex &)
{
    on_pushButton_clicked();
}
