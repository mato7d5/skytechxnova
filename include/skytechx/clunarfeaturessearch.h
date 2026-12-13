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

#ifndef CLUNARFEATURESSEARCH_H
#define CLUNARFEATURESSEARCH_H

#include "cmapview.h"

#include <QDialog>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

class MyProxyLFModel: public QSortFilterProxyModel
{
protected:
    bool lessThan(const QModelIndex& left, const QModelIndex& right) const
    {
        if (sortColumn() == 2 || sortColumn() == 3 || sortColumn() == 4)
        {
            return (left.data(Qt::UserRole + 1).toDouble() < right.data(Qt::UserRole + 1).toDouble());
        }

        QVariant leftData = sourceModel()->data(left);
        QVariant rightData = sourceModel()->data(right);

        return QString::localeAwareCompare(leftData.toString(), rightData.toString()) < 0;
    }
};

namespace Ui {
class CLunarFeaturesSearch;
}

class CLunarFeaturesSearch : public QDialog
{
    Q_OBJECT

public:
    explicit CLunarFeaturesSearch(QWidget *parent, mapView_t *view);
    ~CLunarFeaturesSearch();

    radec_t m_rd;
    double  m_fov;

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_treeView_doubleClicked(const QModelIndex &index);

private:
    Ui::CLunarFeaturesSearch *ui;

    QStandardItemModel *m_model;
    MyProxyLFModel     *m_proxy;

    mapView_t          *m_view;
};

#endif // CLUNARFEATURESSEARCH_H
