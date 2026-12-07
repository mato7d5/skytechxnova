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
#include "cinsertcircle.h"
#include "ui_cinsertcircle.h"

static bool isText = true;
static QString label;
static double  value;

CInsertCircle::CInsertCircle(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CInsertCircle)
{
    ui->setupUi(this);

    QSettings set;

    label = set.value("dialogs/circle/label", "").toString();
    value = set.value("dialogs/circle/value", 30).toDouble();

    if (!isText)
        ui->radioButton_2->setChecked(true);
    else
        ui->radioButton->setChecked(true);

    ui->lineEdit->setText(label);
    ui->doubleSpinBox->setValue(value);
}

CInsertCircle::~CInsertCircle()
{        
    delete ui;
}

/////////////////////////////////////////////
void CInsertCircle::on_pushButton_2_clicked()
/////////////////////////////////////////////
{
    m_diam = D2R(ui->doubleSpinBox->value() / 60.);
    value = ui->doubleSpinBox->value();

    if (ui->radioButton_2->isChecked())
    {
        label = m_text = QString("%1'").arg(ui->doubleSpinBox->value(), 0, 'f', 2);
        isText = false;
    }
    else
    {
        label = m_text = ui->lineEdit->text();
        isText = true;
    }

    QSettings set;

    set.setValue("dialogs/circle/label", ui->lineEdit->text());
    set.setValue("dialogs/circle/value", value);

    done(DL_OK);
}

///////////////////////////////////////////
void CInsertCircle::on_pushButton_clicked()
/////////////////////////////////////////////
{
    done(DL_CANCEL);
}

