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

#ifndef CSTATUSBAR_H
#define CSTATUSBAR_H

#include <QtGui>
#include <QtWidgets>
#include <QMouseEvent>
#include <QMovie>

#define SB_SM_RA          0
#define SB_SM_DEC         1
#define SB_SM_FOV         2
#define SB_SM_MAGS        3
#define SB_SM_CONST       4
#define SB_SM_DATE        5
#define SB_SM_TIME        6
#define SB_SM_MEASURE     7
#define SB_SM_ALT         8
#define SB_SM_AZM         9
#define SB_SM_AIRMASS    10
#define SB_SM_MODE       11
#define SB_SM_LOADING    12
#define SB_SM_COUNT      13

class CSBLabel : public QLabel
{
    Q_OBJECT
public:
    CSBLabel(int id);

protected:
    void mouseDoubleClickEvent(QMouseEvent *);

signals:
    void sigDoubleClicked(int id);

private:
    int m_id;
};

typedef struct
{
    CSBLabel  *pLabel;
    int        id;
} sbItem_t;

typedef struct
{
    int id;
    int width;
} statusBarItem_t;

class CStatusBar : public QObject
{
    Q_OBJECT
public:
    CStatusBar(QStatusBar *pBar);
    void setItem(int id, QString str);
    void createSkyMapBar(void);
    void saveStatusBar();
    void restoreStatusBar();
    bool getUsedItem(int index, QString &label, int &id);
    bool getAvailableItem(int id, QString &label);
    QString getLabel(int id);
    void setDownloadStatus(bool start, bool reset = false);

    bool isUsed(int id);
signals:
    void sigDoubleClicked(int id);

public slots:
    void slotDoubleClicked(int id);

protected:
    void addItem(int id);
    void deleteStatusBar(void);
    QWidget *createItem(int id, const QString &tooltip, int width = 0, Qt::Alignment align = Qt::AlignHCenter);

    QStatusBar *pStatusBar;
    QList <sbItem_t> tItems;
    QMovie *m_movie;

};

#endif // CSTATUSBAR_H
