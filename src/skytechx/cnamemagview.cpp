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

#include "cnamemagview.h"
#include "skcore.h"

#include <QListWidgetItem>
#include <QStandardItem>
#include <QHeaderView>

CNameMagView::CNameMagView(QWidget *parent) :
    QTreeView(parent)
{
    m_model = new QStandardItemModel(0, 2);

    m_proxy = new CProxyNameMagModel();
    m_proxy->setSourceModel(m_model);

    m_model->setHeaderData(0, Qt::Horizontal, tr("Name"));
    m_model->setHeaderData(1, Qt::Horizontal, tr("Mag."));

    setModel(m_proxy);
    setRootIsDecorated(false);
    setSortingEnabled(true);

    header()->setSortIndicator(0, Qt::AscendingOrder);
}

void CNameMagView::addRow(const QString &name, double mag, const QVariant &data, bool boldFont, const QVariant &data2)
{
    QStandardItem *itemName = new QStandardItem;
    QStandardItem *itemMag = new QStandardItem;
    QList <QStandardItem *> list;

    itemName->setText(name);
    itemName->setData(data);
    itemName->setData(data2, Qt::UserRole + 2);
    itemName->setEditable(false);

    QFont fnt = itemName->font();
    fnt.setBold(boldFont);

    itemName->setFont(fnt);

    itemMag->setText(getStrMag(mag));
    itemMag->setData(mag);
    itemMag->setEditable(false);

    list.append(itemName);
    list.append(itemMag);

    m_model->appendRow(list);
}

void CNameMagView::setHeaderSize(int c1, int c2)
{
    header()->resizeSection(0, c1);
    header()->resizeSection(1, c2);
}

QVariant CNameMagView::getSelectedData(int dataIndex)
{
    QModelIndexList il = selectionModel()->selectedIndexes();

    if (il.count() == 0)
    {
        return QVariant();
    }

    QModelIndex index = m_proxy->mapToSource(il.at(0));
    QStandardItem *item = m_model->item(index.row(), 0);

    return item->data(Qt::UserRole + dataIndex);
}
