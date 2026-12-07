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

#include "clistwidget.h"

#include <QDebug>
#include <QTimer>
#include <QListWidgetItem>

CListWidget::CListWidget(QWidget *parent) :
    QListWidget(parent)
{
}

// search partial text in list
void CListWidget::keyPressEvent(QKeyEvent *event)
{
    if ((event->key() >= Qt::Key_0 && event->key() <= Qt::Key_9) ||
            (event->key() >= Qt::Key_A && event->key() <= Qt::Key_Z) || event->key() == Qt::Key_Space)
    {
        m_text += event->text();

        connect(&m_timer, SIGNAL(timeout()), this, SLOT(slotTimeout()));
        m_timer.setSingleShot(true);
        m_timer.start(1000);

        QList <QListWidgetItem *> find = findItems(m_text, Qt::MatchContains);

        if (find.count() > 0)
        {
            setCurrentItem(find.at(0));
        }

        return;
    }

    QListWidget::keyPressEvent(event);
}

void CListWidget::slotTimeout()
{
    m_text = "";
    m_timer.stop();
}
