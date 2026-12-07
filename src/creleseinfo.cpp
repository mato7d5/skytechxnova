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

#include "creleseinfo.h"
#include "ui_creleseinfo.h"

#include <QFile>
#include <QTextStream>
#include <QDebug>

CReleseInfo::CReleseInfo(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CReleseInfo)
{
    ui->setupUi(this);

    QString str;

    QFile f("../release.txt");

    if (f.open(QFile::Text | QFile::ReadOnly))
    {
        QTextStream ts(&f);
        ts.setEncoding(QStringConverter::Utf8);

        int cnt = 0;
        while (!ts.atEnd())
        {
            QString line = ts.readLine();

            if (line.startsWith("="))
            {
                cnt++;
            }
            if (cnt == 3)
            {
                break;
            }
            str += line + "\n";
        }

        f.close();
    }

    ui->plainTextEdit->appendPlainText(str);
    ui->plainTextEdit->moveCursor(QTextCursor::Start) ;
    ui->plainTextEdit->ensureCursorVisible();
}

CReleseInfo::~CReleseInfo()
{
    delete ui;
}

void CReleseInfo::on_pushButton_clicked()
{
    done(0);
}
