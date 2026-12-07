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

#ifndef CLVQINFO_H
#define CLVQINFO_H

#include <QtGui>
#include <QtCore>

#include "cobjfillinfo.h"

class CLvQInfo : public QTreeView
{
    Q_OBJECT
public:
    explicit CLvQInfo(QWidget *parent = 0);
    ~CLvQInfo();
    void     init(QToolBox *parent);

    void fillInfo(ofiItem_t *data, bool update = false);
    void removeInfo(void);

    ofiItem_t m_info;
    bool      m_bFilled;
    int       lastCount;
signals:

protected:
    QToolBox *m_parent;

public slots:

};

#endif // CLVQINFO_H
