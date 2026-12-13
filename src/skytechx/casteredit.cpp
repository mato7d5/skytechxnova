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

#include "casteredit.h"
#include "ui_casteredit.h"

CAsterEdit::CAsterEdit(QWidget *parent, bool bNew, asteroid_t *a) :
    QDialog(parent),
    ui(new Ui::CAsterEdit)
{
    ui->setupUi(this);

    if (bNew)
    {
        ui->lineEdit->setText(tr("Unnamed"));
    }
    else
    {
        ui->lineEdit->setText(a->name);
        ui->doubleSpinBox->setValue(R2D(a->M));
        ui->doubleSpinBox_2->setValue(R2D(a->peri));
        ui->doubleSpinBox_3->setValue(R2D(a->node));
        ui->doubleSpinBox_4->setValue(R2D(a->inc));
        ui->doubleSpinBox_5->setValue(a->e);
        ui->doubleSpinBox_6->setValue(R2D(a->n));
        ui->doubleSpinBox_7->setValue(a->a);
        ui->doubleSpinBox_8->setValue(a->H);
        ui->doubleSpinBox_9->setValue(a->G);

        QDateTime dt;

        jdConvertJDTo_DateTime(a->epoch, &dt);

        ui->spinBox->setValue(dt.date().year());
        ui->spinBox_2->setValue(dt.date().month());
        ui->spinBox_3->setValue(dt.date().day());
    }

    m_a = a;

}

CAsterEdit::~CAsterEdit()
{
    delete ui;
}

void CAsterEdit::changeEvent(QEvent *e)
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
void CAsterEdit::on_pushButton_clicked()
////////////////////////////////////////
{
    double m = sqrt(1 + 0.00000006);
    double n = (360.0 / (365.256898326 * pow(ui->doubleSpinBox_7->value(), 1.5) / m));

    ui->doubleSpinBox_6->setValue(n);
}


////////////////////////////////////////////////////
// month change
void CAsterEdit::on_spinBox_2_valueChanged(int arg1)
////////////////////////////////////////////////////
{
    QDate d(ui->spinBox->value(), arg1, 1);

    ui->spinBox_3->setRange(1, d.daysInMonth());
}


//////////////////////////////////////////////////
// year change
void CAsterEdit::on_spinBox_valueChanged(int arg1)
//////////////////////////////////////////////////
{
    QDate d(arg1, ui->spinBox_2->value(), 1);

    ui->spinBox_3->setRange(1, d.daysInMonth());
}

//////////////////////////////////////////
// on OK
void CAsterEdit::on_pushButton_3_clicked()
//////////////////////////////////////////
{
    m_a->name = ui->lineEdit->text();
    m_a->M = D2R(ui->doubleSpinBox->value());
    m_a->peri = D2R(ui->doubleSpinBox_2->value());
    m_a->node = D2R(ui->doubleSpinBox_3->value());
    m_a->inc = D2R(ui->doubleSpinBox_4->value());
    m_a->e = ui->doubleSpinBox_5->value();
    m_a->n = D2R(ui->doubleSpinBox_6->value());
    m_a->a = ui->doubleSpinBox_7->value();
    m_a->H = ui->doubleSpinBox_8->value();
    m_a->G = ui->doubleSpinBox_9->value();
    m_a->lastJD = CM_UNDEF;

    QDateTime dt(QDate(ui->spinBox->value(), ui->spinBox_2->value(), ui->spinBox_3->value()), QTime(0,0,0));

    m_a->epoch = jdGetJDFrom_DateTime(&dt);

    done(DL_OK);
}

//////////////////////////////////////////
// on Cancel
void CAsterEdit::on_pushButton_2_clicked()
//////////////////////////////////////////
{
    done(DL_CANCEL);
}


void CAsterEdit::on_pb_copy_clicked()
{
    QString str;
    QTextStream ts(&str);

    ts << ui->lineEdit->text() << ";";
    ts << ui->spinBox->value() << ";";
    ts << ui->spinBox_2->value() << ";";
    ts << ui->spinBox_3->value() << ";";

    ts << QString::number(ui->doubleSpinBox->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_2->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_3->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_4->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_5->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_6->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_7->value(), 'f', 10) << ";";
    ts << QString::number(ui->doubleSpinBox_8->value(), 'f', 3) << ";";
    ts << QString::number(ui->doubleSpinBox_9->value(), 'f', 3);

    QApplication::clipboard()->setText(str);
}

void CAsterEdit::on_pb_from_clip_clicked()
{
    QStringList list = QApplication::clipboard()->text().split(";");

    if (list.count() != 13)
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
    ui->spinBox_3->setValue(list[3].toInt());

    ui->doubleSpinBox->setValue(list[4].toDouble());
    ui->doubleSpinBox_2->setValue(list[5].toDouble());
    ui->doubleSpinBox_3->setValue(list[6].toDouble());
    ui->doubleSpinBox_4->setValue(list[7].toDouble());
    ui->doubleSpinBox_5->setValue(list[8].toDouble());
    ui->doubleSpinBox_6->setValue(list[9].toDouble());
    ui->doubleSpinBox_7->setValue(list[10].toDouble());
    ui->doubleSpinBox_8->setValue(list[11].toDouble());
    ui->doubleSpinBox_9->setValue(list[12].toDouble());
}
