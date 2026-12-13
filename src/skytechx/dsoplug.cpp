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
#include "dsoplug.h"

#include <QApplication>

QStringList g_pluginErrorList;
CDSOPluginInterface *dsoPlug = NULL;

static QList <CDSOPluginInterface *> dsoPlugins;

/////////////////////
void loadDSOPlugins()
/////////////////////
{
    QCoreApplication::applicationDirPath();
    QDir dir("./data/plugins/dso/", "*.dll");
    dir.setFilter(QDir::Files);
    QFileInfoList list = dir.entryInfoList();
    QString errorString = QApplication::translate("loadDSOPlugin", "Plugin load failure!\n");

    for (int i = 0; i < list.count(); i++)
    {
        QFileInfo fi = list.at(i);

        QPluginLoader l(fi.filePath());

        qDebug() << "loading plugin" << fi.filePath();

        QObject *plugin = l.instance();

        if (plugin)
        {
            CDSOPluginInterface *plg = qobject_cast <CDSOPluginInterface *>(plugin);

            if (plg != NULL)
            {
                plg->init("./data/plugins/dso/");
                dsoPlugins.append(plg);
                qDebug("plugin load ok!");
            }
            else
            {
                l.unload();
                g_pluginErrorList.append(errorString + l.errorString());
            }
        }
        else
        {
            g_pluginErrorList.append(errorString + l.errorString());
        }
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
QList <CDSOPluginInterface::dsoPlgOut_t> dsoGetPluginDesc(const QString name1, const QString name2)
///////////////////////////////////////////////////////////////////////////////////////////////////
{
    QList <CDSOPluginInterface::dsoPlgOut_t> lst;

    for (int i = 0; i < dsoPlugins.count(); i++)
    {
        CDSOPluginInterface::dsoPlgOut_t l = dsoPlugins[i]->getDesc(name1, name2);

        if (l.items.count() > 0)
        {
            lst.append(l);
        }
    }
    return(lst);
}


