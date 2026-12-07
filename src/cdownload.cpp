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

#include "cdownload.h"
#include "mainwindow.h"
#include "cbkimages.h"
#include "cstatusbar.h"

extern MainWindow *pcMainWnd;
extern CStatusBar *g_statusBar;

///////////////////////////////////////
CDownload::CDownload(QObject *parent) :
///////////////////////////////////////
    QObject(parent)
{
}

///////////////////////////////////////////////////////////
void CDownload::beginBkImage(QString &url, QString &fileName)
///////////////////////////////////////////////////////////
{
    QUrl qurl(url);  

    QNetworkRequest request(qurl);
    QNetworkReply *reply = manager.get(request);

    m_fileName = fileName;

    connect(reply, SIGNAL(downloadProgress(qint64,qint64)), this, SLOT(slotProgress(qint64,qint64)));
    connect(&manager, SIGNAL(finished(QNetworkReply*)), this, SLOT(slotDownloadFinished(QNetworkReply*)));
    connect(this, SIGNAL(sigError(QString)), pcMainWnd, SLOT(slotDownloadError(QString)));

    pcMainWnd->setToolBoxPage(1);
    g_statusBar->setDownloadStatus(true);
}

void CDownload::beginFile(QString url, QString fileName)
{
    QUrl qurl(url);    

    QNetworkRequest request(qurl);  
    QNetworkReply *reply = manager.get(request);  

    m_reply = reply;
    m_fileName = fileName;

    connect(reply, SIGNAL(readyRead()), this, SLOT(slotFileReadyRead()));
    connect(reply, SIGNAL(downloadProgress(qint64,qint64)), this, SLOT(slotProgress(qint64,qint64)));
    connect(&manager, SIGNAL(finished(QNetworkReply*)), this, SLOT(slotDownloadFileFinished(QNetworkReply*)));

    m_file.setFileName(m_fileName);
    m_file.open(QFile::WriteOnly);
}

///////////////////////////////////////////////////////
void CDownload::slotProgress(qint64 recv ,qint64 total)
///////////////////////////////////////////////////////
{  
    if (recv == 0 || total == 0)
    {
        emit sigProgress((qint64)this, 0);
        return;
    }

    if (total == -1)
    {
        emit sigProgress((qint64)this, -1);
        emit sigProgressTotal(recv, -1, m_reply);
        return;
    }

    int p = 100 - (recv * 100 / (double)total);

    if (p == 0)
        p = 1;
    if (recv == total)
        p = 0;

    emit sigProgress((qint64)this, p);
    emit sigProgressTotal(total, p, m_reply);
}

//////////////////////////////////////////////////////////
void CDownload::slotDownloadFinished(QNetworkReply *reply)
//////////////////////////////////////////////////////////
{  
    if (reply->error() == QNetworkReply::NoError)
    {    
        SkFile f(m_fileName);
        QFileInfo fi(m_fileName);

        checkAndCreateFolder(fi.path());

        if (f.open(SkFile::WriteOnly))
        {
            f.write(reply->readAll());
            f.close();
        }

        bkImg.load(m_fileName);
        pcMainWnd->repaintMap();
    }
    else
    { // error
        emit sigError(reply->errorString());
    }

    reply->deleteLater();
    deleteLater();
    g_statusBar->setDownloadStatus(false);
}

void CDownload::slotDownloadFileFinished(QNetworkReply *reply)
{   
    if (reply->error() == QNetworkReply::NoError && m_file.isOpen())
    {        
        m_file.write(m_reply->readAll());
    }

    if (m_file.isOpen())
    {
        m_file.close();

        if (reply->error() != QNetworkReply::NoError)
        {
            qDebug() << m_file.remove() << "remove";
        }

        emit sigFileDone(reply->error(), reply->errorString());    
    }
    else
    {
        emit sigFileDone(reply->error(), tr("Cannot create file"));
    }

    reply->deleteLater();
    deleteLater();
}

void CDownload::slotFileReadyRead()
{
    if (!m_file.isOpen())
    {
        m_reply->abort();
    }

    if (m_file.write(m_reply->readAll()) == -1)
    {
        m_file.close();
        m_reply->abort();
    }
}

