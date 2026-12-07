/***********************************************************************
This file is part of SkytechX Nova, a fork of SkytechX.

Original author (SkytechX):
  Copyright (C) 2016 Pavel Mráz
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
#ifndef VOTHEADERLIST_H
#define VOTHEADERLIST_H

#include <QDialog>
#include <QNetworkReply>

#define VO_TEMP_CAT_FILE       "vo_cat_table.tmp"
#define VO_TEMP_FILE           "vo_table.tmp"
#define VO_DATA_TEMP_FILE      "vo_table_data.tmp"

namespace Ui {
class VOTHeaderList;
}

class VOTHeaderList : public QDialog
{
    Q_OBJECT

public:
    explicit VOTHeaderList(QWidget *parent = 0);
    ~VOTHeaderList();

private slots:
    void on_pushButton_clicked();
    void slotFileDone(QNetworkReply::NetworkError error, const QString &errorString);
    void slotHeaderDone(QNetworkReply::NetworkError error, const QString &errorString);

    void on_pushButton_2_clicked();

    void on_treeView_doubleClicked(const QModelIndex &index);

    void on_pushButton_3_clicked();

private:
    Ui::VOTHeaderList *ui;
    QString getURL();
};

#endif // VOTHEADERLIST_H
