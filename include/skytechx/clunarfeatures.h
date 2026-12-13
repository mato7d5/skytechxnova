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

#ifndef CLUNARFEATURES_H
#define CLUNARFEATURES_H

#include <QtCore>

#include "skcore.h"
#include "castro.h"
#include "cskpainter.h"
#include "cmapview.h"

#define  LFT_UNKNOWN       -1
#define  LFT_LANDING_SITE   0
#define  LFT_CRATER         1
#define  LFT_SURF_FEATURE   2
#define  LFT_MONS           3
#define  LFT_RIMA           4
#define  LFT_MARE           5
#define  LFT_VALLIS         6
#define  LFT_LACUS          7
#define  LFT_SINUS          8
#define  LFT_COUNT          9

typedef struct
{
    double    lon;
    double    lat;
    double    rad;  // in km.
    QString   name;
    int       type; // LFT_xxx
    QString   desc;
} lunarItem_t;

typedef struct lfParam_t
{
    lfParam_t ()
    {
        bShowLF = true;
        bShowDiam = false;
        bShowLabels = true;
        minDetail = 10;
        maxKmDiam = 10;
        filter = 2;
    }

    bool    bShowLF;
    bool    bShowDiam;
    bool    bShowLabels;
    qint32  minDetail;
    qint32  maxKmDiam;
    qint32  filter;
} lfParam_t;

class CLunarFeatures : public QObject
{
    Q_OBJECT
public:
    CLunarFeatures();
    void load(QString name);
    void draw(CSkPainter *p, SKPOINT *pt, int rad, orbit_t *moon, mapView_t *view);
    bool search(QString str, mapView_t *view, double &ra, double &dec, double &fov, int searchIndex = -1);
    bool getCoordinates(const mapView_t *view, const QPointF &center, const QPointF &pos, double &lon, double &lat, QString &desc);
    bool isVisible(int index, mapView_t *view);
    static QString getTypeName(int id);
    QStringList getNames();

    QList <lunarItem_t>  tLunarItems;
};

extern CLunarFeatures cLunarFeatures;

QDataStream& operator<<(QDataStream& out, const lfParam_t& v);
QDataStream& operator>>(QDataStream& in, lfParam_t& v);

#endif // CLUNARFEATURES_H
