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

#include "castcomsearch.h"
#include "ui_castcomsearch.h"
#include "casterdlg.h"
#include "ccomdlg.h"

CAstComSearch::CAstComSearch(QWidget *parent, double jd, bool isComet) :
    QDialog(parent),
    ui(new Ui::CAstComSearch)
{
    ui->setupUi(this);
    m_bComet = isComet;

    if (!isComet)
    {
        setWindowTitle(tr("Search a asteroid"));
        for (int i = 0; i < tAsteroids.count(); i++)
        {
            asteroid_t *a = &tAsteroids[i];

            if (!a->selected)
                continue;

            astSolve(a, jd);

            ui->treeView->addRow(a->name, a->orbit.mag, (qint64)a, a->orbit.lAlt > 0, i);
        }
    }
    else
    {
        setWindowTitle(tr("Search a comet"));

        for (int i = 0; i < tComets.count(); i++)
        {
            comet_t *a = &tComets[i];

            if (!a->selected)
                continue;

            comSolve(a, jd);

            ui->treeView->addRow(a->name, a->orbit.mag, (qint64)a, a->orbit.lAlt > 0, i);
        }
    }

    ui->widget->setModel(ui->treeView->getModel(), 0);
    connect(ui->widget, SIGNAL(sigSetSelection(QModelIndex&)), this, SLOT(slotSelChange(QModelIndex&)));

    ui->treeView->setHeaderSize(180, 80);
}

CAstComSearch::~CAstComSearch()
{
    delete ui;
}

void CAstComSearch::changeEvent(QEvent *e)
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

void CAstComSearch::slotSelChange(QModelIndex &index)
{
    ui->treeView->selectionModel()->select(index, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    ui->treeView->scrollTo(index);
}

/////////////////////////////////////////////
void CAstComSearch::on_pushButton_2_clicked()
/////////////////////////////////////////////
{
    done(DL_CANCEL);
}

///////////////////////////////////////////
void CAstComSearch::on_pushButton_clicked()
///////////////////////////////////////////
{
    QVariant data = ui->treeView->getSelectedData();
    QVariant index = ui->treeView->getSelectedData(2);

    if (!data.isValid())
    {
        return;
    }

    if (!m_bComet)
    {
        asteroid_t *a = (asteroid_t *)data.toLongLong();
        m_fov = AST_ZOOM;
        m_rd.Ra = a->orbit.lRD.Ra;
        m_rd.Dec = a->orbit.lRD.Dec;

        m_mapObj.type = MO_ASTER;
        m_mapObj.par1 = index.toInt();
        m_mapObj.par2 = (qint64)a;
    }
    else
    {
        comet_t *a = (comet_t *)data.toLongLong();
        m_fov = COM_ZOOM;
        m_rd.Ra = a->orbit.lRD.Ra;
        m_rd.Dec = a->orbit.lRD.Dec;

        m_mapObj.type = MO_COMET;
        m_mapObj.par1 = index.toInt();
        m_mapObj.par2 = (qint64)a;
    }  

    done(DL_OK);
}


void CAstComSearch::on_treeView_doubleClicked(const QModelIndex &)
{
    on_pushButton_clicked();
}
