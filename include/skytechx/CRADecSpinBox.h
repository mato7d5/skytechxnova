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

#ifndef CRADECSPINBOX_H
#define CRADECSPINBOX_H

#include <QtWidgets>
#include <QLayout>

class CDecSpinBox : public QFrame
{
    Q_OBJECT

    typedef QFrame BASECLASS;

public:
    CDecSpinBox(QWidget* parent = 0);
    void setDec(double ra);
    double getDec();

protected:
    QSpinBox *degSpinBox;
    QSpinBox *minSpinBox;
    QSpinBox *secSpinBox;

private slots:
    void slotValueDegChanged(int value);

private:
    int m_deg;
    int m_minutes;
    int m_seconds;
};

class CRASpinBox : public QFrame
{
    Q_OBJECT

    typedef QFrame BASECLASS;

public:
    CRASpinBox(QWidget* parent = 0);
    void setRA(double ra);
    double getRA();

protected:
    QSpinBox *hrsSpinBox;
    QSpinBox *minSpinBox;
    QDoubleSpinBox *secSpinBox;

private:
    int m_hours;
    int m_minutes;
    double m_seconds;
};

class CRADecSpinBox : public QFrame
{
    Q_OBJECT

    typedef QFrame BASECLASS;

public:
    CRADecSpinBox(QWidget* parent = 0);
    void setLayout(Qt::Orientation direction);

    CRASpinBox *getRaSpinBox() const;
    CDecSpinBox *getDecSpinBox() const;

private:
    CRASpinBox *raSpinBox;
    CDecSpinBox *decSpinBox;
    QBoxLayout *layout;
};

#endif // CRADECSPINBOX_H
