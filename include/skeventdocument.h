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

#ifndef SKEVENTDOCUMENT_H
#define SKEVENTDOCUMENT_H

#include "ceventsearch.h"

#include <QObject>

class CSkPainter;

class SkEventDocument : public QObject
{
public:
    SkEventDocument(event_t *event, mapView_t *view);

    void create(QPaintDevice *device, bool colored = false);

protected:
    event_t   m_event;
    mapView_t m_view;
    int       m_oldGeocentric;
    bool      m_colored;

    void makeSunTransit(QPaintDevice *device);
    QImage makeSunTransitImage(const QSize &size, double &px);

    void makeLunarEclipse(QPaintDevice *device);
    QImage makeLunarEclipseImage(const QSize &size, double &px);

    void makeSolarEclipse(QPaintDevice *device);
    QImage makeSolarEclipseImage(const QSize &size, double &px);

    void makeOccultation(QPaintDevice *device);
    QImage makeOccultationImage(const QSize &size, double &px);

private:
    double getTransitPlnXY(double &x, double &y, double &objPx, double jd, double sunRadius);
    double getLunarEclXY(double &x, double &y, double &objPx, double jd, double penumbraRadius, double &alt);
    double getSolarEclXY(double &x, double &y, double &objPx, double jd, double sunRadius, double &alt, double &angle);
    double getOccultationPlnXY(double &x, double &y, double &objPx, double jd, double moonRadius, double &alt, double &angle);
    void drawPhase(orbit_t *moon, orbit_t *sun, CSkPainter *p, int radius);
};

#endif // SKEVENTDOCUMENT_H
