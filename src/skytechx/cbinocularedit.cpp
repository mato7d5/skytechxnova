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

#include "cbinocularedit.h"
#include "ui_cbinocularedit.h"
#include "skcore.h"

CBinocularEdit::CBinocularEdit(QWidget *parent, bool isNew, const QString &name, double diam, double mag, double fov) :
    QDialog(parent),
    ui(new Ui::CBinocularEdit)
{
    ui->setupUi(this);

    if (isNew)
    {
        ui->lineEdit->setText(tr("Unnamed"));
        ui->doubleSpinBox->setValue(50);
        ui->doubleSpinBox_2->setValue(8);
        ui->doubleSpinBox_3->setValue(5.8);

        setWindowTitle(tr("Add new"));
    }
    else
    {
        ui->lineEdit->setText(name);
        ui->doubleSpinBox->setValue(diam);
        ui->doubleSpinBox_2->setValue(mag);
        ui->doubleSpinBox_3->setValue(fov);

        setWindowTitle(tr("Edit"));
    }
}

CBinocularEdit::~CBinocularEdit()
{
    delete ui;
}

void CBinocularEdit::on_pushButton_clicked()
{
    done(DL_CANCEL);
}

void CBinocularEdit::on_pushButton_2_clicked()
{
    if (ui->lineEdit->text().isEmpty())
    {
        ui->lineEdit->setFocus();
        return;
    }

    m_name = ui->lineEdit->text();
    m_diam = ui->doubleSpinBox->value();
    m_mag = ui->doubleSpinBox_2->value();
    m_fov = ui->doubleSpinBox_3->value();

    done(DL_OK);
}
