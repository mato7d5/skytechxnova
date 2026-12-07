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

#include "csaveimage.h"
#include "ui_csaveimage.h"

#include "skcore.h"

static int radioButton = 0;
static bool keepAspectRatio = true;
static int quality = 80;

CSaveImage::CSaveImage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CSaveImage)
{
    ui->setupUi(this);

    switch (radioButton)
    {
    case 0:
        ui->radioButton->setChecked(true);
        ui->radioButton_2->setChecked(false);
        break;

    case 1:
        ui->radioButton->setChecked(false);
        ui->radioButton_2->setChecked(true);
        break;
    }

    ui->checkBox->setChecked(keepAspectRatio);
    ui->horizontalSlider->setValue(quality);
    setQuality();
}

void CSaveImage::setSize(int w, int h)
{
    m_aspectRatio = w / (double)h;

    ui->spinBox->setValue(w);
    ui->spinBox_2->setValue(h);
}

void CSaveImage::getSize(int &w, int &h, int &quality)
{
    w = ui->spinBox->value();
    h = ui->spinBox_2->value();
    quality = ui->horizontalSlider->value();
}

CSaveImage::~CSaveImage()
{
    delete ui;
}

void CSaveImage::on_pushButton_2_clicked()
{
    if (ui->radioButton->isChecked())
    {
        radioButton = 0;
    }
    else
    {
        radioButton = 1;
    }

    keepAspectRatio = ui->checkBox->isChecked();

    done(DL_OK);
}

void CSaveImage::on_pushButton_clicked()
{
    done(DL_CANCEL);
}

void CSaveImage::on_radioButton_toggled(bool checked)
{
    ui->checkBox->setEnabled(!checked);
    ui->spinBox->setEnabled(!checked);
    ui->spinBox_2->setEnabled(!checked);
}

void CSaveImage::on_radioButton_2_toggled(bool checked)
{
    ui->checkBox->setEnabled(checked);
    ui->spinBox->setEnabled(checked);
    ui->spinBox_2->setEnabled(checked);
}

void CSaveImage::on_spinBox_valueChanged(int arg1)
{
    if (!ui->checkBox->isChecked())
    { // no aspect ratio
        return;
    }

    ui->spinBox_2->blockSignals(true);
    ui->spinBox_2->setValue(arg1 / m_aspectRatio);
    ui->spinBox_2->blockSignals(false);
}

void CSaveImage::on_spinBox_2_valueChanged(int arg1)
{
    if (!ui->checkBox->isChecked())
    { // no aspect ratio
        return;
    }

    ui->spinBox->blockSignals(true);
    ui->spinBox->setValue(arg1 * m_aspectRatio);
    ui->spinBox->blockSignals(false);
}

void CSaveImage::on_checkBox_toggled(bool checked)
{
    if (checked)
    {
        ui->spinBox->blockSignals(true);
        ui->spinBox_2->blockSignals(true);
        ui->spinBox_2->setValue(ui->spinBox->value() / m_aspectRatio);
        ui->spinBox->blockSignals(false);
        ui->spinBox_2->blockSignals(false);
    }
}

void CSaveImage::on_horizontalSlider_valueChanged(int)
{
    setQuality();
}

void CSaveImage::setQuality()
{
    quality = ui->horizontalSlider->value();
    ui->label_quality->setText(QString(tr("JPG Quality : %1")).arg(quality));
}
