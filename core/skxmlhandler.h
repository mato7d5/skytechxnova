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

#ifndef SKXMLHANDLER_H
#define SKXMLHANDLER_H

// Minimal replacement of the Qt5 SAX API (QXmlDefaultHandler, QXmlSimpleReader,
// QXmlAttributes, QXmlParseException) which was removed in Qt6.
// Parsing is driven by QXmlStreamReader and dispatched to SAX-like callbacks.

#include <QString>
#include <QByteArray>
#include <QXmlStreamAttributes>

class SkXmlAttributes
{
public:
  SkXmlAttributes() = default;
  explicit SkXmlAttributes(const QXmlStreamAttributes &attrs) : m_attrs(attrs) {}

  int count() const { return m_attrs.count(); }
  int length() const { return m_attrs.count(); }

  QString qName(int i) const { return m_attrs.at(i).qualifiedName().toString(); }
  QString localName(int i) const { return m_attrs.at(i).name().toString(); }
  QString uri(int i) const { return m_attrs.at(i).namespaceUri().toString(); }
  QString value(int i) const { return m_attrs.at(i).value().toString(); }
  QString value(const QString &qName) const;
  int index(const QString &qName) const;

private:
  QXmlStreamAttributes m_attrs;
};

class SkXmlParseException
{
public:
  SkXmlParseException(const QString &message = QString(), qint64 line = -1, qint64 column = -1)
    : m_message(message), m_line(line), m_column(column) {}

  QString message() const { return m_message; }
  qint64 lineNumber() const { return m_line; }
  qint64 columnNumber() const { return m_column; }

private:
  QString m_message;
  qint64  m_line;
  qint64  m_column;
};

class SkXmlHandler
{
public:
  virtual ~SkXmlHandler() = default;

  // Returns false when the document is not well-formed or a handler aborted parsing.
  bool parseXml(const QByteArray &data);
  bool parseXml(const QString &data);

protected:
  virtual bool startDocument() { return true; }
  virtual bool endDocument() { return true; }
  virtual bool startElement(const QString &namespaceURI, const QString &localName,
                            const QString &qName, const SkXmlAttributes &attributes);
  virtual bool endElement(const QString &namespaceURI, const QString &localName, const QString &qName);
  virtual bool characters(const QString &str);

  virtual bool error(const SkXmlParseException &exception);
  virtual bool fatalError(const SkXmlParseException &exception);

private:
  template <class T> bool parseImpl(T &reader);
};

#endif // SKXMLHANDLER_H
