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

#include "ctimewidget.h"
#include "ui_ctimewidget.h"

#include "jd.h"
#include "castro.h"

CTimeWidget::CTimeWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CTimeWidget)
{
    ui->setupUi(this);
}

CTimeWidget::~CTimeWidget()
{
    delete ui;
}

void CTimeWidget::changeEvent(QEvent *e)
{
    QWidget::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

void CTimeWidget::timeUpdate(mapView_t *view)
{
    if (isHidden())
        return;

    CAstro ast;

    double jd = jdGetCurrentJD();
    mapView_t v = *view;

    v.jd = jd;
    ast.setParam(&v);

    ui->label_t1->setText(getStrTime(jd, v.geo.tz));
    ui->label_t2->setText(getStrTime(jd, 0));
    ui->label_t3->setText(getStrTime(ast.m_lst / M_PI / 2 + 0.5, 0, false, true));
    ui->label_t7->setText(getStrTime(ast.getPolarisHourAngle(), 0, false, true));
    ui->label_t5->setText(QString("%1").arg(jd, 0, 'f', 5));
    ui->label_t6->setText(QString("%1").arg(ast.m_deltaT * 60 * 60 * 24, 0, 'f', 2) + tr(" sec."));
}
