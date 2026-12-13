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

#include "chipsadjustment.h"
#include "cimagemanip.h"
#include "hipsmanager.h"
#include "hipsrenderer.h"
#include "ui_chipsadjustment.h"

extern imageParam_t hipsImageParam;

CHIPSAdjustment::CHIPSAdjustment(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CHIPSAdjustment)
{
    ui->setupUi(this);
    setParams();
}

CHIPSAdjustment::~CHIPSAdjustment()
{
    delete ui;
}

void CHIPSAdjustment::setParams()
{
    ui->horizontalSlider->setValue(hipsImageParam.brightness);
    ui->horizontalSlider_2->setValue(hipsImageParam.contrast);
    ui->horizontalSlider_3->setValue(hipsImageParam.gamma);
    ui->horizontalSlider_4->setValue(hipsImageParam.saturation);
    ui->checkBox->setChecked(hipsImageParam.invert);
}

void CHIPSAdjustment::on_pushButton_clicked()
{
    hipsImageParam.brightness = ui->horizontalSlider->value();
    hipsImageParam.contrast = ui->horizontalSlider_2->value();
    hipsImageParam.gamma = ui->horizontalSlider_3->value();
    hipsImageParam.saturation = ui->horizontalSlider_4->value();
    hipsImageParam.invert = ui->checkBox->isChecked();

    g_hipsRenderer->manager()->getCache()->clear();
    pcMapView->repaintMap();
}

void CHIPSAdjustment::on_pushButton_2_clicked()
{
    g_hipsRenderer->manager()->resetImageParams();
    setParams();
    on_pushButton_clicked();
}
