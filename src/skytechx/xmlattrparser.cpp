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

#include "xmlattrparser.h"

#include <QDebug>

XmlAttrParser::XmlAttrParser()
{
}

bool XmlAttrParser::begin(const QString &data)
{

    m_result = true;

    if (data.isEmpty())
    {
        return false;
    }

    parseXml(data);

    return m_result;
}

bool XmlAttrParser::error(const SkXmlParseException &exception)
{
    qDebug() << "xml error";
    m_result = false;

    return true;
}

bool XmlAttrParser::fatalError(const SkXmlParseException &exception)
{
    qDebug() << "xml fatal error";
    m_result = false;

    return true;
}

bool XmlAttrParser::endElement(const QString &namespaceURI, const QString &localName, const QString &qName)
{
    if (!m_item.m_element.isEmpty())
    {
        m_list.append(m_item);
    }

    m_item.clear();

    return true;
}

bool XmlAttrParser::startElement(const QString &namespaceURI, const QString &localName, const QString &qName, const SkXmlAttributes &attributes)
{
    m_item.m_element = qName;

    for (int i = 0; i < attributes.count(); i++)
    {
        XmlAttrItem::pair_t attr;

        QString name = attributes.qName(i);
        QString value = attributes.value(i);

        attr.name = name;
        attr.value = value;

        m_item.m_attr.append(attr);
    }

    return true;
}

