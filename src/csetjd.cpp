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

#include "csetjd.h"
#include "ui_csetjd.h"
#include "jd.h"

CSetJD::CSetJD(QWidget *parent, double jd) :
    QDialog(parent),
    ui(new Ui::CSetJD)
{
    ui->setupUi(this);

    ui->doubleSpinBox->setValue(jd);
    ui->doubleSpinBox->selectAll();
}

CSetJD::~CSetJD()
{
    delete ui;
}

void CSetJD::changeEvent(QEvent *e)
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

////////////////////////////////////
// on OK
void CSetJD::on_pushButton_clicked()
////////////////////////////////////
{
    m_jd = ui->doubleSpinBox->value();
    done(DL_OK);
}

//////////////////////////////////////
// on cancel
void CSetJD::on_pushButton_2_clicked()
//////////////////////////////////////
{
    done(DL_CANCEL);
}

//////////////////////////////////////
// current JD
void CSetJD::on_pushButton_3_clicked()
//////////////////////////////////////
{
    ui->doubleSpinBox->setValue(jdGetCurrentJD());
}


//////////////////////////////////////
// J2000
void CSetJD::on_pushButton_4_clicked()
//////////////////////////////////////
{
    ui->doubleSpinBox->setValue(JD2000);
}

//////////////////////////////////////
// B1950
void CSetJD::on_pushButton_5_clicked()
//////////////////////////////////////
{
    ui->doubleSpinBox->setValue(B1950);
}
