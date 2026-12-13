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

#include "csavetm.h"
#include "ui_csavetm.h"

CSaveTM::CSaveTM(QWidget *parent, double jd, const radec_t &rd) :
    QDialog(parent),
    ui(new Ui::CSaveTM)
{
    ui->setupUi(this);
    ui->lineEdit->setFocus();
    m_jd = jd;
    m_rd = rd;

    ui->label->setText(getStrDate(jd, 0) + " " + getStrTime(jd, 0));
}

CSaveTM::~CSaveTM()
{
    delete ui;
}

void CSaveTM::changeEvent(QEvent *e)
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

// OK
void CSaveTM::on_pushButton_2_clicked()
{
    QString str = ui->lineEdit->text();

    if (str.isEmpty() || str.contains(';'))
    {
        ui->lineEdit->setFocus();
        return;
    }

    SkFile f(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/timemarks/timemarks.dat");
    QTextStream s(&f);

    if (f.open(SkFile::WriteOnly | SkFile::Text | SkFile::Append))
    {
        s << str << ";" << QString::number(m_jd, 'f', 8);
        if (ui->checkBox->isChecked())
        {
            s << ";" << R2D(m_rd.Ra) << ";" << R2D(m_rd.Dec);
        }
        s << "\n";
    }

    done(DL_OK);
}

// cancel
void CSaveTM::on_pushButton_clicked()
{
    done(DL_CANCEL);
}
