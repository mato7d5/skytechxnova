/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Copyright (C) 2026 SkytechX Nova contributors

SkytechX Nova is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SkytechX Nova is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with SkytechX Nova.  If not, see <http://www.gnu.org/licenses/>.
************************************************************************/

#include "skxmlhandler.h"

#include <QXmlStreamReader>

QString SkXmlAttributes::value(const QString &qName) const
{
  int i = index(qName);
  return i < 0 ? QString() : value(i);
}

int SkXmlAttributes::index(const QString &qName) const
{
  for (int i = 0; i < m_attrs.count(); i++)
  {
    if (m_attrs.at(i).qualifiedName() == qName)
    {
      return i;
    }
  }
  return -1;
}

bool SkXmlHandler::parseXml(const QByteArray &data)
{
  QXmlStreamReader reader(data);
  return parseImpl(reader);
}

bool SkXmlHandler::parseXml(const QString &data)
{
  QXmlStreamReader reader(data);
  return parseImpl(reader);
}

template <class T> bool SkXmlHandler::parseImpl(T &reader)
{
  while (!reader.atEnd())
  {
    bool ok = true;

    switch (reader.readNext())
    {
      case QXmlStreamReader::StartDocument:
        ok = startDocument();
        break;

      case QXmlStreamReader::EndDocument:
        ok = endDocument();
        break;

      case QXmlStreamReader::StartElement:
        ok = startElement(reader.namespaceUri().toString(), reader.name().toString(),
                          reader.qualifiedName().toString(), SkXmlAttributes(reader.attributes()));
        break;

      case QXmlStreamReader::EndElement:
        ok = endElement(reader.namespaceUri().toString(), reader.name().toString(),
                        reader.qualifiedName().toString());
        break;

      case QXmlStreamReader::Characters:
        ok = characters(reader.text().toString());
        break;

      case QXmlStreamReader::Invalid:
        fatalError(SkXmlParseException(reader.errorString(), reader.lineNumber(), reader.columnNumber()));
        return false;

      default:
        break;
    }

    if (!ok)
    {
      return false;
    }
  }

  if (reader.hasError())
  {
    fatalError(SkXmlParseException(reader.errorString(), reader.lineNumber(), reader.columnNumber()));
    return false;
  }

  return true;
}

bool SkXmlHandler::startElement(const QString &, const QString &, const QString &, const SkXmlAttributes &)
{
  return true;
}

bool SkXmlHandler::endElement(const QString &, const QString &, const QString &)
{
  return true;
}

bool SkXmlHandler::characters(const QString &)
{
  return true;
}

bool SkXmlHandler::error(const SkXmlParseException &)
{
  return true;
}

bool SkXmlHandler::fatalError(const SkXmlParseException &)
{
  return false;
}
