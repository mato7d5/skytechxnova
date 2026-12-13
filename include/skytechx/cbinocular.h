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

#ifndef CBINOCULAR_H
#define CBINOCULAR_H

#include <QDialog>
#include <QListView>

typedef struct
{
    QString name;
    double  diameter; // in mm
    double  fov;   // in arc sec.
    double  magnification;
} binocular_t;

namespace Ui {
class CBinocular;
}

class CBinocular : public QDialog
{
    Q_OBJECT

public:
    explicit CBinocular(QWidget *parent = 0);
    ~CBinocular();
    double m_fov;
    QString m_text;

private slots:
    void slotIndexChanged(QModelIndex current, QModelIndex prev);

    void on_pushButton_3_clicked();

    void deleteItem();

    void on_pushButton_7_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_listWidget_doubleClicked(const QModelIndex &index);

    void on_pushButton_4_clicked();

private:
    Ui::CBinocular *ui;

    void load();
    void save();
};

#endif // CBINOCULAR_H
