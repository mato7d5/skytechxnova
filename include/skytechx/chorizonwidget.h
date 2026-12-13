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

#ifndef CHORIZONWIDGET_H
#define CHORIZONWIDGET_H

#include "background.h"

#include <QFrame>
#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QList>
#include <QPointF>
#include <QMap>
#include <QKeyEvent>
#include <QPlainTextEdit>

class CHorizonWidget : public QFrame
{
    Q_OBJECT
public:
    explicit CHorizonWidget(QWidget *parent = 0);
    void setEditor(QPlainTextEdit *editor) { m_editor = editor; updateData(); }
    void setCurrentText(const QString &text) { m_currentText = text; }
    bool load(const QString &name);
    void removeTexture();
    void setTexture(const QString &name);

protected:
    void paintEvent(QPaintEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    int heightForWidth(int) const;
    void updateData();

    QSize sizeHint() const {
        return QSize(720, heightForWidth(300));
    }

signals:

private:

    CBackground background;

    typedef struct
    {
        int azm;
        QString label;
    } label_t;

    QPlainTextEdit *m_editor;
    int m_azm;
    double m_alt;
    QList <QPointF> m_list;
    double m_altHorizon[360];
    QMap <int, double> m_map;
    QPoint m_lastPoint;
    int m_index;
    bool m_drag;
    int m_labelDrag;
    int m_left;
    int m_right;
    QList <label_t> m_label;
    QString m_currentText;
    QString m_textureName;

    void getPos(const QPoint &pos, int &azm, double &alt);
    void getPos(double azm, double alt, double &x, double &y);


public slots:

};

#endif // CHORIZONWIDGET_H
