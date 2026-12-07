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

#ifndef VOCATALOGHEADERPARSER_H
#define VOCATALOGHEADERPARSER_H

#include <QObject>
#include "skxmlhandler.h"
#include <QQueue>

enum eVODataType
{
    VO_UNKNOWN = 0,
    VO_BOOLEAN,
    VO_BIT,
    VO_LONG64,
    VO_INT32,
    VO_CHAR,
    VO_SHORT,
    VO_DOUBLE,
    VO_FLOAT,
    VO_UNSIGNED_BYTE,
    VO_UNI_CHAR,
    VO_DOUBLE_COMPLEX,
    VO_FLOAT_COMPLEX,
};

class VOCooSys
{
public:
    VOCooSys() : m_epoch(0) {}

    QString m_id;
    QString m_system;
    QString m_equinox;
    double  m_epoch;
};

class VOField
{
public:
    VOField() { clear(); }

    QString     m_name;
    QString     m_ucd;
    QString     m_ref;
    bool        m_display;
    eVODataType m_dataType;
    QString     m_unit;
    int         m_width;
    int         m_precision;
    int         m_arraysize;

    QString m_desc;

    void clear()
    {
        m_arraysize = 0;
        m_precision = 0;
        m_width = 0;
        m_unit.clear();
        m_dataType = VO_UNKNOWN;
        m_display = false;
        m_ref.clear();
        m_name.clear();
        m_ucd.clear();
        m_desc.clear();
    }
};

class VOCatalogHeader
{
public:
    VOCatalogHeader() : m_count(0) {}

    QString m_name;
    QString m_id;  
    QString m_desc;
    qint64  m_count;

    QList <VOField> m_field;

    void clear()
    {
        m_desc.clear();
        m_name.clear();
        m_id.clear();    
        m_count = 0;
        m_field.clear();
    }
};


class VOCatalogHeaderParser : public SkXmlHandler
{
public:
    VOCatalogHeaderParser();
    bool parse(const QByteArray &data, QList <VOCatalogHeader> &catalogs, QList <VOCooSys> &cooSys);

protected:

    virtual void dataRowEnd(QStringList row) {}
    virtual void dataEnd() {}

    bool error(const SkXmlParseException &exception);
    bool characters(const QString &str);
    bool endElement(const QString &namespaceURI, const QString &localName, const QString &qName);
    bool startElement(const QString &namespaceURI,
                      const QString &localName,
                      const QString &qName,
                      const SkXmlAttributes &attributes);

protected:
    eVODataType toDataType(const QString &str);

    int m_resource;
    int m_table;
    int m_tableData;

    QStringList m_dataRow;

    bool    m_desc;
    QString m_chars;
    VOField m_field;

    QQueue <QString >m_queue;

    VOCatalogHeader m_current;

    QList <VOCatalogHeader> m_list;
    QList <VOCooSys> m_cooSys;
};

#endif // VOCATALOGHEADERPARSER_H
