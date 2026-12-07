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

#ifndef GCVS_H
#define GCVS_H

#include <QObject>
#include <QtGlobal>
#include <QList>
#include <QMap>

#define MAKE_TYC(t1, t2, t3)      (((qint64)t3 << 32) | ((qint64)t2 << 16) | ((qint64)t1))

typedef struct
{
    qint16  tyc1;
    qint16  tyc2;
    qint8   tyc3;

    QString name;
    QString type;
    float   magMax;
    qint8   magMaxSymbol;
    float   magMin;
    qint8   magMinSymbol;
    double  epoch;
    double  period;

    // not part of data file
    QString typeDesc;
} gcvs_t;

class GCVS : public QObject
{
    Q_OBJECT
public:
    GCVS();
    void load();
    gcvs_t *getStar(qint16 tyc1, qint16 tyc2, qint8 tyc3);
    bool findStar(const QString &name, gcvs_t *star);
    QStringList nameList();
    double solveNextMaximum(double epoch, double period, double jd);
    double solveNextMinimum(double epoch, double period, double jd);

    QList<gcvs_t> getList() const;

    QString getTypes(int index);
private:
    QList <gcvs_t> m_list;
    QMap  <qint64, int> m_map;

    QString getTypeDesc(const QString &type);
};

extern GCVS g_GCVS;

#endif // GCVS_H
