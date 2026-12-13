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

#include "ccomedit.h"
#include "ui_ccomedit.h"

CComEdit::CComEdit(QWidget *parent, bool bNew, comet_t *a) :
    QDialog(parent),
    ui(new Ui::CComEdit)
{
    ui->setupUi(this);

    if (bNew)
    {
        ui->lineEdit->setText(tr("Unnamed"));
    }
    else
    {
        ui->lineEdit->setText(a->name);
        ui->doubleSpinBox_2->setValue(R2D(a->W));
        ui->doubleSpinBox_3->setValue(R2D(a->w));
        ui->doubleSpinBox_4->setValue(R2D(a->i));
        ui->doubleSpinBox_5->setValue(a->e);
        ui->doubleSpinBox_7->setValue(a->q);
        ui->doubleSpinBox_8->setValue(a->H);
        ui->doubleSpinBox_9->setValue(a->G);

        QDateTime dt;

        jdConvertJDTo_DateTime(a->perihelionDate, &dt);
        double d = (dt.time().hour() * 3600.0 + dt.time().minute() * 60.0 + dt.time().second()) / 86400.0;

        ui->spinBox->setValue(dt.date().year());
        ui->spinBox_2->setValue(dt.date().month());
        ui->doubleSpinBox_10->setValue(dt.date().day() + d);
    }

    if (ui->doubleSpinBox_5->value() < 1)
    {
        calcA(ui->doubleSpinBox_7->value());
    }
    else
    {
        ui->dsb_a->setEnabled(false);
    }

    m_a = a;
}

CComEdit::~CComEdit()
{
    delete ui;
}

void CComEdit::changeEvent(QEvent *e)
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

////////////////////////////////////////
void CComEdit::on_pushButton_3_clicked()
////////////////////////////////////////
{
    m_a->name = ui->lineEdit->text();
    m_a->W = D2R(ui->doubleSpinBox_2->value());
    m_a->w = D2R(ui->doubleSpinBox_3->value());
    m_a->i = D2R(ui->doubleSpinBox_4->value());
    m_a->e = ui->doubleSpinBox_5->value();
    m_a->q = ui->doubleSpinBox_7->value();
    m_a->H = ui->doubleSpinBox_8->value();
    m_a->G = ui->doubleSpinBox_9->value();
    m_a->lastJD = CM_UNDEF;

    QDateTime dt(QDate(ui->spinBox->value(), ui->spinBox_2->value(), 1), QTime(0,0,0));
    m_a->perihelionDate = jdGetJDFrom_DateTime(&dt) + ui->doubleSpinBox_10->value() - 1;

    done(DL_OK);
}

////////////////////////////////////////
void CComEdit::on_pushButton_2_clicked()
////////////////////////////////////////
{
    done(DL_CANCEL);
}

////////////////////////////////////////////////
void CComEdit::on_spinBox_valueChanged(int arg1)
////////////////////////////////////////////////
{
    QDate d(arg1, ui->spinBox_2->value(), 1);

    ui->doubleSpinBox_10->setRange(1, d.daysInMonth() + 0.999999);
}

//////////////////////////////////////////////////
void CComEdit::on_spinBox_2_valueChanged(int arg1)
//////////////////////////////////////////////////
{
    QDate d(ui->spinBox->value(), arg1, 1);

    ui->doubleSpinBox_10->setRange(1, d.daysInMonth() + 0.999999);
}

void CComEdit::calcA(double q)
{
    double e = ui->doubleSpinBox_5->value();
    double a = q / (1 - e);

    ui->dsb_a->setValue(a);
}

void CComEdit::calcQ(double a)
{
    double e = ui->doubleSpinBox_5->value();
    double q = (1 - e) * a;

    ui->doubleSpinBox_7->setValue(q);
}

void CComEdit::on_doubleSpinBox_5_valueChanged(double arg1)
{
    if (arg1 >= 0.9999999)
    {
        ui->dsb_a->setEnabled(false);
    }
    else
    {
        ui->dsb_a->setEnabled(true);
        calcA(ui->doubleSpinBox_7->value());
    }
}

void CComEdit::on_doubleSpinBox_7_valueChanged(double arg1)
{
    ui->dsb_a->blockSignals(true);
    calcA(arg1);
    ui->dsb_a->blockSignals(false);
}

void CComEdit::on_dsb_a_valueChanged(double arg1)
{
    ui->doubleSpinBox_7->blockSignals(true);
    calcQ(arg1);
    ui->doubleSpinBox_7->blockSignals(false);
}

void CComEdit::on_pb_copy_clicked()
{
    QString str;
    QTextStream ts(&str);

    ts << ui->lineEdit->text() << ";";
    ts << ui->spinBox->value() << ";";
    ts << ui->spinBox_2->value() << ";";
    ts << QString::number(ui->doubleSpinBox_10->value(), 'f', 10) << ";";

    ts << QString::number(ui->doubleSpinBox_2->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_3->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_4->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_5->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_7->value(), 'f', 10) << ";";
    ts << QString::number(ui->dsb_a->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_8->value(), 'f', 3) << ";";
    ts << QString::number(ui->doubleSpinBox_9->value(), 'f', 3);

    QApplication::clipboard()->setText(str);
}

void CComEdit::on_pb_from_clip_clicked()
{
    QStringList list = QApplication::clipboard()->text().split(";");

    if (list.count() != 12)
    {
        msgBoxError(this, tr("Clipboard does not contain the elements data!"));
        return;
    }

    if (msgBoxQuest(this, tr("Copy elements from clipboard?")) == QMessageBox::No)
    {
        return;
    }

    ui->lineEdit->setText(list[0]);
    ui->spinBox->setValue(list[1].toInt());
    ui->spinBox_2->setValue(list[2].toInt());
    ui->doubleSpinBox_10->setValue(list[3].toDouble());

    ui->doubleSpinBox_2->setValue(list[4].toDouble());
    ui->doubleSpinBox_3->setValue(list[5].toDouble());
    ui->doubleSpinBox_4->setValue(list[6].toDouble());
    ui->doubleSpinBox_5->setValue(list[7].toDouble());
    ui->doubleSpinBox_7->setValue(list[8].toDouble());
    ui->dsb_a->setValue(list[9].toDouble());
    ui->doubleSpinBox_8->setValue(list[10].toDouble());
    ui->doubleSpinBox_9->setValue(list[11].toDouble());
}
