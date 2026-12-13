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

#ifndef CEDITSEARCH_H
#define CEDITSEARCH_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>

class CEditSearch : public QWidget
{
    Q_OBJECT
public:
    explicit CEditSearch(QWidget *parent = 0);

signals:
    void sigSearchChanged(const QString &text);
    void sigSearchNext(const QString &text);

public slots:
    void slotTextChanged(const QString & text);
    void slotNextClicked();

private:
    QLineEdit *m_edit;
    QPushButton *m_pbNext;
};

#endif // CEDITSEARCH_H
