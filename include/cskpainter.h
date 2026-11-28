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

#ifndef CSKPAINTER_H
#define CSKPAINTER_H

#include <QPainter>

#define RT_CENTER         0
#define RT_TOP            1
#define RT_TOP_RIGHT      2
#define RT_RIGHT          3
#define RT_BOTTOM_RIGHT   4
#define RT_BOTTOM         5
#define RT_BOTTOM_LEFT    6
#define RT_LEFT           7
#define RT_TOP_LEFT       8

class CSkPainter : public QPainter
{
  public:
    CSkPainter(QPaintDevice *parent);
    CSkPainter();

    void drawCross(int x, int y, int size);
    void drawCrossX(int x, int y, int size);
    void drawHalfCross(int x, int y, int size1, int size2);
    void drawTextLR(int x, int y, QString text);
    void drawTextUR(int x, int y, QString text);
    void drawTextUL(int x, int y, QString text);
    void drawTextLL(int x, int y, QString text);
    void drawCText(int x, int y, QString str);
    void drawCornerBox(int x, int y, int halfSize, int cornerSize);
    void drawCross(QPoint p, int size);
    void drawCircle(QPoint p, int radius);
    void drawExtLine(const QPointF &p1, const QPointF &p2, double len);
    QList<QPointF> drawTickLine(const QPointF &p1, const QPointF &p2, double large, double smallC, int type, int count, int smallCount);
    void drawRotatedText(float degrees, int x, int y, const QString &text);
    QRect renderText(int x, int y, double offset, const QString &text, int align, bool render = true);

    QImage *image() const;
    void setImage(QImage *image);

private:
    QImage *m_image;
};

#endif // CSKPAINTER_H
