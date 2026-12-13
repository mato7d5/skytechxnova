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

#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <QObject>
#include <QSoundEffect>
#include <QMap>

enum eMC_TYPE
{
    MC_ZOOM = 1,
    MC_CONNECT = 2,
    MC_DISCONNECT = 3,
    MC_ERROR = 4,
    MC_NOTIFICATION = 5,
    MC_BEEP = 6,
};

class SoundManager : public QObject
{
    Q_OBJECT
public:
    explicit SoundManager(QObject *parent = 0);
    ~SoundManager();
    void init();
    void play(eMC_TYPE type);
    void configure();

private:
    void registerSound(eMC_TYPE type, const QString &filePath);

    QMap <eMC_TYPE, QSoundEffect *> m_map;
    bool                            m_enabled;
    double                          m_volume;

signals:

public slots:
};

extern SoundManager g_soundManager;

#endif // SOUNDMANAGER_H
