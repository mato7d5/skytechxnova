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

#include "cdownloadfile.h"
#include "ui_cdownloadfile.h"
#include "curlfile.h"
#include "skcore.h"

#include <QDebug>

CDownloadFile::CDownloadFile(QWidget *parent, const QString &urlFile) :
    QDialog(parent),
    ui(new Ui::CDownloadFile)
{
    ui->setupUi(this);

    CUrlFile u;
    QList <urlItem_t> url;

    u.readFile(urlFile, &url);

    foreach (urlItem_t item, url)
    {
        ui->comboBox->addItem(item.name, item.url);
    }
}

CDownloadFile::~CDownloadFile()
{
    delete ui;
}

void CDownloadFile::on_pushButton_clicked()
{
    done(DL_CANCEL);
}

void CDownloadFile::on_pushButton_2_clicked()
{
    if (ui->comboBox->currentIndex() == -1)
    {
        return;
    }

    QNetworkRequest request(ui->comboBox->currentData().toString());
    QNetworkReply *reply = m_manager.get(request);

    m_reply = reply;
    m_current = 0;

    ui->pushButton_2->setEnabled(false);
    ui->comboBox->setEnabled(false);

    connect(reply, SIGNAL(readyRead()), this, SLOT(slotReadyRead()));
    connect(reply, SIGNAL(downloadProgress(qint64,qint64)), this, SLOT(slotProgress(qint64,qint64)));
    connect(&m_manager, SIGNAL(finished(QNetworkReply*)), this, SLOT(slotDownloadFinished(QNetworkReply*)));
}

void CDownloadFile::slotReadyRead()
{
    m_data += m_reply->readAll();
}

void CDownloadFile::slotDownloadFinished(QNetworkReply *reply)
{  
    if (reply->error() == QNetworkReply::NoError)
    {
        QFileDialog dlg(this);

        m_filePath = dlg.getSaveFileName(this, tr("Save TLE File"), QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/data/catalogue/tle/unnamed.tle", "TLE (*.tle)");
        if (!m_filePath.isEmpty())
        {
            QFile f(m_filePath);

            if (f.open(SkFile::WriteOnly))
            {
                f.write(m_data);
                f.close();
            }
        }

        done(DL_OK);
    }
    else
    { // error
        if (reply->error() != QNetworkReply::OperationCanceledError)
        {
            msgBoxError(this, reply->errorString());
        }
    }
    reply->deleteLater();
    done(DL_OK);
}

void CDownloadFile::slotProgress(qint64 current, qint64 total)
{
    ui->progressBar->setRange(0, total / 1000);
    ui->progressBar->setValue(current / 1000);
}
