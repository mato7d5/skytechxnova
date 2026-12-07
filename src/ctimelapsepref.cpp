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

#include "ctimelapsepref.h"
#include "ui_ctimelapsepref.h"
#include "skcore.h"
#include "castro.h"

static int updateEveryMS = DEFAULT_TIME_LAPSE_UPDATE;
static int stepX = 1;
static int comboIndex;

CTimeLapsePref::CTimeLapsePref(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CTimeLapsePref)
{
    ui->setupUi(this);

    ui->comboBox->addItem(tr("Seconds"));
    ui->comboBox->addItem(tr("Minutes"));
    ui->comboBox->addItem(tr("Hours"));
    ui->comboBox->addItem(tr("Days"));
    ui->comboBox->setCurrentIndex(comboIndex);

    ui->spinBox->setValue(updateEveryMS);
    ui->spinBox_2->setValue(stepX);
}

CTimeLapsePref::~CTimeLapsePref()
{
    delete ui;
}

void CTimeLapsePref::changeEvent(QEvent *e)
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

void CTimeLapsePref::on_pushButton_2_clicked()
{
    done(DL_CANCEL);
}

void CTimeLapsePref::on_pushButton_clicked()
{
    updateEveryMS = m_updateSpeed = ui->spinBox->value();
    stepX = m_multiplicator = ui->spinBox_2->value();

    comboIndex = ui->comboBox->currentIndex();
    switch (comboIndex)
    {
    case 0: break;
    case 1: m_multiplicator *= 60; break;
    case 2: m_multiplicator *= 3600; break;
    case 3: m_multiplicator *= 3600 * 24; m_multiplicator /= SID_DAY; break;
    default: Q_ASSERT(false);
    }

    done(DL_OK);
}
