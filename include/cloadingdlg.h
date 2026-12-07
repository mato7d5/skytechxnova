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

#ifndef CLOADINGDLG_H
#define CLOADINGDLG_H

#include <QtGui>
#include <QtCore>

#include "setting.h"
#include "constellation.h"
#include "cdso.h"
#include "tycho.h"
#include "cgscreg.h"
#include "cstarrenderer.h"
#include "cmilkyway.h"
#include "csatxyz.h"
#include "casterdlg.h"
#include "ccomdlg.h"


namespace Ui {
class CLoadingDlg;
}

class CLoadingDlg : public QDialog
{
    Q_OBJECT

public:
    explicit CLoadingDlg(QWidget *parent = 0);
    ~CLoadingDlg();

protected:
    void changeEvent(QEvent *e);
    void paintEvent(QPaintEvent *);
    void reject() {}

private:
    void sigProgress(int val);
    Ui::CLoadingDlg *ui;
    QPixmap *m_logo;

public slots:
    void slotLoad();
};

#if 0

class CWaitLogo;

class CLoading : public QThread
{
    Q_OBJECT

public:
    void run(void);

signals:
    void sigEnd(void);
    void sigProgress(int val);
};


namespace Ui {
class CLoadingDlg;
}

class CLoadingDlg : public QDialog
{
    Q_OBJECT

public:
    explicit CLoadingDlg(QWidget *parent = 0);
    ~CLoadingDlg();

protected:
    void changeEvent(QEvent *e);
    void paintEvent(QPaintEvent *);
    void reject() {};

    QPixmap  *img;
    CLoading *thread;
    QMovie   *loadMovie;
    QTime     tm;
    CWaitLogo *m_waitLogo;

private:
    Ui::CLoadingDlg *ui;

public slots:
    void slotEnd(void);
    void slotProgress(int val);
};

#endif

#endif // CLOADINGDLG_H
