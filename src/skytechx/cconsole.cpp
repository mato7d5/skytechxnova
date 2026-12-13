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

#include "cconsole.h"
#include "stdarg.h"

CConsole *pcDebug;

///////////////////////////////////
CConsole::CConsole(QWidget *parent) :
///////////////////////////////////
    QWidget(parent)
{
    setWindowTitle("SkytechX Nova Log Window");
    resize(512, 320);
    setWindowFlags(Qt::CustomizeWindowHint | Qt::WindowTitleHint | Qt::WindowMinMaxButtonsHint);

    QBoxLayout *b = new QBoxLayout(QBoxLayout::LeftToRight, this);

    m_edit = new QTextEdit;
    m_edit->setStyleSheet("background:black");
    m_edit->setReadOnly(true);

    b->addWidget(m_edit);
    showMinimized();

    write("SkytechX Nova Log");
    write("");
}


////////////////////////////////////
void CConsole::write(const char *str, ...)
////////////////////////////////////
{
    va_list va;
    char    temp[512];

    va_start(va, str);
    vsprintf(temp, str, va);
    va_end(va);

    m_edit->setTextColor(Qt::white);
    m_edit->append(temp);

    qDebug(temp);
}


/////////////////////////////////////////
void CConsole::writeError(const char *str, ...)
/////////////////////////////////////////
{
    va_list va;
    char    temp[512];

    va_start(va, str);
    vsprintf(temp, str, va);
    va_end(va);

    m_edit->setTextColor(Qt::red);
    m_edit->append(temp);

    qDebug("ERR : %s", temp);
}
