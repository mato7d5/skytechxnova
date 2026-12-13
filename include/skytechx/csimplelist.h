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

#ifndef CSIMPLELIST_H
#define CSIMPLELIST_H

#include <QListView>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

class CSimpleList : public QListView
{
    Q_OBJECT
public:
    explicit CSimpleList(QWidget *parent = 0);
    void addRow(const QString &text, const QVariant &data = 0, bool boldFont = false);
    void preapendRow(const QString &text, const QVariant &data = 0, bool boldFont = false);
    int findText(int from, const QString &text, bool partialy = false);
    void setSortByNumber(bool enable);
    void sort();
    void removeAll();
    void removeAt(int index);
    void setSelectionIndex(int i);
    int getSelectionIndex();
    void swap(int index1, int index2, int selection = -1);
    QVariant getCustomData(int index);
    QVariant getCustomData(const QModelIndex &index);
    int count() { return m_model->rowCount(); }
    void setTextAt(int index, const QString &text);
    QSortFilterProxyModel *getModel() { return m_proxy; }

public slots:

protected:
    QStandardItemModel *m_model;
    QSortFilterProxyModel *m_proxy;
    bool m_sortByNumbers;

};

#endif // CSIMPLELIST_H
