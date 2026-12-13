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

#include "ctristatebutton.h"


///////////////////////////////////////////////////
CTriStateButton::CTriStateButton(QWidget *parent) :
    QToolButton(parent)
///////////////////////////////////////////////////
{
    m_state = 0;
    connect(this, SIGNAL(clicked()), this, SLOT(slotClicked()));
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CTriStateButton::setText(const QString s1, const QPixmap p1, const QString s2, const QPixmap p2, const QString s3, const QPixmap p3)
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
{
    str[0] = s1;
    str[1] = s2;
    str[2] = s3;

    pix[0] = p1;
    pix[1] = p2;
    pix[2] = p3;

    QToolButton::setText(str[m_state]);
    QToolButton::setIcon(pix[m_state]);
}


/////////////////////////////////////////
void CTriStateButton::setState(int state)
/////////////////////////////////////////
{
    m_state = state;

    QToolButton::setText(str[m_state]);
    QToolButton::setIcon(pix[m_state]);
}

///////////////////////////////
int CTriStateButton::getState()
///////////////////////////////
{
    return(m_state);
}

///////////////////////////////////
void CTriStateButton::slotClicked()
///////////////////////////////////
{
    if (++m_state >= 3)
        m_state = 0;

    QToolButton::setText(str[m_state]);
    QToolButton::setIcon(pix[m_state]);

    emit sigClicked();
}

