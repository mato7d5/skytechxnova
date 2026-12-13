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

#include "skcore.h"
#include "cteleeditdlg.h"
#include "ui_cteleeditdlg.h"

CTeleEditDlg::CTeleEditDlg(QWidget *parent, bool bTele, double *par1, double *par2, QString *name) :
    QDialog(parent),
    ui(new Ui::CTeleEditDlg)
{
    ui->setupUi(this);

    ui->lineEdit->setText(*name);
    ui->doubleSpinBox->setValue(*par1);
    ui->spinBox_2->setValue(*par2);

    m_name = name;
    m_par1 = par1;
    m_par2 = par2;

    if (!bTele)
    {
        ui->label_2->setText(tr("Focal distance"));
        ui->label_3->setText(tr("Field of view"));
        ui->spinBox_2->setSuffix("°");
        setWindowTitle(tr("Edit a eyepiece"));
    }
}

CTeleEditDlg::~CTeleEditDlg()
{
    delete ui;
}


void CTeleEditDlg::on_pushButton_clicked()
{
    done(DL_CANCEL);
}

void CTeleEditDlg::on_pushButton_2_clicked()
{
    *m_name = ui->lineEdit->text();
    *m_par1 = ui->doubleSpinBox->value();
    *m_par2 = ui->spinBox_2->value();

    done(DL_OK);
}

