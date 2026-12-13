/*
  This file is part of SkytechX Nova, a fork of SkytechX.

  Original author (SkytechX):
    Copyright (C) 2015 Pavel Mráz
    <http://www.skytechx.eu>, <https://github.com/PavelMr/skytechx>

  Author of SkytechX Nova:
    Copyright (C) 2026 Martin Mančuška <martin@martin-in.space>
    and SkytechX Nova contributors

  This program is free software; you can redistribute it and/or
  modify it under the terms of the GNU General Public License
  as published by the Free Software Foundation; either version 2
  of the License, or (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program; if not, write to the Free Software
  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.

  SPDX-License-Identifier: GPL-2.0-or-later
  License text: <https://www.gnu.org/licenses/old-licenses/gpl-2.0.html>
  (SkytechX Nova as a whole is distributed under GPL-3.0-or-later, see COPYING)
*/

#ifndef CEPHTABLE_H
#define CEPHTABLE_H

#include <QtGui>
#include <QtWidgets>

typedef struct
{
    QStringList row;
} tableRow_t;

namespace Ui {
class CEphTable;
}

class CEphTable : public QDialog
{
    Q_OBJECT

public:
    explicit CEphTable(QWidget *parent, QString name, QStringList header, QList <tableRow_t> row, const QStringList &headerToolTips = QStringList());
    ~CEphTable();

protected:
    QString m_name;

private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_clicked();

private:
    Ui::CEphTable *ui;
};

#endif // CEPHTABLE_H
