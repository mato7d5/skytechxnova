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

#include "csignspinbox.h"

CSignSpinBox::CSignSpinBox(QWidget *parent) :
    QSpinBox(parent)
{
    setRange(0, 1);
    setValue(0);
    setWrapping(true);
}

qreal CSignSpinBox::getSign()
{
    if (value() == 0)
        return -1.0;
    else
        return 1.0;
}

void CSignSpinBox::setSign(qreal sign)
{
    if (sign >= 0)
        return setValue(1);
    else
        return setValue(0);
}

QValidator::State CSignSpinBox::validate(QString &text, int &pos) const
{
    if (pos > 0 || text != "-" || text != "+")
    {
        return QValidator::Invalid;
    }

    return QValidator::Acceptable;
}

int CSignSpinBox::valueFromText(const QString &text) const
{
    if (text == "-")
        return 0;
    else
        return 1;
}

QString CSignSpinBox::textFromValue(int value) const
{
    if (value == 0)
        return QString("-");
    else
        return QString("+");
}

void CSignSpinBox::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Plus ||
            event->key() == Qt::Key_Minus)
    {
        event->accept();
        QSpinBox::keyPressEvent(event);
        return;
    }

    event->ignore();
}
