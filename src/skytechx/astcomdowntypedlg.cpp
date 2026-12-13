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

#include "astcomdowntypedlg.h"
#include "ui_astcomdowntypedlg.h"

static int lastRadio = ACDT_UPDATE;

AstComDownTypeDlg::AstComDownTypeDlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AstComDownTypeDlg)
{
    ui->setupUi(this);

    switch (lastRadio)
    {
    case ACDT_UPDATE:
        ui->rb1->setChecked(true);
        break;

    case ACDT_REMOVE:
        ui->rb2->setChecked(true);
        break;

    case ACDT_ADD:
        ui->rb3->setChecked(true);
        break;

    case ACDT_ADD_UPDATE:
        ui->rb4->setChecked(true);
        break;
    }
}

AstComDownTypeDlg::~AstComDownTypeDlg()
{
    delete ui;
}

void AstComDownTypeDlg::on_pushButton_2_clicked()
{
    if (ui->rb1->isChecked()) lastRadio =  ACDT_UPDATE;
    else
    if (ui->rb2->isChecked()) lastRadio =  ACDT_REMOVE;
    else
    if (ui->rb3->isChecked()) lastRadio =  ACDT_ADD;
    else
    if (ui->rb4->isChecked()) lastRadio =  ACDT_ADD_UPDATE;

    m_type = lastRadio;

    done(DL_OK);
}

void AstComDownTypeDlg::on_pushButton_clicked()
{
    done(DL_CANCEL);
}
