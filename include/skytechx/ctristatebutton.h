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

#ifndef CTRISTATEBUTTON_H
#define CTRISTATEBUTTON_H

#include <QtCore>
#include <QtGui>
#include <QtWidgets>

class CTriStateButton : public QToolButton
{
    Q_OBJECT
public:
    explicit CTriStateButton(QWidget *parent = 0);
    void setText(const QString s1, const QPixmap p1,
                 const QString s2, const QPixmap p2,
                 const QString s3, const QPixmap p3);
    void setState(int state);
    int  getState(void);
  
signals:
    void sigClicked(void);
  
public slots:

    void slotClicked(void);  


protected:
    QString str[3];
    QPixmap pix[3];
    int     m_state;
  
};

#endif // CTRISTATEBUTTON_H
