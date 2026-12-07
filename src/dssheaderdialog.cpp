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

#include "dssheaderdialog.h"
#include "ui_dssheaderdialog.h"
#include "skcore.h"

#include <QStandardItemModel>
#include <QDebug>

DSSHeaderDialog::DSSHeaderDialog(QWidget *parent, QMap <QString, QString> list) :
    QDialog(parent),
    ui(new Ui::DSSHeaderDialog)
{
    ui->setupUi(this);

    QStandardItemModel *m = new QStandardItemModel(0, 2);

    m->setHeaderData(0, Qt::Horizontal, QObject::tr("Name"));
    m->setHeaderData(1, Qt::Horizontal, QObject::tr("Value"));

    QMap<QString, QString>::iterator i;
    int row = 0;
    for (i = list.begin(); i != list.end(); i++, row++)
    {
        QStandardItem *i0 = new QStandardItem;
        QStandardItem *i1 = new QStandardItem;

        QString key = i.key();

        key.chop(1);

        i0->setText(key);
        i1->setText(i.value());

        m->setItem(row, 0, i0);
        m->setItem(row, 1, i1);
    }

    ui->treeView->setModel(m);

    ui->treeView->header()->resizeSection(0, 150);
    ui->treeView->header()->resizeSection(1, 300);

    ui->treeView->sortByColumn(0, Qt::AscendingOrder);
    ui->treeView->setSortingEnabled(true);

}

DSSHeaderDialog::~DSSHeaderDialog()
{
    delete ui;
}

void DSSHeaderDialog::on_pushButton_clicked()
{
    done(DL_OK);
}
