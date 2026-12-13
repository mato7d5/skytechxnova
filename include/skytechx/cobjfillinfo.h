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

#ifndef COBJFILLINFO_H
#define COBJFILLINFO_H

#include "skcore.h"
#include "cmapview.h"
#include "mapobj.h"
#include "crts.h"

typedef struct
{
    QString label;
    QString value;
    QString toolTip1;
    QString toolTip2;
    bool    bIsTitle;
    bool    bBold;
    bool    extInfo;
} ofiTextItem_t;

typedef struct
{
    QString                 id;        // gallery/note id name
    QString                 simbad;    // simbad  id
    QString                 title;
    QList <ofiTextItem_t>   tTextItem; 
    radec_t                 radec;     // at J2000
    mapObj_t                mapObj;
    qint64                  par1;
    qint64                  par2;
    double                  zoomFov;
    double                  riseJD;
    double                  transitJD;
    double                  setJD;
    double                  jd;
    int                     type;      // MO_xxx
    int                     rtsType;
} ofiItem_t;

class CObjFillInfo : public QObject
{
    Q_OBJECT    

public:
    CObjFillInfo();
    void fillInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);

    bool m_extInfo;

protected:

    void fillPlnSatInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillTYCInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillUCAC4Info(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillUCAC5Info(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillGSCInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillPPMXLInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillUSNOInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillUSNOB1Info(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillNomadInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillURAT1Info(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillDSOInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillPlanetInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillESInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillAsterInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillCometInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillSatelliteInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillShowerInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);
    void fillVOCInfo(const mapView_t *view, const mapObj_t *obj, ofiItem_t *item);

    void addTextItem(ofiItem_t *item, const QString &label, const QString &value, bool bBold = false);
    void addTextItemToolTip(ofiItem_t *item, const QString  &label, const QString &value, const QString &toolTip1 = "", const QString &toolTip2 = "");
    void addLabelItem(ofiItem_t *item, QString label);
    void addSeparator(ofiItem_t *item);
    void beginExtInfo();
    void endExtInfo();

    void addDateTime(ofiItem_t *item, const mapView_t *view);
    void fillAtlas(double ra, double dec, ofiItem_t *item);
    void fillRTS(rts_t *rts, const mapView_t *view, ofiItem_t *item);
    void fillZoneInfo(double ra2000, double dec2000, ofiItem_t *item);

    QString txDateTime;
    QString txRA;
    QString txHA;
    QString txObjType;
    QString txDesig;
    QString txDec;
    QString txLocInfo;
    QString txVisMag;
    QString txMag;
    QString txConstel;
    QString txElongation;
    QString txJ2000;

    QString gscClass[6];
};

#endif // COBJFILLINFO_H
