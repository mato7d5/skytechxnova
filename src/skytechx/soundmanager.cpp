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

#include "soundmanager.h"

#include <QSettings>
#include <QDebug>
#include <QSoundEffect>

SoundManager g_soundManager;

SoundManager::SoundManager(QObject *parent) : QObject(parent),
    m_enabled(true)
{
}

SoundManager::~SoundManager()
{
    qDeleteAll(m_map);
}

void SoundManager::init()
{
    registerSound(MC_ZOOM, "./data/sounds/zoom.wav");
    registerSound(MC_CONNECT, "./data/sounds/connect.wav");
    registerSound(MC_DISCONNECT, "./data/sounds/disconnect.wav");
    registerSound(MC_ERROR, "./data/sounds/error.wav");
    registerSound(MC_NOTIFICATION, "./data/sounds/notification.wav");
    registerSound(MC_BEEP, "./data/sounds/beep.wav");

    configure();
}

void SoundManager::play(eMC_TYPE type)
{
    if (m_enabled)
    {    
        m_map[type]->setVolume(m_volume / 100.0);
        m_map[type]->play();
    }
}

void SoundManager::configure()
{
    QSettings set;

    m_enabled = set.value("sound_enable", false).toBool();
    m_volume = set.value("sound_volume", 80.0).toDouble();
}

void SoundManager::registerSound(eMC_TYPE type, const QString &filePath)
{
    QSoundEffect *sound = new QSoundEffect();

    sound->setSource(QUrl::fromLocalFile(filePath));

    m_map[type] = sound;
}

