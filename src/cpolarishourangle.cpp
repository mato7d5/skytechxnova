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

#include "cpolarishourangle.h"
#include "ui_cpolarishourangle.h"
#include "precess.h"
#include "castro.h"
#include "skcore.h"
#include "cskpainter.h"

#include <QDebug>

CPolarisHourAngle::CPolarisHourAngle(QWidget *parent, const mapView_t *view) :
    QDialog(parent),
    ui(new Ui::CPolarisHourAngle),
    m_polarisHourAngle(0)
{
    ui->setupUi(this);
    setFixedHeight(size().height());

    m_reticle = new QPixmap(":/res/reticle.png");
    m_view = *view;
    m_mapTime = m_view.jd;

    updateTime();
}

CPolarisHourAngle::~CPolarisHourAngle()
{
    delete ui;
}

void CPolarisHourAngle::changeEvent(QEvent *e)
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

void CPolarisHourAngle::paintEvent(QPaintEvent *)
{
    CSkPainter p(this);
    QPointF center = ui->frame->rect().center();
    double r1 = 175;

    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);

    p.drawPixmap(ui->frame->pos(), *m_reticle);
    p.setPen(Qt::yellow);
    p.setBrush(Qt::white);
    p.translate(ui->frame->pos());

    double angle = m_polarisHourAngle * MPI2 + MPI;
    p.save();

    p.translate(center);
    p.rotate(R2D(-angle));

    QPolygon poly;

    p.setPen(QPen(Qt::red, 1, Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin));
    p.setBrush(p.pen().color());

    poly << QPoint(0, r1);
    poly << QPoint(10, -10);
    poly << QPoint(5, -14);
    poly << QPoint(-5, -14);
    poly << QPoint(-10, -10);
    poly << QPoint(0, r1);

    p.drawPolygon(poly);

    p.restore();
}

void CPolarisHourAngle::updateTime()
{
    CAstro ast;

    ast.setParam(&m_view);
    m_polarisHourAngle = ast.getPolarisHourAngle();

    ui->labelDate->setText(getStrDate(m_view.jd, m_view.geo.tz));
    ui->labelTime->setText(getStrTime(m_view.jd, m_view.geo.tz));
    ui->labelPolarisHA->setText(getStrTime(m_polarisHourAngle, 0, false, true));

    QDateTime dt;

    jdConvertJDTo_DateTime(m_view.jd + m_view.geo.tz, &dt);

    ui->dateTimeEdit->blockSignals(true);
    ui->dateTimeEdit->setDateTime(dt);
    ui->dateTimeEdit->blockSignals(false);

    update();
}

void CPolarisHourAngle::on_pushButton_clicked()
{
    m_view.jd = jdGetCurrentJD();
    updateTime();
}

void CPolarisHourAngle::on_pushButton_2_clicked()
{
    done(DL_OK);
}

void CPolarisHourAngle::on_dateTimeEdit_dateTimeChanged(const QDateTime &dateTime)
{
    QDateTime dt = QDateTime(dateTime);

    m_view.jd = jdGetJDFrom_DateTime(&dt) - m_view.geo.tz;
    updateTime();
}

void CPolarisHourAngle::on_pushButton_3_clicked()
{
    m_view.jd = m_mapTime;
    updateTime();
}
