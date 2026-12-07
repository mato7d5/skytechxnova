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

#ifndef CSEARCHWIDGET_H
#define CSEARCHWIDGET_H

#include <QWidget>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>

namespace Ui {
class CSearchWidget;
}

class CSearchWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CSearchWidget(QWidget *parent = 0);
    ~CSearchWidget();
    void setModel(QSortFilterProxyModel *model, int column);

signals:
    void sigSetSelection(QModelIndex &index);

private slots:
    void on_lineEdit_textChanged(const QString &arg1);

    void on_pb_search_clicked();

private:
    int findItem(const QString &text, int fromRow);

    Ui::CSearchWidget *ui;
    QSortFilterProxyModel *m_model;
    int                 m_row;
    QString             m_text;
    int                 m_column;
};

#endif // CSEARCHWIDGET_H
