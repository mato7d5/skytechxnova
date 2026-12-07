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

#include "clinecolordlg.h"
#include "ui_clinecolordlg.h"
#include "skcore.h"

CLineColorDlg::CLineColorDlg(QWidget *parent, QPen *pen) :
    QDialog(parent),
    ui(new Ui::CLineColorDlg)
{
    ui->setupUi(this);

    m_pen = *pen;
    ui->spinBox->setValue(m_pen.width());

    switch (pen->style())
    {
    case Qt::SolidLine:
        ui->radioButton->setChecked(true);
        break;

    case Qt::DotLine:
        ui->radioButton_2->setChecked(true);
        break;

    case Qt::DashLine:
        ui->radioButton_3->setChecked(true);
        break;

    case Qt::DashDotLine:
        ui->radioButton_4->setChecked(true);
        break;

    case Qt::DashDotDotLine:
        ui->radioButton_5->setChecked(true);
        break;

    default:
        break;
    }
}

CLineColorDlg::~CLineColorDlg()
{
    delete ui;
}

void CLineColorDlg::changeEvent(QEvent *e)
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

/////////////////////////////////////////////
void CLineColorDlg::paintEvent(QPaintEvent *)
/////////////////////////////////////////////
{
    QPainter p(this);
    QRect    rc;
    QPoint   gp = ui->groupBox->pos();
    int      m = 10;
    int      width = m_pen.width();
    QColor   col = QColor(0,0,0);

    p.setPen(QPen(QColor(col), width, Qt::SolidLine));
    rc = ui->frame->geometry().translated(gp);
    p.drawLine(rc.left() + m, rc.center().y(), rc.right() - m, rc.center().y());

    p.setPen(QPen(QColor(col), width, Qt::DotLine));
    rc = ui->frame_2->geometry().translated(gp);
    p.drawLine(rc.left() + m, rc.center().y(), rc.right() - m, rc.center().y());

    p.setPen(QPen(QColor(col), width, Qt::DashLine));
    rc = ui->frame_3->geometry().translated(gp);
    p.drawLine(rc.left() + m, rc.center().y(), rc.right() - m, rc.center().y());

    p.setPen(QPen(QColor(col), width, Qt::DashDotLine));
    rc = ui->frame_4->geometry().translated(gp);
    p.drawLine(rc.left() + m, rc.center().y(), rc.right() - m, rc.center().y());

    p.setPen(QPen(QColor(col), width, Qt::DashDotDotLine));
    rc = ui->frame_5->geometry().translated(gp);
    p.drawLine(rc.left() + m, rc.center().y(), rc.right() - m, rc.center().y());

    ui->frame_6->setStyleSheet(QString("background-color: %1").arg(m_pen.color().name()));
}

/////////////////////////////////////////////////////
void CLineColorDlg::on_spinBox_valueChanged(int arg1)
/////////////////////////////////////////////////////
{
    m_pen.setWidth(arg1);
    update();
}

///////////////////////////////////////////
void CLineColorDlg::on_pushButton_clicked()
///////////////////////////////////////////
{
    QColorDialog dlg(m_pen.color(), this);

    if (dlg.exec() == DL_OK)
    {
        m_pen.setColor(dlg.selectedColor());
        update();
    }
}

/////////////////////////////////////////////
void CLineColorDlg::on_pushButton_3_clicked()
/////////////////////////////////////////////
{
    done(DL_OK);
}

/////////////////////////////////////////////
void CLineColorDlg::on_pushButton_2_clicked()
/////////////////////////////////////////////
{
    done(DL_CANCEL);
}

////////////////////////////////////////////////////////
void CLineColorDlg::on_radioButton_toggled(bool checked)
////////////////////////////////////////////////////////
{
    if (checked)
        m_pen.setStyle(Qt::SolidLine);
}

//////////////////////////////////////////////////////////
void CLineColorDlg::on_radioButton_2_toggled(bool checked)
//////////////////////////////////////////////////////////
{
    if (checked)
        m_pen.setStyle(Qt::DotLine);
}

//////////////////////////////////////////////////////////
void CLineColorDlg::on_radioButton_3_toggled(bool checked)
//////////////////////////////////////////////////////////
{
    if (checked)
        m_pen.setStyle(Qt::DashLine);
}

//////////////////////////////////////////////////////////
void CLineColorDlg::on_radioButton_4_toggled(bool checked)
//////////////////////////////////////////////////////////
{
    if (checked)
        m_pen.setStyle(Qt::DashDotLine);
}

//////////////////////////////////////////////////////////
void CLineColorDlg::on_radioButton_5_toggled(bool checked)
//////////////////////////////////////////////////////////
{
    if (checked)
        m_pen.setStyle(Qt::DashDotDotLine);
}
