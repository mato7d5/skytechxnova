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

#include "cfinderedit.h"
#include "ui_cfinderedit.h"
#include "skcore.h"

CFinderEdit::CFinderEdit(QWidget *parent, bool isNew, const QString &name, double mag, double fov) :
    QDialog(parent),
    ui(new Ui::CFinderEdit)
{
    ui->setupUi(this);

    if (isNew)
    {
        ui->lineEdit_2->setText(tr("Unnamed"));
        ui->doubleSpinBox_4->setValue(10);
        ui->doubleSpinBox_5->setValue(3);

        setWindowTitle(tr("Add new"));
    }
    else
    {
        ui->lineEdit_2->setText(name);
        ui->doubleSpinBox_4->setValue(mag);
        ui->doubleSpinBox_5->setValue(fov);

        setWindowTitle(tr("Edit"));
    }
}

CFinderEdit::~CFinderEdit()
{
    delete ui;
}

void CFinderEdit::on_pushButton_4_clicked()
{
    done(DL_CANCEL);
}

void CFinderEdit::on_pushButton_3_clicked()
{
    if (ui->lineEdit_2->text().isEmpty())
    {
        ui->lineEdit_2->setFocus();
        return;
    }

    m_name = ui->lineEdit_2->text();
    m_mag = ui->doubleSpinBox_4->value();
    m_fov = ui->doubleSpinBox_5->value();

    done(DL_OK);
}
