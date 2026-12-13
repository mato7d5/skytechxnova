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

#ifndef CMOONCAL_H
#define CMOONCAL_H

#include <QtCore>
#include <QtGui>

#include "skcore.h"
#include "cmapview.h"
#include "jd.h"

namespace Ui {
class CMoonCal;
}

class CMoonCal : public QDialog
{
    Q_OBJECT
  
public:
    explicit CMoonCal(QWidget *parent, mapView_t *view);
    ~CMoonCal();
  
protected:
    void resizeEvent(QResizeEvent *);
    void changeEvent(QEvent *e);
    void paintEvent(QPaintEvent *);

    int m_year;
    int m_month;

    int m_curYear;
    int m_curMonth;
    int m_curDay;

    bool       m_isMoon;
    QPixmap   *m_moon;
    QPixmap   *m_sun;
    QImage    *m_img;
    mapView_t  m_view;

public slots:
    void updateTime(void);
  
private slots:
    void on_pushButton_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_5_clicked();

    void on_comboBox_currentIndexChanged(int index);

private:
    Ui::CMoonCal *ui;
};

#endif // CMOONCAL_H
