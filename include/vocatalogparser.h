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

#ifndef VOCATALOGPARSER_H
#define VOCATALOGPARSER_H

#include <QList>
#include <QObject>
#include "skxmlhandler.h"

class VOCatalogList
{
public:
    QString m_name;
    QString m_description;
    QString m_WL;
    QString m_pop;
    QString m_type;
    QString m_action;

    void clear()
    {
        m_name.clear();
        m_description.clear();
        m_type.clear();
        m_action.clear();
    }
};


class VOCatalogParser : public SkXmlHandler
{
public:
    VOCatalogParser();

    bool parse(const QByteArray &data, QList <VOCatalogList> &list);
    void debug();

protected:

    bool error(const SkXmlParseException &exception);
    bool characters(const QString &str);
    bool endElement(const QString &namespaceURI, const QString &localName, const QString &qName);
    bool startElement(const QString &namespaceURI,
                      const QString &localName,
                      const QString &qName,
                      const SkXmlAttributes &attributes);

private:
    bool m_inVOTable;
    int  m_resource;
    bool m_inDescription;

    QString m_chars;

    VOCatalogList m_current;
    QList <VOCatalogList> m_list;

    void getInfo(const SkXmlAttributes &attributes, const QString &what, QString &out);
};

#endif // VOCATALOGPARSER_H
