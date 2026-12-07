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
#include "cfrmedit.h"
#include "ui_cfrmedit.h"

CFrmEdit::CFrmEdit(QWidget *parent, QString str, double x, double y) :
    QDialog(parent),
    ui(new Ui::CFrmEdit)
{
    ui->setupUi(this);
    ui->lineEdit->setText(str);
    ui->doubleSpinBox->setValue(x);
    ui->doubleSpinBox_2->setValue(y);
    ui->lineEdit->setFocus();
    ui->lineEdit->selectAll();
}

CFrmEdit::~CFrmEdit()
{
    delete ui;
}


////////////////////////////////////////
void CFrmEdit::on_pushButton_2_clicked()
////////////////////////////////////////
{
    m_name = ui->lineEdit->text();
    m_x = ui->doubleSpinBox->value();
    m_y = ui->doubleSpinBox_2->value();

    if (m_name.isEmpty())
        return;

    done(DL_OK);
}

//////////////////////////////////////
void CFrmEdit::on_pushButton_clicked()
//////////////////////////////////////
{
    done(DL_CANCEL);
}
