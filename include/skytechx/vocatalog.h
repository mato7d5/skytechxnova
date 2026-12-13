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

#ifndef VOCATALOG_H
#define VOCATALOG_H

#include "vocatalogheaderparser.h"
#include "const.h"

#include <QObject>
#include <QVector>

#define VO_INVALID_MAG     100000.0

typedef struct
{
    QByteArray name;
    radec_t rd;
    float   mag;
    quint32 axis[2];
    ushort  pa;
    qint64  infoFileOffset;
} VOItem_t;

typedef struct
{
    int type;
    QString comment;
    QString raIndex;
    QString decIndex;
    QString magIndex1;
    QString magIndex2;
    QString axis1;
    QString axis2;
    QString name;
    QString PA;
    bool ratio; // minAxis is ratio of maxAxis
    QString prefix;
    double raCenter;
    double decCenter;
    double fov;
} VOParams_t;

class VOCatalog : public QObject
{
    Q_OBJECT
public:
    VOCatalog();
    QString lastErrorString();
    bool create(QList<VOCatalogHeader> &catalogs, QList<VOCooSys> &cooSys, QList<QStringList> &data, const VOParams_t &params, const QString &filePath);

    int     m_type; // DSOT_xxx
    QString m_name;
    QString m_desc;
    QString m_id;
    qint64  m_count;

    QList <QVariant>   m_data;
    QVector <VOItem_t> m_item;

    QString m_lastError;
};

#endif // VOCATALOG_H
