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

#include "cversioncheck.h"
#include "ui_cversioncheck.h"
#include "build.h"
#include "skcore.h"
#include "soundmanager.h"

#include <QDesktopServices>
#include <QSettings>


CVersionCheck::CVersionCheck(QWidget *parent, const QString &newVersion, int buildID, QNetworkReply::NetworkError error, const QString &errorString) :
    QDialog(parent),
    ui(new Ui::CVersionCheck)
{
    ui->setupUi(this);

    ui->le_current->setText(SK_VERSION);
    ui->le_new->setText(newVersion);

    if (error != QNetworkReply::NoError)
    {
        ui->label_3->setText(errorString);
    }
    else
    if (_BUILD_NO_ >= buildID)
    {
        ui->label_3->setText(tr("SkytechX Nova is up to date."));
    }
    else
    {
        g_soundManager.play(MC_NOTIFICATION);
    }


    QSettings set;
    if (set.value("check_version", true).toBool())
    {
        ui->checkBox->setChecked(true);
    }
}

CVersionCheck::~CVersionCheck()
{
    QSettings set;

    set.setValue("check_version", ui->checkBox->isChecked());

    delete ui;
}

void CVersionCheck::on_pushButton_clicked()
{
    QDesktopServices::openUrl(QUrl(SK_HOMEPAGE));
    done(0);
}

void CVersionCheck::on_pushButton_2_clicked()
{
    done(0);
}
