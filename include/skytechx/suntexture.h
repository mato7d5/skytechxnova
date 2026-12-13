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

#ifndef SUNTEXTURE_H
#define SUNTEXTURE_H

#include <QPixmap>
#include <QImage>
#include <QStandardPaths>
#include <QObject>
#include <QProgressBar>
#include <QNetworkAccessManager>
#include <QTimer>

bool createSunTexture(const QPixmap *pix, int radius = 0);
void removeSunTexture();

class SunOnline : public QObject
{
    Q_OBJECT
public:
    void start(const QString &url, int radius = 0);

private:
    QNetworkAccessManager m_manager;
    int                   m_radius;

private slots:
    void slotDownFinished(QNetworkReply *reply);

signals:
    void done();

};

class SunOnlineDaemon : public QObject
{
    Q_OBJECT
public:
    SunOnlineDaemon();
    void setupParams();
    void start();
    void stop();

private:
    QTimer  m_timer;
    QString m_url;
    int     m_radius;
    int     m_period;          // in ms
    double  m_lastJD;          // last update
    bool    m_startupOnly;     // only in program startup
    bool    m_used;
    bool    m_firstTime;

private slots:
    void timer();
    void done();

signals:
    void repaint();

};

extern SunOnlineDaemon g_sunOnlineDaemon;

#endif // SUNTEXTURE_H
