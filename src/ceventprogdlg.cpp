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

#include "ceventprogdlg.h"
#include "ui_ceventprogdlg.h"

CEventProgDlg::CEventProgDlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CEventProgDlg)
{
    ui->setupUi(this);
    setWindowFlags(((windowFlags() | Qt::CustomizeWindowHint)
                    & ~Qt::WindowCloseButtonHint));
    setFixedSize(width(), height());

    // todo: transparent movie
    movie = new QMovie(":/res/wait.gif");
    movie->setScaledSize(ui->label->size());
    movie->setBackgroundColor(QColor(255, 0, 0));
    ui->label->setMovie(movie);
    movie->start();
    ui->label_2->setText(tr("Events found : ") + QString::number(0));

}

CEventProgDlg::~CEventProgDlg()
{
    delete ui;
    delete movie;
}

void CEventProgDlg::changeEvent(QEvent *e)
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

void CEventProgDlg::setMaxThreads(int count)
{
    m_count = count;
}

void CEventProgDlg::slotProgress(int val, int id, int founded)
{
    tMap[id] = val;
    int min = 9999;

    QMap <int, int>::iterator i;
    for (i = tMap.begin(); i != tMap.end(); ++i)
    {
        if (i.value() < min)
            min = i.value();
    }

    ui->label_2->setText(tr("Events found : ") + QString::number(founded));
    ui->progressBar->setValue(min);
}

void CEventProgDlg::slotThreadDone(void)
{
    if (--m_count == 0)
    {
        done(1);
    }
}

// cancel
void CEventProgDlg::on_pushButton_clicked()
{
    done(0);
}
