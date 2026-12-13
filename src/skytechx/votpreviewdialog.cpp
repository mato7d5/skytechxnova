/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Original author (SkytechX):
  Copyright (C) 2016 Pavel Mráz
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
#include "votpreviewdialog.h"
#include "ui_votpreviewdialog.h"
#include "skutils.h"

VOTPreviewDialog::VOTPreviewDialog(QWidget *parent, const QString &textA ,const QString &textB, QPixmap &pixmap, const QString &name) :
    QDialog(parent),
    ui(new Ui::VOTPreviewDialog)
{
    ui->setupUi(this);
    ui->label->setPixmap(pixmap);
    ui->label->setScaledContents(false);
    ui->label->setFixedSize(pixmap.size());
    setWindowTitle(name);
    ui->label_A->setText(textA);
    ui->label_B->setText(textB);
    adjustSize();
    setFixedSize(size());
}

VOTPreviewDialog::~VOTPreviewDialog()
{
    delete ui;
}
