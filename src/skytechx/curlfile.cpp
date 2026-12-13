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

#include "skcore.h"
#include "curlfile.h"

CUrlFile::CUrlFile()
{
}

//////////////////////////////////////////////////////////////
void CUrlFile::readFile(QString name, QList<urlItem_t> *tList)
//////////////////////////////////////////////////////////////
{
    SkFile f(name);

    tList->clear();

    if (f.open(SkFile::ReadOnly | SkFile::Text))
    {
        QString line;
        QStringList split;
        do
        {
            line = f.readLine();
            split = line.split(";");
            if (split.count() == 2 || split.count() == 3)
            {
                urlItem_t item;

                item.name = split.at(0).simplified();
                item.url = split.at(1).simplified();

                if (split.count() == 3)
                {
                    item.param = split.at(2).simplified().toInt();
                }
                else
                {
                    item.param = 0;
                }

                tList->append(item);
            }
        } while (!f.atEnd());
        f.close();
    }
}

void CUrlFile::writeFile(const QString name, const QList<urlItem_t> *tList)
{
    SkFile f(name);

    if (f.open(SkFile::WriteOnly | SkFile::Text))
    {
        QTextStream s(&f);
        foreach (urlItem_t item, *tList)
        {
            if (!item.name.simplified().isEmpty() ||
                    !item.url.simplified().isEmpty())
            {
                s << item.name << " ; " << item.url << " ; " << item.param << "\n";
            }
        }
    }
}


