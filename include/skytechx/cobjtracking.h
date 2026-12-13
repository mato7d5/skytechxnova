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

#ifndef COBJTRACKING_H
#define COBJTRACKING_H

#include <QDialog>
#include "cobjfillinfo.h"
#include "cmapview.h"

typedef struct
{
    radec_t  rd;
    float    mag;
    double   jd;
} trackPos_t;

typedef struct
{
    bool       show;
    QString    objName;
    int        labelStep;
    int        markStep;
    bool       bShowDateTime;
    bool       bDateOnly;
    bool       bShowMag;
    float      labelAngle;
    double     jdFrom;
    double     jdTo;
    int        type;
    QList      <trackPos_t> tPos;
} tracking_t;


extern QList <tracking_t> tTracking;


namespace Ui {
class CObjTracking;
}

class CObjTracking : public QDialog
{
    Q_OBJECT

public:
    explicit CObjTracking(QWidget *parent, ofiItem_t *item, mapView_t *view);
    ~CObjTracking();

protected:
    void changeEvent(QEvent *e);
    ofiItem_t *m_item;
    mapView_t  m_view;

private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_clicked();

    void on_pushButton_3_clicked();

    void on_checkBox_3_toggled(bool checked);

private:
    Ui::CObjTracking *ui;
    bool m_done;
    QString getName(ofiItem_t *item);
};

void trackRender(mapView_t *view, CSkPainter *p);
void deleteTracking(int type);
void saveTracking(void);
void loadTracking(void);

#endif // COBJTRACKING_H
