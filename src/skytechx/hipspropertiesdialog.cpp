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

#include "hipspropertiesdialog.h"
#include "ui_hipspropertiesdialog.h"
#include "skutils.h"

HIPSPropertiesDialog::HIPSPropertiesDialog(QWidget *parent, const QString &file) :
    QDialog(parent),
    ui(new Ui::HIPSPropertiesDialog)
{
    ui->setupUi(this);

    QString content = readAllFile(file);
    QString html;  

    QStringList rows = content.split("\n");

    foreach (const QString &row, rows)
    {
        QStringList list = row.split("=");

        if (list.count() == 0)
        {
            html.append("<br>");
        }
        else if (list.count() == 1)
        {
            html.append(list[0] + "<br>");
        }
        else
        {
            QString param = list[1].simplified();

            if (param.startsWith("http://"))
            { // replace with url
                param = QString("<a href=\"%1\">%1</a>").arg(param);
            }

            html.append(QString("<b>%1</b> = %2").arg(list[0]).arg(param));
            html.append("<br>");
        }
    }


    ui->textBrowser->setHtml(html);
    connect(ui->textBrowser, SIGNAL(anchorClicked(QUrl)), this, SLOT(clickedUrl(QUrl)));
    ui->textBrowser->setReadOnly(true);
    ui->textBrowser->setOpenLinks(false);
}

HIPSPropertiesDialog::~HIPSPropertiesDialog()
{
    delete ui;
}

void HIPSPropertiesDialog::clickedUrl(const QUrl &url)
{
    QDesktopServices::openUrl(url);
}

void HIPSPropertiesDialog::on_pushButton_clicked()
{
    done(DL_OK);
}
