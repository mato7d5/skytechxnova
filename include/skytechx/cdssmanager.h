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

#ifndef CDSSMANAGER_H
#define CDSSMANAGER_H

#include <QDialog>
#include <QResizeEvent>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QDateTime>

class CManagerModel : public QSortFilterProxyModel
{
    bool lessThan(const QModelIndex& left, const QModelIndex& right) const
    { // sorting
        if (sortColumn() == 1)
        {
            return (left.data(Qt::UserRole + 1).toLongLong() < right.data(Qt::UserRole + 1).toLongLong());
        }

        if (sortColumn() == 2 || sortColumn() == 3)
        {
            return (left.data(Qt::UserRole + 1).toDouble() < right.data(Qt::UserRole + 1).toDouble());
        }

        if (sortColumn() == 4)
        {
            return (left.data(Qt::UserRole + 1).toDateTime() < right.data(Qt::UserRole + 1).toDateTime());
        }

        if (sortColumn() == 5)
        {
            return (left.data(Qt::UserRole + 1).toInt() < right.data(Qt::UserRole + 1).toInt());
        }

        QVariant leftData = sourceModel()->data(left);
        QVariant rightData = sourceModel()->data(right);

        return QString::localeAwareCompare(leftData.toString(), rightData.toString()) < 0;
    }
};

namespace Ui {
class CDSSManager;
}

class CDSSManager : public QDialog
{
    Q_OBJECT

public:
    explicit CDSSManager(QWidget *parent = 0);
    ~CDSSManager();

protected:
    void resizeEvent(QResizeEvent *e);

private slots:
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();
    void slotDelete();

    void on_pushButton_clicked();

private:
    Ui::CDSSManager *ui;

    void fillList();
    void updateGui();

    QStandardItemModel *m_model;
    CManagerModel *m_proxy;
    qint64 m_totalSize;
};

#endif // CDSSMANAGER_H
