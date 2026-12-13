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

#ifndef CSELTELEFIELD_H
#define CSELTELEFIELD_H

#include <QtCore>
#include <QtGui>

#include "skcore.h"

typedef struct
{
    QString name;
    double  par1;
    double  par2;
} teleParam_t;

namespace Ui {
class CSelTeleField;
}

class CSelTeleField : public QDialog
{
    Q_OBJECT

public:
    explicit CSelTeleField(QWidget *parent = 0);
    ~CSelTeleField();

    double  m_outBP;
    double  m_outFOV;
    double  m_outLM;
    double  m_outRP;
    double  m_outMag;
    double  m_outFR;
    double  m_outEP;
    QString m_TEname;
    QString m_name;

protected:
    void changeEvent(QEvent *e);
    void loadTeleItem(QString file, QList <teleParam_t> *list);
    void saveTeleItem(QString file, QListWidget *w);
    void calcParam(void);

private slots:
    void on_pushButton_6_clicked();

    void on_listWidget_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);

    void on_listWidget_2_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);

    void on_doubleSpinBox_valueChanged(const QString &arg1);

    void on_pushButton_5_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_7_clicked();

    void on_pushButton_8_clicked();

private:
    Ui::CSelTeleField *ui;

public slots:
    void deleteItemA();
    void deleteItemB();
};

#endif // CSELTELEFIELD_H
