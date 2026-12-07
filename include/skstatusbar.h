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

#ifndef SKSTATUSBAR_H
#define SKSTATUSBAR_H

#include <QToolBar>
#include <QMap>

typedef struct
{
    QWidget *widget;
    bool textValue;
    QString text;
    QString value;
    int width;
    int id;

} statusBarItem_t;

class SkStatusWidget : public QWidget
{
public:
    explicit SkStatusWidget(QWidget *parent = 0);
    void paintEvent(QPaintEvent *event);
    void setItem(const statusBarItem_t *item);
    QRect itemRect() const;

private:
    statusBarItem_t m_item;
};

class SkStatusBar : public QToolBar
{
    Q_OBJECT

public:
    explicit SkStatusBar(QWidget *parent = 0);
    void paintEvent(QPaintEvent *event);
    void resizeEvent(QResizeEvent *event);

    void addItem(int id, bool textValue = false, int width = 0, const QString& text = "", const QString& value = "");

signals:

public slots:

private:
    QMap <int, statusBarItem_t> m_tItemMap;

};

#endif // SKSTATUSBAR_H
