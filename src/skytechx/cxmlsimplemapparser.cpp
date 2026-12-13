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

#include "cxmlsimplemapparser.h"

#include <QDebug>

CXMLSimpleMapParser::CXMLSimpleMapParser()
{
}

bool CXMLSimpleMapParser::begin(const QString &data)
{
    if (data.isEmpty())
    {
        return false;
    }

    parseXml(data);

    return true;
}

bool CXMLSimpleMapParser::error(const SkXmlParseException &exception)
{
    qDebug() << "ERROR" << exception.message();

    return true;
}

bool CXMLSimpleMapParser::characters(const QString &str)
{
    m_char += str;
    return true;
}

bool CXMLSimpleMapParser::endElement(const QString & /*namespaceURI*/, const QString & /*localName*/, const QString & qName)
{
    if (!m_char.simplified().isEmpty())
    {
        m_data[qName] = m_char.simplified();
    }
    m_char = "";

    return true;
}

bool CXMLSimpleMapParser::startElement(const QString &/*namespaceURI*/, const QString &/*localName*/, const QString &/*qName*/, const SkXmlAttributes &/*attributes*/)
{
    return true;
}
