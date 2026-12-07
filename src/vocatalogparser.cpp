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

#include "vocatalogparser.h"

#include <QDebug>

VOCatalogParser::VOCatalogParser() :
    m_inVOTable(false),
    m_resource(0),
    m_inDescription(false)
{
}

bool VOCatalogParser::parse(const QByteArray &data, QList<VOCatalogList> &list)
{
    if (data.isEmpty())
    {
        return false;
    }

    parseXml(data);

    list = m_list;

    return true;
}

void VOCatalogParser::debug()
{
    foreach (const VOCatalogList &item, m_list)
    {
        qDebug() << item.m_name << item.m_description << item.m_type << item.m_action;
    }
}

bool VOCatalogParser::error(const SkXmlParseException &exception)
{
    return true;
}

void VOCatalogParser::getInfo(const SkXmlAttributes &attributes, const QString &what, QString &out)
{
    for (int i = 0; i < attributes.count(); i++)
    {
        if (attributes.qName(i) == "name" && attributes.value(i) == what)
        {
            for (int j = 0; j < attributes.count(); j++)
            {
                if (attributes.qName(j) == "value")
                {
                    out = attributes.value(j);
                    return;
                }
            }
        }
    }
}

bool VOCatalogParser::characters(const QString &str)
{
    if (m_inDescription)
    {
        m_chars = str;
    }

    return true;
}

bool VOCatalogParser::endElement(const QString &namespaceURI, const QString &localName, const QString &qName)
{
    if (qName == "VOTABLE")
    {
        m_inVOTable = false;
    }

    if (m_inVOTable)
    {
        if (qName == "RESOURCE")
        {
            //qDebug() << "resource end";
            m_resource--;

            if (m_resource == 0)
            {
                m_current.m_description = m_chars;

                if (!m_current.m_name.isEmpty())
                {
                    m_list.append(m_current);
                }

                m_chars.clear();
                m_current.clear();
            }
        }

        if (qName == "DESCRIPTION")
        {
            m_inDescription = false;
        }
    }

    return true;
}

bool VOCatalogParser::startElement(const QString &namespaceURI, const QString &localName, const QString &qName, const SkXmlAttributes &attributes)
{
    if (qName == "VOTABLE")
    {
        m_inVOTable = true;
    }

    if (m_inVOTable)
    {
        if (qName == "RESOURCE")
        {
            m_resource++;

            //qDebug() << "resource start";

            for (int i = 0; i < attributes.count(); i++)
            {
                //qDebug() << attributes.qName(i) << attributes.value(i);
                if (attributes.qName(i) == "name")
                {
                    m_current.m_name = attributes.value(i);
                }
                else
                if (attributes.qName(i) == "type")
                {
                    m_current.m_type = attributes.value(i);
                }
            }
        }

        if (m_resource > 0)
        {
            if (qName == "DESCRIPTION")
            {
                m_inDescription = true;
            }
            else if (qName == "LINK")
            {
                for (int i = 0; i < attributes.count(); i++)
                {
                    if (attributes.qName(i) == "action")
                    {
                        m_current.m_action = attributes.value(i);
                    }
                }
            }
            else if (qName == "INFO")
            {
                getInfo(attributes, "-kw.Wavelength", m_current.m_WL);
                getInfo(attributes, "ipopu", m_current.m_pop);
            }
        }
    }

    return true;
}

