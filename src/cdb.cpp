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

#include "cdb.h"

CDB *g_pDb;

CDB::CDB(const QSqlDatabase &other) :
    QSqlDatabase(other)
{

}

////////////////
bool CDB::init()
////////////////
{
    // create tables
    QSqlQuery q = exec("create table gallery (name char[64], path char[256], common_name char[64], id INTEGER PRIMARY KEY)");

    if (q.lastError().type() != QSqlError::NoError)
        return(false);
    return(true);
}


////////////////////////////////////////////////////////////////////////////////
bool CDB::addToGallery(const QString name, const QString id, const QString path)
////////////////////////////////////////////////////////////////////////////////
{
    QString name2 = name;
    QString id2 =  id;

    name2 = name2.replace("'", "''");
    id2 = id2.replace("'", "''");

    QString cmd = QString("insert into gallery (name, path, common_name) values('%1', '%2', '%3')").arg(id2).arg(path).arg(name2);
    QSqlQuery q = exec(cmd);  

    if (q.lastError().type() != QSqlError::NoError)
    {
        return(false);
    }

    return(true);
}


