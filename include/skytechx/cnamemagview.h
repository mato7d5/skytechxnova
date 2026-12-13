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

#ifndef CNAMEMAGVIEW_H
#define CNAMEMAGVIEW_H

#include <QTreeView>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

class CProxyNameMagModel: public QSortFilterProxyModel
{
protected:
    bool lessThan(const QModelIndex& left, const QModelIndex& right) const
    {
        if (sortColumn() == 1)
        {
            return (left.data(Qt::UserRole + 1).toDouble() < right.data(Qt::UserRole + 1).toDouble());
        }

        QString leftData = sourceModel()->data(left).toString();
        QString rightData = sourceModel()->data(right).toString();

        if (leftData.startsWith("("))
        {
            int index = leftData.indexOf(")");
            if (index > 0)
            {
                leftData.remove(0, index);
            }
        }

        if (rightData.startsWith("("))
        {
            int index = rightData.indexOf(")");
            if (index > 0)
            {
                rightData.remove(0, index);
            }
        }

        return QString::localeAwareCompare(leftData, rightData) < 0;
    }
};

class CNameMagView : public QTreeView
{
    Q_OBJECT
public:
    explicit CNameMagView(QWidget *parent = 0);
    void addRow(const QString &name, double mag, const QVariant &data = 0, bool boldFont = false, const QVariant &data2 = 0);
    void setHeaderSize(int c1 = 100, int c2 = 100);
    QSortFilterProxyModel *getModel() { return m_proxy; }
    QVariant getSelectedData(int dataIndex = 1);

signals:

public slots:

protected:
    QStandardItemModel *m_model;
    CProxyNameMagModel *m_proxy;

};

#endif // CNAMEMAGVIEW_H
