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

#ifndef CIMAGEVIEW_H
#define CIMAGEVIEW_H

#include <QtCore>
#include <QtGui>
#include <QtWidgets>

#include "skcore.h"

#define IV_NO_IMAGE         0
#define IV_WAITING          1
#define IV_IMAGE            2

class CImageView : public QWidget
{
    Q_OBJECT
public:
    explicit CImageView(QWidget *parent = 0);
    ~CImageView();
    void setSource(QPixmap *pix);
    void setSourceNoImage();
    void setSourceWaiting();
    QPixmap *getSource(void);
    void setOriginalSize();

protected:
    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *);
    void mouseMoveEvent(QMouseEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *);
    void wheelEvent(QWheelEvent *);

    QPushButton *m_btReset;
    QPushButton *m_bt100;
    QPixmap *m_pix;
    double   m_cx;
    double   m_cy;
    double   m_scale;
    int      m_lastX;
    int      m_lastY;
    int      m_type;
    QMovie  *m_waiting;
    QLabel  *m_label;
    bool     m_firstTime;

signals:

public slots:
    void slotReset(void);
    void slot100(void);
};

#endif // CIMAGEVIEW_H
