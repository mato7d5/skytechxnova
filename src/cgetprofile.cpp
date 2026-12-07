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

#include "cgetprofile.h"
#include "ui_cgetprofile.h"
#include "csetting.h"

#include <QStandardItemModel>
#include <QDir>

CGetProfile::CGetProfile(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CGetProfile)
{
    ui->setupUi(this);

    QStandardItemModel *m = new QStandardItemModel;
    ui->listView->setModel(m);

    QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/profiles/", "*.dat");
    dir.setFilter(QDir::Files);
    QFileInfoList list = dir.entryInfoList();

    for (int i = -1; i < list.count(); i++)
    {
        QStandardItem *item = new QStandardItem;

        if (i == -1)
        {
            item->setText(tr("Black & white"));
            item->setData("$BLACKWHITE$");

            m->appendRow(item);

            continue;
        }

        QFileInfo fi = list.at(i);

        item->setText(fi.baseName());
        item->setData(fi.baseName());

        m->appendRow(item);
    }

    QModelIndex idx = m->index(0, 0);
    ui->listView->selectionModel()->select(idx, QItemSelectionModel::Select);
}

CGetProfile::~CGetProfile()
{
    delete ui;
}

void CGetProfile::changeEvent(QEvent *e)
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

void CGetProfile::on_pushButton_clicked()
{
    QStandardItemModel *model = (QStandardItemModel *)ui->listView->model();

    QModelIndexList il = ui->listView->selectionModel()->selectedIndexes();
    if (il.count() == 0)
        return;

    QStandardItem *item = model->itemFromIndex(il.at(0));
    m_name = item->data().toString();

    done(DL_OK);
}

void CGetProfile::on_pushButton_2_clicked()
{
    done(DL_CANCEL);
}
