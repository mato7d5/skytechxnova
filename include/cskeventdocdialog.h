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

#ifndef CSKEVENTDOCDIALOG_H
#define CSKEVENTDOCDIALOG_H

#include <QDialog>

#include <QFrame>
#include <QPixmap>
#include <QResizeEvent>

#include "skeventdocument.h"

class AspectRatioPixmapLabel : public QFrame
{
    Q_OBJECT
public:
    explicit AspectRatioPixmapLabel(QWidget *parent = 0);
    //virtual int heightForWidth( int width ) const;
    //virtual QSize sizeHint() const;
signals:

protected:
    void paintEvent(QPaintEvent *e);

public slots:
    void setPixmap ( const QPixmap & );
    //void resizeEvent(QResizeEvent *);
private:
    QPixmap m_pix;
};


namespace Ui {
class CSkEventDocDialog;
}

class CSkEventDocDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CSkEventDocDialog(QWidget *parent, SkEventDocument *event);
    ~CSkEventDocDialog();

protected:
    void resizeEvent(QResizeEvent *e);

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_checkBox_toggled(bool checked);

    void on_pushButton_3_clicked();

private:
    Ui::CSkEventDocDialog *ui;
    SkEventDocument *m_event;
    AspectRatioPixmapLabel *m_label;

    QSize getSize();
};

#endif // CSKEVENTDOCDIALOG_H
