/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Original author (SkytechX):
  Copyright (C) 2016 Pavel Mráz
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
#ifndef VOCATALOGRENDERER_H
#define VOCATALOGRENDERER_H

#include "vocatalog.h"

#include <QObject>
#include "cskpainter.h"
#include "cmapview.h"

#define VO_PREVIEW_SIZE_X      640
#define VO_PREVIEW_SIZE_Y      320

typedef struct
{
    QString name;
    QString ucd;
    QString unit;
    QString desc;
    QString value;
} VOTableItem_t;

class VOCatalogRenderer
{
public:
    VOCatalogRenderer();
    bool load(const QString &filePath);
    void render(mapView_t *mapView, CSkPainter *pPainter);
    void setShow(bool show);  
    QList <VOTableItem_t> getTableItem(VOItem_t &object);

    radec_t            m_minRD;
    radec_t            m_maxRD;

    bool               m_show;
    QVector <VOItem_t> m_data;
    int                m_type;
    QString            m_path;
    QString            m_desc;
    QString            m_name;
    QString            m_id;
    QString            m_comment;
    float              m_brightestMag;  
    QImage             m_preview;
    BBox               m_bbox;

    double             m_raCenter;
    double             m_decCenter;
    double             m_fov;
};

#endif // VOCATALOGRENDERER_H
